/* The microgame engine at run time: the code in ITCM that plays a microgame
 * (AdvanceMicrogameSimulation and its callees), the canvas surfaces it and
 * the editors draw into, and the constants, modes and tables that code uses.
 * Field notes and the frame-by-frame flow: docs/microgame_engine.md.
 *
 * The running microgame itself is MicrogameRuntime, with its 15
 * MicrogameObjects, in wwdiy/microgame.h; that header also holds the saved
 * microgame data layout. This header adds what the engine code needs on top
 * of it. It is C and C++ compatible and defines no typedefs of its own for
 * basic types; note that wwdiy/microgame.h, which it includes, makes u8, u16
 * and u64. CanvasSurface is in wwdiy/canvas.h, which has no such typedefs
 * and can be included on its own.
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. MICROGAME_ENGINE_FIELD checks each named field's
 * offset when a source includes this header, so a wrong pad size fails to
 * compile instead of shifting every field after it.
 *
 * To add a field: split the pad that covers its offset and add a check. */
#ifndef WWDIY_MICROGAME_ENGINE_H
#define WWDIY_MICROGAME_ENGINE_H
#include "wwdiy/microgame.h"
#include "wwdiy/canvas.h"

#define MICROGAME_ENGINE_CAT2(a, b) a##b
#define MICROGAME_ENGINE_CAT(a, b) MICROGAME_ENGINE_CAT2(a, b)
#define MICROGAME_ENGINE_FIELD(type, field, offset) \
    typedef char MICROGAME_ENGINE_CAT(microgame_engine_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define MICROGAME_ENGINE_CHECK(condition) \
    typedef char MICROGAME_ENGINE_CAT(microgame_engine_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Counts ---------------------------------------------------------- */

#define MICROGAME_OBJECTS 15
#define MICROGAME_RULES 6          /* per object; rule 0 is the start state */
#define MICROGAME_RULE_ITEMS 6     /* conditions, and actions, per rule */
#define MICROGAME_WIN_GROUPS 6     /* win-condition groups of 6 conditions */
#define MICROGAME_ARTS 4           /* arts (animations) per object */
#define MICROGAME_ART_FRAMES 4     /* masks[art][MICROGAME_ART_FRAMES] ORs the four */
#define MICROGAME_MASK_ROWS 64     /* ContactMask rows; art is at most 64x64 */
#define MICROGAME_SOUND_SLOTS 8    /* SoundQueue ring */

/* ---- Time ------------------------------------------------------------
 * Engine time is 20.12 fixed point in ticks. UpdateMicrogameInputAndSimulation
 * adds tempo / 120 ticks per frame, so at the default tempo one frame is one
 * tick. AdvanceMicrogameSimulation runs the rules and motion once per whole
 * tick.
 *
 * The microgame clock counts steps of 7.5 ticks: a 16th note of the song,
 * 1/8 second at tempo 120. The engine computes it as
 * _s32_div_f(time * 2, 15) / MICROGAME_TICK. MicrogameRuntime.beat and
 * .firstBeat, the time conditions and the length table all count these
 * steps. */
#define MICROGAME_TICK 0x1000
#define MICROGAME_STEP_TIME 0x7800       /* one step, 20.12 ticks (AdvanceTempoTiming) */
#define MICROGAME_DEFAULT_TEMPO 120      /* DestructMicrogameRuntime */
#define MICROGAME_TEMPO_BASE 120         /* ticks per frame = tempo / 120 */

/* Length setting (game byte GAME_LENGTH_SETTING). */
enum MicrogameLength {
    MICROGAME_LENGTH_SHORT = 0,          /* 32 steps (4 s at tempo 120) */
    MICROGAME_LENGTH_LONG = 1,           /* 64 steps */
    MICROGAME_LENGTH_UNTIMED = 2         /* no time limit; sets MicrogameRuntime.untimed */
};
/* gMicrogameLengthSteps holds the step count per length: { 32, 64 }. Time
 * conditions are capped to it. */
#define MICROGAME_SHORT_STEPS 32
#define MICROGAME_LONG_STEPS 64
/* An untimed microgame (MicrogameRuntime.untimed) ends at the first step that
 * is a multiple of MICROGAME_BAR_STEPS once MICROGAME_END_DELAY_STEPS have
 * passed since the result (IsMicrogameTimeUp). IsMicrogameEndDelayElapsed
 * is true MICROGAME_END_EXTRA_STEPS after that. */
#define MICROGAME_END_DELAY_STEPS 8
#define MICROGAME_BAR_STEPS 32
#define MICROGAME_END_EXTRA_STEPS 2
/* The countdown before time runs out: IsMicrogameCountdown3Due/9/5 fire as the
 * step counter leaves (length - 13), (length - 9) and (length - 5). ov020
 * shows "3", "2", "1" on them (StepPlayMicrogame). */
#define MICROGAME_COUNTDOWN_3 13
#define MICROGAME_COUNTDOWN_2 9
#define MICROGAME_COUNTDOWN_1 5

/* ---- Space -----------------------------------------------------------
 * Positions are 20.12 fixed point pixels in a 192 x 128 play area. OFF_SCREEN
 * (wwdiy/microgame.h) parks an object; positions given relative to another
 * object are stored around the centre of the play area. */
#define MICROGAME_FIXED_SHIFT 12
/* Whole pixels from a 20.12 position, rounding towards minus infinity, as
 * the engine writes it: (pos + MICROGAME_PIXEL_BIAS) / 4096 - 65536. */
#define MICROGAME_PIXEL_BIAS 0x10000000
#define MICROGAME_WHOLE_PIXELS(pos) (((pos) + MICROGAME_PIXEL_BIAS) / 4096 - 65536)
#define MICROGAME_PLAY_WIDTH 192
#define MICROGAME_PLAY_HEIGHT 128
#define MICROGAME_CENTRE_X 96
#define MICROGAME_CENTRE_Y 64
/* ApplyMicrogameObjectVelocity clamps x and y to +-16384 pixels. */
#define MICROGAME_POSITION_LIMIT 0x04000000
/* How many random spots PlaceMicrogameObjectInRegion tries for a free one:
 * 24 for the start position (InitializeMicrogameObject), 8 for a Place
 * action and PlaceMicrogameObjectAndUpdate. */
#define MICROGAME_START_PLACE_ATTEMPTS 24
#define MICROGAME_PLACE_ATTEMPTS 8
/* gMicrogameSpeeds: speed setting 0-4 -> 20.12 pixels per tick
 * (0.5, 1, 1.5, 3, 6). */
#define MICROGAME_SPEEDS 5

/* Art size: GetObjectSize(game, object) gives n, and the art is
 * (n + 1) * 16 pixels square, made of 8x8 4-bit tiles. */
#define MICROGAME_ART_SIZE(n) (((n) + 1) * 16)

/* ---- Animation -------------------------------------------------------- */

/* MicrogameObject.playback. */
enum AnimationPlayback {
    PLAYBACK_HOLD = 0,     /* stays on a frame */
    PLAYBACK_ONCE = 1,     /* stops on the last frame; sets animationEnded once */
    PLAYBACK_LOOP = 2
};
/* MicrogameObject.rate: an index into gAnimationFrameTimes, the time per frame in
 * 20.12 ticks: 60, 30, 15, 7.5, 3.75. -1 uses the art's own setting
 * (GetObjectArtRate). */
#define ANIMATION_RATES 5
#define ANIMATION_RATE_DEFAULT (-1)

/* ---- Rules -------------------------------------------------------------
 * Condition kinds are enum ConditionKind in wwdiy/microgame.h. The tests
 * below are args[0] (the mode) of each kind, from CheckMicrogameRuleTriggers. */
enum TouchTest {
    TOUCH_OBJECT = 0,        /* this object was tapped */
    TOUCH_SCREEN = 1         /* the play area was touched */
};
enum TimeTest {
    TIME_AT_STEP = 0,        /* args[1] is the step */
    TIME_RANDOM_STEP = 1     /* MicrogameObject.randomDelay, rolled in args[1]..args[2] */
};
enum ContactTest {
    CONTACT_STARTED = 0,     /* MicrogameObject.touchStarted */
    CONTACT_TOUCHING = 1     /* MicrogameObject.touching */
};
/* args[6] of a contact condition. */
enum ContactShape {
    CONTACT_OBJECT = 0,      /* args[1] is the other object */
    CONTACT_RECTANGLE = 1    /* args[2..5] is the rectangle */
};
/* args[1] of a switch condition (args[0] is the object, -1 for none). */
enum SwitchTest {
    SWITCH_TURNED_ON = 0,
    SWITCH_IS_ON = 1,
    SWITCH_TURNED_OFF = 2,
    SWITCH_IS_OFF = 3
};
enum AnimationTest {
    ANIMATION_IS_ART = 0,    /* args[1] is the art */
    ANIMATION_ENDED = 1
};
enum OutcomeTest {
    OUTCOME_WON_NOW = 0,     /* wonThisTick */
    OUTCOME_LOST_NOW = 1,
    OUTCOME_WON = 2,
    OUTCOME_LOST = 3,
    OUTCOME_NOT_WON = 4,
    OUTCOME_NOT_LOST = 5
};

/* RuleAction.kind (ExecuteMicrogameRuleActions). */
enum ActionKind {
    ACTION_NONE = 0,
    ACTION_MOVE = 1,         /* mode: enum MoveMode */
    ACTION_SWITCH = 2,       /* mode 0 on, 1 off */
    ACTION_LOSE = 3,
    ACTION_ANIMATION = 4,    /* mode 0 play args[0..2] (art, playback, rate), 1 stop */
    ACTION_SOUND = 5,        /* queues sound mode * 8 + args[0] */
    ACTION_EFFECT = 6,       /* Display::effect(mode, tempo) */
    ACTION_START_POSITION = 7 /* rule 0 action 1 only: mode 1 = attached to
                               * args[2]; START_* fields in wwdiy/microgame.h */
};
/* RuleAction.mode of ACTION_MOVE. */
enum MoveMode {
    MOVE_TRAVEL = 0,         /* towards a direction or point: MOTION_TRAVELLING */
    MOVE_STOP = 1,
    MOVE_PLACE = 2,          /* jump to a point or random spot, or attach */
    MOVE_SWAP = 3,           /* swap positions with args[0] */
    MOVE_IN_AREA = 4,        /* MOTION_WANDERING; MicrogameObject.movementArgs */
    MOVE_FOLLOW = 5          /* MOTION_FOLLOWING */
};
/* The saved bit field of ACTION_MOVE's mode (DecodeMicrogameRulesAndInitializeObjects,
 * DrawMoveModeIconSprite). */
#define ACTION_MOVE_MODE_BIT 4
#define ACTION_MOVE_MODE_WIDTH 4
/* Icons 23-28 of the ov019 editor's image 2 show the six move modes
 * (DrawMoveModeIconSprite: icon MOVE_MODE_ICON_FIRST + mode). */
#define MOVE_MODE_ICON_FIRST 23
/* movementArgs[MOVE_ROAM_STYLE] of MOVE_IN_AREA, by the editor's names
 * (messages 0x1400ED-F0). UpdateMicrogameObjectMotion runs them;
 * StartMicrogameBoundedMotion starts the last two. */
enum RoamStyle {
    ROAM_WIGGLE = 0,         /* turns at random every tick, up to 90 degrees at 1 pixel a tick */
    ROAM_INSECT = 1,         /* the same, up to 17 degrees (gRoamTurnRange) */
    ROAM_REFLECT = 2,        /* straight on, reflecting off the area's edges */
    ROAM_BOUNCE = 3          /* falls and bounces off the bottom, at half speed sideways */
};
/* RuleAction.mode of ACTION_EFFECT (messages 0x1400AC-AF). */
enum EffectMode {
    EFFECT_FLASH = 0,        /* the stage flashes white */
    EFFECT_SHAKE = 1,
    EFFECT_CONFETTI = 2,     /* played once per microgame (onceEffectPlayed) */
    EFFECT_FREEZE = 3        /* sets MicrogameRuntime.frozen: rules and motion stop */
};
/* The sounds of ACTION_SOUND, bank * 8 + entry: the editor's categories and
 * names (messages 0x1400FA + bank and 0x140102 + sound). */
enum MicrogameSound {
    /* 0: Action */
    SOUND_EXPLOSION = 0, SOUND_GLASS = 1, SOUND_GONG = 2, SOUND_SPRING = 3,
    SOUND_PISTOL = 4, SOUND_SLICE = 5, SOUND_CAMERA = 6, SOUND_SPLASH = 7,
    /* 1: Computer */
    SOUND_CORRECT = 8, SOUND_INCORRECT = 9, SOUND_SWITCH = 10, SOUND_INPUT = 11,
    SOUND_FALLING = 12, SOUND_WIGGLE = 13, SOUND_RISING = 14, SOUND_VICTORY = 15,
    /* 2: Sports */
    SOUND_BATTING = 16, SOUND_SWING = 17, SOUND_IMPACT = 18, SOUND_KICK = 19,
    SOUND_RACQUET = 20, SOUND_BOWLING = 21, SOUND_SUNK_PUTT = 22, SOUND_WHISTLE = 23,
    /* 3: General */
    SOUND_FRYING_PAN = 24, SOUND_BELL = 25, SOUND_KNIFE_CHOP = 26, SOUND_CELL_PHONE = 27,
    SOUND_SHAVER = 28, SOUND_OLD_PHONE = 29, SOUND_POPPED_CORK = 30, SOUND_WATER = 31,
    /* 4: Body */
    SOUND_SNEEZE = 32, SOUND_SNAP = 33, SOUND_MUNCHING = 34, SOUND_GULP = 35,
    SOUND_PUNCH = 36, SOUND_FOOT_STAMP = 37, SOUND_GASP = 38, SOUND_APPLAUSE = 39,
    /* 5: Creature */
    SOUND_CAT = 40, SOUND_BIG_DOG = 41, SOUND_PIG = 42, SOUND_SMALL_DOG = 43,
    SOUND_WOLF = 44, SOUND_CROW = 45, SOUND_TIGER = 46, SOUND_WING_FLAP = 47,
    /* 6: Voice */
    SOUND_BABY = 48, SOUND_GIGGLE = 49, SOUND_SCREAM = 50, SOUND_BUMMED = 51,
    SOUND_KUNG_FU = 52, SOUND_LETS_FIGHT = 53, SOUND_CHEERING = 54, SOUND_BOOING = 55,
    /* 7: 8-Bit */
    SOUND_MARIO_JUMP = 56, SOUND_COIN = 57, SOUND_POWER_UP = 58, SOUND_POWER_DOWN = 59,
    SOUND_SHELL_KICK = 60, SOUND_CANNON = 61, SOUND_STRUCK = 62, SOUND_BARREL_HOP = 63
};

/* ---- Runtime fields -------------------------------------------------- */

/* MicrogameRuntime.clock .. sendUpdates (0x08-0x24) is one tempo timing block,
 * the same layout as MusicTiming in wwdiy/music_editor.h. ConstructTempoTiming
 * (0x020346c0) builds it with bpm 120, InitTempoTiming starts it at a step,
 * and AdvanceTempoTiming (0x020348c4) advances it by one tick at the end
 * of every tick of AdvanceMicrogameSimulation. When stepReached is set the
 * engine calls Display::update(step, tempo, flipX), which plays that step of
 * the song (PlayMicrogameMusicStep). */
typedef struct MicrogameTiming {
    int swingActive;      /* 0x00 copied from swing on every even step */
    int swing;            /* 0x04 game byte GAME_TIMER_SETTING (the song's first
                           * byte); nonzero alternates long and short steps */
    int bpm;              /* 0x08 */
    int step;             /* 0x0C MicrogameRuntime.displaySetting */
    int stepTime;         /* 0x10 time into the step; a new step at MICROGAME_STEP_TIME */
    int position;         /* 0x14 */
    unsigned char stepReached; /* 0x18 MicrogameRuntime.sendUpdates */
    unsigned char pad19[3];
} MicrogameTiming;
MICROGAME_ENGINE_FIELD(MicrogameTiming, step, 0x0C);
MICROGAME_ENGINE_FIELD(MicrogameTiming, stepReached, 0x18);
#define MICROGAME_TIMING(runtime) ((MicrogameTiming *)(runtime)->clock)
/* With swing on, even steps are long and odd steps short; together they
 * last two plain steps (InitTempoTiming, SeekTempoTiming). */
#define TIMING_SWING_LONG_STEP 0xA000
#define TIMING_SWING_SHORT_STEP 0x5000
MICROGAME_ENGINE_CHECK(TIMING_SWING_LONG_STEP + TIMING_SWING_SHORT_STEP == 2 * MICROGAME_STEP_TIME);
MICROGAME_ENGINE_CHECK(OFFSET_OF(MicrogameRuntime, clock) + OFFSET_OF(MicrogameTiming, step) ==
                       OFFSET_OF(MicrogameRuntime, displaySetting));
MICROGAME_ENGINE_CHECK(OFFSET_OF(MicrogameRuntime, clock) + OFFSET_OF(MicrogameTiming, stepReached) ==
                       OFFSET_OF(MicrogameRuntime, sendUpdates));

/* The saved song sits just before the rules: a 7-byte header and two
 * 0x114-byte patterns (MusicSong / MusicPattern in wwdiy/music.h).
 * GAME_TIMER_SETTING is its first byte. */
#define GAME_SONG 0xb95a
#define GAME_SONG_SIZE (7 + 2 * 0x114)
MICROGAME_ENGINE_CHECK(GAME_SONG == GAME_TIMER_SETTING);
MICROGAME_ENGINE_CHECK(GAME_SONG + GAME_SONG_SIZE == GAME_RULES);
/* The song is a MusicSong cut to its first GAME_SONG_PATTERNS patterns;
 * InitGameSongPatterns clears both, and GetGameSongNote /
 * _0203154c read pattern 0's notes and drums. */
#define GAME_SONG_PATTERNS 2

MICROGAME_ENGINE_FIELD(MicrogameRuntime, game, 0x00);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, display, 0x04);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, clock, 0x08);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, displaySetting, 0x14);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, sendUpdates, 0x20);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, untimed, 0x24);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, paused, 0x25);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, wasFrozen, 0x26);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, frozen, 0x27);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, screenTouched, 0x28);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, onceEffectPlayed, 0x29);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, timeAfterResult, 0x30);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, tickRemainder, 0x34);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, lost, 0x41);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, wonThisTick, 0x42);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, flipX, 0x44);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, flipY, 0x45);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, firstBeat, 0x4C);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, sounds.soundIds, 0x277C4);
MICROGAME_ENGINE_FIELD(MicrogameRuntime, sounds.x, 0x277E4);
MICROGAME_ENGINE_CHECK(sizeof(MicrogameRuntime) == 0x321e4);

