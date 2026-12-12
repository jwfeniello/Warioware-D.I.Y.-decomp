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
#define MICROGAME_DEFAULT_TEMPO 120      /* ConstructMicrogameRuntime */
#define MICROGAME_TEMPO_BASE 120         /* ticks per frame = tempo / 120 */

/* Length setting (game byte GAME_LENGTH_SETTING). */
enum MicrogameLength {
    MICROGAME_LENGTH_SHORT = 0,          /* 32 steps (4 s at tempo 120) */
    MICROGAME_LENGTH_LONG = 1,           /* 64 steps */
    MICROGAME_LENGTH_UNTIMED = 2         /* no time limit; sets MicrogameRuntime.untimed */
};
/* data_020b7d0c holds the step count per length: { 32, 64 }. Time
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
/* The countdown before time runs out: IsSequenceBeatMinus13/9/5 fire as the
 * step counter leaves (length - 13), (length - 9) and (length - 5). ov020
 * shows "3", "2", "1" on them (UpdateSceneSequence). */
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
/* data_020b7d28: speed setting 0-4 -> 20.12 pixels per tick
 * (0.5, 1, 1.5, 3, 6). */
#define MICROGAME_SPEEDS 5

/* Art size: GetObjectAnimationByte(game, object) gives n, and the art is
 * (n + 1) * 16 pixels square, made of 8x8 4-bit tiles. */
#define MICROGAME_ART_SIZE(n) (((n) + 1) * 16)

/* ---- Animation -------------------------------------------------------- */

/* MicrogameObject.playback. */
enum AnimationPlayback {
    PLAYBACK_STOPPED = 0,
    PLAYBACK_ONCE = 1,     /* stops on the last frame; sets animationEnded once */
    PLAYBACK_LOOP = 2
};
/* MicrogameObject.rate: an index into data_020b7d3c, the time per frame in
 * 20.12 ticks: 60, 30, 15, 7.5, 3.75. -1 uses the art's own setting
 * (GetObjectAnimationByte15). */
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
    ACTION_EFFECT = 6        /* Display::effect(mode, tempo) */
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
/* movementArgs[MOVE_MODE] of MOVE_IN_AREA (StartMicrogameBoundedMotion). */
enum AreaPattern {
    AREA_RANDOM_DIRECTION = 2,
    AREA_LEFT_RIGHT = 3
};
/* RuleAction.mode of ACTION_EFFECT. */
enum EffectMode {
    EFFECT_0 = 0,
    EFFECT_1 = 1,
    EFFECT_ONCE = 2,         /* played once per microgame (onceEffectPlayed) */
    EFFECT_FREEZE = 3        /* sets MicrogameRuntime.frozen: rules and motion stop */
};

/* ---- Runtime fields -------------------------------------------------- */

/* MicrogameRuntime.clock .. sendUpdates (0x08-0x24) is one tempo timing block,
 * the same layout as MusicTiming in wwdiy/music_editor.h. ConstructFadeState
 * (0x020346c0) builds it with bpm 120, InitTempoTiming starts it at a step,
 * and StepMicrogameSimulation (0x020348c4) advances it by one tick at the end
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
#define DISPLAY_SLOT_PAUSE 5       /* StartPlaybackVirtual, which sets paused */
#define DISPLAY_SLOT_RESUME 6      /* StopPlaybackVirtual, which clears paused */
#define DISPLAY_SLOT_9 9           /* CallChildVirtual24 */
/* RenderAllMicrogameObjects: (object, layer). Layer 0 for every object, then
 * 1, 2, ... in the game's object order (GetMicrogameObjectSlotOrder). */
#define DISPLAY_SLOT_SET_LAYER 11

/* The data fields at the start of the display object. */
typedef struct DisplayFields {
    void **vtable;
    int pad4;
    unsigned char flipX;  /* 0x08 copies of MicrogameRuntime.flipX/flipY */
    unsigned char flipY;
} DisplayFields;
MICROGAME_ENGINE_FIELD(DisplayFields, flipX, 0x08);

#endif