MICROGAME_ENGINE_FIELD(MicrogameObject, switchOn, 0x03);
MICROGAME_ENGINE_FIELD(MicrogameObject, animationFlag, 0x05);
MICROGAME_ENGINE_FIELD(MicrogameObject, animationEnded, 0x06);
MICROGAME_ENGINE_FIELD(MicrogameObject, x, 0x08);
MICROGAME_ENGINE_FIELD(MicrogameObject, y, 0x0C);
MICROGAME_ENGINE_FIELD(MicrogameObject, offsetX, 0x10);
MICROGAME_ENGINE_FIELD(MicrogameObject, motion, 0x18);
MICROGAME_ENGINE_FIELD(MicrogameObject, speed, 0x1C);
MICROGAME_ENGINE_FIELD(MicrogameObject, parent, 0x20);
MICROGAME_ENGINE_FIELD(MicrogameObject, targetX, 0x24);
MICROGAME_ENGINE_FIELD(MicrogameObject, movementArgs, 0x2C);
MICROGAME_ENGINE_FIELD(MicrogameObject, angle, 0x44);
MICROGAME_ENGINE_FIELD(MicrogameObject, velocityX, 0x48);
MICROGAME_ENGINE_FIELD(MicrogameObject, velocityY, 0x4C);
MICROGAME_ENGINE_FIELD(MicrogameObject, art, 0x54);
MICROGAME_ENGINE_FIELD(MicrogameObject, playback, 0x58);
MICROGAME_ENGINE_FIELD(MicrogameObject, rate, 0x5C);
MICROGAME_ENGINE_FIELD(MicrogameObject, elapsed, 0x64);
MICROGAME_ENGINE_FIELD(MicrogameObject, touchStarted, 0x8C);

/* Retail code often reaches object `i` through the address
 * (unsigned char *)runtime + i * sizeof(MicrogameObject), with the offset of `objects`
 * (0x50) added to every field offset. &runtime->objects[i] adds the 0x50 to
 * the base once and compiles differently, so matched sources keep the
 * shifted base and read fields through MICROGAME_SHIFTED_OBJECT(base). */
#define MICROGAME_OBJECT_SIZE 0x2a14
#define MICROGAME_SHIFTED_BASE(runtime, i) ((unsigned char *)(runtime) + (i) * MICROGAME_OBJECT_SIZE)
#define MICROGAME_SHIFTED_OBJECT(base) \
    ((MicrogameObject *)((unsigned char *)(base) + OFFSET_OF(MicrogameRuntime, objects)))
MICROGAME_ENGINE_CHECK(sizeof(MicrogameObject) == MICROGAME_OBJECT_SIZE);

/* ---- Display ------------------------------------------------------------
 * Display (wwdiy/microgame.h) leaves some virtual slots unnamed. The engine
 * calls these through the vtable; the byte offset in the vtable is slot * 4. */
#define DISPLAY_SLOT_RESTART 4     /* RestartMicrogameRuntime, after copying flipX/flipY */
#define DISPLAY_SLOT_PAUSE 5       /* PauseMicrogame, which sets paused */
#define DISPLAY_SLOT_RESUME 6      /* ResumeMicrogame, which clears paused */
#define DISPLAY_SLOT_9 9           /* DrawMicrogameBackground */
/* RenderAllMicrogameObjects: (object, layer). Layer 0 for every object, then
 * 1, 2, ... in the game's object order (GetObjectInOrder). */
#define DISPLAY_SLOT_SET_LAYER 11

/* The data fields at the start of the display object (MicrogameDisplay
 * below). */
typedef struct DisplayFields {
    void **vtable;
    int pad4;
    unsigned char flipX;  /* 0x08 copies of MicrogameRuntime.flipX/flipY */
    unsigned char flipY;
} DisplayFields;
MICROGAME_ENGINE_FIELD(DisplayFields, flipX, 0x08);

/* ---- The main display ---------------------------------------------------
 * The Display of the main binary (vtable gMicrogameDisplayVtable; the slot list is in
 * wwdiy/microgame.h). ov020 keeps one at scene + 0x3F824 for the runtime,
 * the ov019 editor two (SetMicrogameDisplayGame with DISPLAY_TARGET_MAIN and
 * DISPLAY_TARGET_SUB). It draws each object as a sprite of its own and the
 * background as a BG, plays the game's song and sounds, and shows the
 * effects. Constructor ConstructMicrogameDisplay, destructors
 * DestructMicrogameDisplay / DeleteMicrogameDisplay. */

/* One object's sprite (0x118 bytes, ConstructDisplaySprite). The first 0xC8 bytes
 * are the widget base (ConstructDisplayObject). */
typedef struct DisplaySprite {
    void *vtable;
    unsigned char pad4[0x10 - 0x4];
    short drawX;                 /* 0x10 probably the screen point the art is centred on */
    short drawY;                 /* 0x12 (BuildObjectSpriteAttributes) */
    short x;                     /* 0x14 the object's play position + DISPLAY_SCREEN_OFFSET */
    short y;                     /* 0x16 (DrawMicrogameDisplayObject, slot 10) */
    unsigned char drawOrder;     /* 0x18 OAM order (NNS_G2dEntryOamManExOam): 0, or the
                                  *      object's place in the object order + 1 */
    unsigned char pad19[0x20 - 0x19];
    unsigned char flags;         /* 0x20 widget flags; bit 3 visible */
    unsigned char pad21[0x38 - 0x21];
    short shakeX;                /* 0x38 minus the BG shift while the screen shakes;
                                  *      probably an x offset */
    unsigned char pad3A[0x40 - 0x3A];
    unsigned char flags40;       /* 0x40 bit 0 must be set for the sprite to be drawn */
    unsigned char pad41[0xBC - 0x41];
    unsigned char id;            /* 0xBC the object number (InitMicrogameDisplay) */
    unsigned char padBD[0xC8 - 0xBD];
    unsigned char *game;         /* 0xC8 the loaded game; nothing is drawn without it */
    unsigned char shown;         /* 0xCC nonzero to draw */
    unsigned char padCD[3];
    int target;                  /* 0xD0 VRAM target flags: GRAPHICS_MAIN_ENGINE picks the
                                  *      main OAM list, else the sub one */
    unsigned short priority;     /* 0xD4 OAM priority, 3 */
    unsigned short firstTile;    /* 0xD6 OAM tile of objectTiles block 0 (DISPLAY_FIRST_TILE) */
    unsigned short palette;      /* 0xD8 OAM palette: MicrogameDisplay.objPalette */
    unsigned short padDA;
    int unknownDC;               /* 0xDC 1 at construction */
    int object;                  /* 0xE0 */
    int art;                     /* 0xE4 */
    int frame;                   /* 0xE8 */
    unsigned char unknownEC;     /* 0xEC 0 at construction */
    unsigned char padED[3];
    int unknownF0;               /* 0xF0 1 at construction */
    int rate;                    /* 0xF4 index into gDisplayFrameTimes; -1 the art's own */
    int elapsed;                 /* 0xF8 20.12 ticks of the animation played */
    short offsetX;               /* 0xFC added to drawX/drawY */
    short offsetY;               /* 0xFE */
    unsigned char pad100;
    unsigned char switchOn;      /* 0x101 the object's switch (slot 10's last argument) */
    unsigned char flipX;         /* 0x102 copies of MicrogameDisplay.flipX/flipY */
    unsigned char flipY;         /* 0x103 */
    /* 0x104 a widget kept at the art's top-right corner, showing its own
     * animation + switchOn (PositionObjectSpriteOverlays). */
    unsigned char *cornerWidget;
    unsigned char *centreWidget; /* 0x108 a widget kept at the object's position */
    int block;                   /* 0x10C first art block of the frame (UpdateDisplaySpriteFrame) */
    unsigned char *pixels;       /* 0x110 that block in the game (GetArtBlockPixels) */
    int size;                    /* 0x114 art size n: (n + 1) * 16 pixels square */
} DisplaySprite;
MICROGAME_ENGINE_FIELD(DisplaySprite, drawX, 0x10);
MICROGAME_ENGINE_FIELD(DisplaySprite, x, 0x14);
MICROGAME_ENGINE_FIELD(DisplaySprite, drawOrder, 0x18);
MICROGAME_ENGINE_FIELD(DisplaySprite, flags, 0x20);
MICROGAME_ENGINE_FIELD(DisplaySprite, shakeX, 0x38);
MICROGAME_ENGINE_FIELD(DisplaySprite, flags40, 0x40);
MICROGAME_ENGINE_FIELD(DisplaySprite, id, 0xBC);
MICROGAME_ENGINE_FIELD(DisplaySprite, game, 0xC8);
MICROGAME_ENGINE_FIELD(DisplaySprite, target, 0xD0);
MICROGAME_ENGINE_FIELD(DisplaySprite, palette, 0xD8);
MICROGAME_ENGINE_FIELD(DisplaySprite, object, 0xE0);
MICROGAME_ENGINE_FIELD(DisplaySprite, rate, 0xF4);
MICROGAME_ENGINE_FIELD(DisplaySprite, offsetX, 0xFC);
MICROGAME_ENGINE_FIELD(DisplaySprite, switchOn, 0x101);
MICROGAME_ENGINE_FIELD(DisplaySprite, cornerWidget, 0x104);
MICROGAME_ENGINE_FIELD(DisplaySprite, block, 0x10C);
MICROGAME_ENGINE_FIELD(DisplaySprite, size, 0x114);
MICROGAME_ENGINE_CHECK(sizeof(DisplaySprite) == 0x118);
/* DisplaySprite.flags bit 3: visible (SetControlVisibility). */
#define DISPLAY_SPRITE_VISIBLE_BIT 3
#define DISPLAY_SPRITE_SIZE 0x118
MICROGAME_ENGINE_CHECK(sizeof(DisplaySprite) == DISPLAY_SPRITE_SIZE);

/* The display object. */
typedef struct MicrogameDisplay {
    void **vtable;               /* 0x0000 gMicrogameDisplayVtable */
    unsigned char *game;         /* 0x0004 the game shown (SetMicrogameDisplayGame); null for none */
    unsigned char flipX;         /* 0x0008 as DisplayFields */
    unsigned char flipY;         /* 0x0009 */
    unsigned char pad000A[2];
    int target;                  /* 0x000C VRAM target flags, DISPLAY_TARGET_MAIN or _SUB;
                                  *        slot 10 copies it to the sprites */
    int bgPalette;               /* 0x0010 BG palette row of the background */
    int objPalette;              /* 0x0014 OBJ palette row of the sprites */
    DisplaySprite sprites[MICROGAME_OBJECTS]; /* 0x0018 one per object */
    unsigned char normalPalette[0xC];   /* 0x1080 BNorm.NCLR (Menu/Misc) */
    unsigned char negativePalette[0xC]; /* 0x108C BNega.NCLR, used while frozen */
    /* 0x1098 sound handles (8 bytes each) of sound players
     * DISPLAY_NOTE_PLAYER + track, one per melodic track. */
    unsigned char notePlayers[4][8];
    unsigned char drumPlayer[8];        /* 0x10B8 DISPLAY_DRUM_PLAYER */
    unsigned char sound10C0[8];         /* 0x10C0 */
    unsigned char soundPlayer[8];       /* 0x10C8 DISPLAY_SOUND_PLAYER (slot 17) */
    unsigned char resultPlayer[8];      /* 0x10D0 wonSound / lostSound (slots 19, 20) */
    int flashTime;               /* 0x10D8 20.12 ticks of the flash left (effect 0) */
    int shakeTime;               /* 0x10DC 20.12 ticks of the shake left (effect 1) */
    /* 0x10E0 a widget list of particles (effect 2; PrepareConfettiFall
     * sends them from the top of the screen to the bottom), or null. */
    unsigned char *particles;
    unsigned char frozen;        /* 0x10E4 set by effect 3: negative palettes, no more effects */
    unsigned char pad10E5[0x10EC - 0x10E5];
    /* 0x10EC the background: a 24 x 16-tile 4-bit canvas (192 x 128) that
     * LoadMicrogameDisplayBackground fills from GAME_BACKGROUND. It starts a larger
     * image object (ConstructBitmapData, DestructBitmapData). */
    CanvasSurface background;
    unsigned char pad1114[0x116C - 0x1114];
    /* 0x116C the BG that shows `background` (InitTileLayer,
     * SetTileLayer(&backgroundLayer, &background, 23, 1),
     * MapTileLayerToBg in slot 9). */
    unsigned char backgroundLayer[0xC];
    /* 0x1178 DISPLAY_OBJECT_TILES_SIZE bytes: the art blocks of every frame
     * in OBJ tile order (BuildObjectAnimationTiles), copied to OBJ VRAM at
     * DISPLAY_OBJECT_TILES_VRAM. */
    unsigned char *objectTiles;
    /* 0x117C added once per used object by CountMicrogameObjectOams,
     * which counts the OAM entries the objects need; probably OAM entries
     * of an object's extra widgets. 0 at construction. */
    int extraOams;
    short wonSound;              /* 0x1180 sound played by slot 19 (0xBC); -1 none */
    short lostSound;             /* 0x1182 sound played by slot 20 (0xBD); -1 none */
    unsigned char musicOn;       /* 0x1184 PlayMicrogameMusicStep plays only while set; 1 */
    unsigned char pad1185[3];
} MicrogameDisplay;
MICROGAME_ENGINE_FIELD(MicrogameDisplay, game, 0x0004);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, flipX, 0x0008);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, target, 0x000C);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, objPalette, 0x0014);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, sprites, 0x0018);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, normalPalette, 0x1080);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, notePlayers, 0x1098);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, drumPlayer, 0x10B8);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, soundPlayer, 0x10C8);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, resultPlayer, 0x10D0);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, flashTime, 0x10D8);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, particles, 0x10E0);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, frozen, 0x10E4);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, background, 0x10EC);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, backgroundLayer, 0x116C);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, objectTiles, 0x1178);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, wonSound, 0x1180);
MICROGAME_ENGINE_FIELD(MicrogameDisplay, musicOn, 0x1184);
/* ov020 keeps the display between the runtime (0xD640 + 0x321E4) and the
 * round list (0x409AC). */
MICROGAME_ENGINE_CHECK(sizeof(MicrogameDisplay) == 0x1188);
MICROGAME_ENGINE_CHECK(OFFSET_OF(DisplayFields, flipX) == OFFSET_OF(MicrogameDisplay, flipX));
/* As with MICROGAME_SHIFTED_OBJECT: some display routines reach sprite i
 * through display + i * 0x118 and add the offset of `sprites` (0x18) to
 * the field offset; &display->sprites[i] compiles differently there. */
#define DISPLAY_SHIFTED_BASE(display, i) ((unsigned char *)(display) + (i) * DISPLAY_SPRITE_SIZE)
#define DISPLAY_SHIFTED_SPRITE(base) \
    ((DisplaySprite *)((unsigned char *)(base) + OFFSET_OF(MicrogameDisplay, sprites)))

/* The play area is drawn at (32, 32) on the screen: slot 10 adds this to
 * the position, slots 13 and 14 subtract it from the touch point, and slot
 * 12 accepts touches at x 32-223, y 32-159. */
#define DISPLAY_SCREEN_OFFSET 32
/* MicrogameDisplay.target values (GRAPHICS_* flags of wwdiy/canvas.h). */
#define DISPLAY_TARGET_MAIN 0x18   /* GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ: ov020, ov019 */
#define DISPLAY_TARGET_SUB 0x28    /* GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ: ov019's second display */
/* MicrogameDisplay.objectTiles: 256 art blocks of 0x80 bytes, at OBJ VRAM
 * offset 0x18000 (0x020343ac). OBJ tiles count in 0x80-byte units there,
 * so block b is OBJ tile DISPLAY_FIRST_TILE + b. */
#define DISPLAY_OBJECT_TILES_SIZE 0x8000
#define DISPLAY_OBJECT_TILES_VRAM 0x18000
#define DISPLAY_FIRST_TILE 768
#define DISPLAY_BLOCK_SHIFT 7      /* bytes = block << 7 */
/* Art of size 2 (48 x 48 pixels) has no OBJ shape of its own: its 6 x 6
 * tiles are drawn as four OBJs, 32x32, 16x32, 32x16 and 16x16, at these
 * tile offsets from the frame's first block (BuildObjectAnimationTiles
 * copies the tiles in that order, BuildObjectSpriteAttributes draws them).
 * The other sizes are one square OBJ of 16, 32 or 64 pixels. */
#define DISPLAY_ART_SIZE_48 2
#define DISPLAY_48_TALL_TILE 4
#define DISPLAY_48_WIDE_TILE 6
#define DISPLAY_48_SMALL_TILE 8
/* The OBJ budget: PrepareConfettiFall shows at most this many OAM
 * entries less those the objects use. */
#define DISPLAY_OAM_BUDGET 96

/* Sound players and sequence archives (PlayMicrogameMusicStep,
 * PlayMicrogameSound, StopMicrogameDisplaySounds). Note n
 * (0-24) of instrument i is sequence (i % 8) * 25 + n of archive i / 8;
 * drum d of kit k is sequence k * 14 + d of archive 6; sound s is
 * sequence s of archive 7. */
#define DISPLAY_NOTE_PLAYER 11     /* + track 0-3 */
#define DISPLAY_DRUM_PLAYER 15
#define DISPLAY_SOUND_PLAYER 7
#define DISPLAY_DRUM_ARCHIVE 6
#define DISPLAY_SOUND_ARCHIVE 7
/* The song plays faster and higher with the tempo: the tempo ratio is
 * tempo * 256 / 120, and the pitch rises by 384 (6 semitones of 64) per
 * 120 bpm, rounded down to whole semitones. */
#define DISPLAY_TEMPO_RATIO_ONE 256
#define DISPLAY_PITCH_PER_TEMPO 384
#define DISPLAY_SEMITONE 64
/* Effect lengths in 20.12 ticks. The flash lightens the BG palette by
 * |ticks left * 4 - 32| (the most at the start and the end); the shake
 * moves BG0, BG3 and the sprites by +-2 pixels, switching every 4 ticks. */
#define DISPLAY_FLASH_TIME 0x10000
#define DISPLAY_SHAKE_TIME (30 << 12)
#define DISPLAY_SHAKE_PIXELS 2

/* ---- Tutorial scripts -----------------------------------------------------
 * The tutorial scripts of the main binary (0x02034a4c-0x02034f8c): the
 * files TutG1_1.E-TutG3_8.E, TutR1_1.E and TutM1_1.E (names in
 * gTutorialFileNames), each an array of 0x44-byte commands. */
typedef struct TutorialCommand {
    int opcode;                  /* 0x00 0 or TUTORIAL_OP_END ends the file */
    int unknown4;
    int label;                   /* 0x08 the label of a TUTORIAL_OP_LABEL */
    int args[14];
} TutorialCommand;
MICROGAME_ENGINE_CHECK(sizeof(TutorialCommand) == 0x44);
#define TUTORIAL_OP_LABEL 36       /* JumpToScriptLabel looks for these */
#define TUTORIAL_OP_END 0x4A

typedef struct TutorialScript {
    int unknown0;
    TutorialCommand *commands;   /* 0x04 the loaded file (heap), null for none */
    TutorialCommand current;     /* 0x08 a copy of commands[index]; opcode 0 when stopped */
    unsigned char pad4C[0x8C - 0x4C];
    int callStack[8][2];         /* 0x8C (file, index) pairs (CallTutorialFile) */
    int depth;                   /* 0xCC entries used in callStack */
    int file;                    /* 0xD0 index into gTutorialFileNames, the file names; -1 none */
    int index;                   /* 0xD4 the command being run */
    int count;                   /* 0xD8 commands before the end */
    int messageBank;             /* 0xDC freed by StopTutorialScript; -1 none */
    int kind;                    /* 0xE0 enum SaveKind: a game, record or comic tutorial */
    int series;                  /* 0xE4 the series of a game tutorial, 0-2 */
    int level;                   /* 0xE8 the lesson in the series */
} TutorialScript;
MICROGAME_ENGINE_FIELD(TutorialScript, current, 0x08);
MICROGAME_ENGINE_FIELD(TutorialScript, callStack, 0x8C);
MICROGAME_ENGINE_FIELD(TutorialScript, depth, 0xCC);
MICROGAME_ENGINE_FIELD(TutorialScript, messageBank, 0xDC);
MICROGAME_ENGINE_FIELD(TutorialScript, file, 0xD0);
MICROGAME_ENGINE_FIELD(TutorialScript, count, 0xD8);
MICROGAME_ENGINE_FIELD(TutorialScript, level, 0xE8);
/* Tutorial file numbers: TutG1_1-6 are 0-5, TutG2_1-8 6-13, TutG3_1-8
 * 14-21, TutR1_1 22, TutM1_1 23. */
#define TUTORIAL_FILE_SERIES_2 6
#define TUTORIAL_FILE_RECORD 22
#define TUTORIAL_FILE_COMIC 23

#endif
