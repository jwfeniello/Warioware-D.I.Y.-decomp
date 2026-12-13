/* The staff roll (ov011, scene mode 32), class CStaff (RTTI name "6CStaff"
 * at data_ov011_021e5bf0). Its graphics are Menu/Staff (Staffroll*,
 * StaffBoard*, StaffEarth*, Staff{Black,Blue,Red}{On,Off}.NSCR,
 * StaffCopyRights_*.NSCR) and its texts message bank 0x3A, MesgStaff.bmg
 * (roles, staff names and three closing lines). The Factory settings
 * screen opens it with its sixth item (FACTORY_ITEM_MODE_32 in
 * wwdiy/factory_settings.h), shown once a save progress flag is set.
 *
 * The credits are a game: 63 sections, each a role shown on a board on
 * the sub screen and up to six staff names carried in by creatures on
 * the touch screen. Touching a creature frees its name and scores a
 * point (three digits on the sub screen). Every 10 points the scrolling
 * board behind changes colour and lights up one more part. A figure
 * hangs down between the screens at each section's start; three touches
 * knock it down. A pause button opens a continue / quit menu. Freeing
 * every name gives "Perfect! Congratulations!" and sets an unlock in the
 * save data; leaving saves the data if it changed.
 *
 * StaffRoll derives from SceneBase (wwdiy/scene.h); its own members start
 * at 0x24C8. The members come from the constructor (ConstructRecordListScene,
 * 0x021de508), the destructors and the set-up (func_ov011_021df8cc, not
 * matched yet). Only fields that matched code uses are named; the gaps are
 * padding named after their start offset. STAFF_FIELD checks each named
 * field's offset when a source includes this header. To add a field: split
 * the pad that covers its offset and add a check. C and C++ compatible,
 * plain C types only; it includes wwdiy/menu_ui.h (MenuSprite, MenuList,
 * MenuLayout, SceneFade). Field notes: the ov011 section of the menu notes
 * (docs/game_menus.md). */
#ifndef WWDIY_STAFF_ROLL_H
#define WWDIY_STAFF_ROLL_H
#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

#define STAFF_CAT2(a, b) a##b
#define STAFF_CAT(a, b) STAFF_CAT2(a, b)
#define STAFF_FIELD(type, field, offset) \
    typedef char STAFF_CAT(staff_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define STAFF_CHECK(condition) \
    typedef char STAFF_CAT(staff_check_, __LINE__)[(condition) ? 1 : -1]

#define SCENE_MODE_STAFF_ROLL 32

/* 20.12 fixed point: positions, velocities and the sequence time. */
#define STAFF_FX_ONE 0x1000
#define STAFF_FX(n) ((n) * STAFF_FX_ONE)

/* ---- Messages: bank 0x3A, MesgStaff.bmg ---------------------------------- */
#define STAFF_MESSAGE_BANK 0x3A
#define STAFF_MSG_THANKS 0x3A0000        /* "Thanks for watching all the way to the end!" */
#define STAFF_MSG_PERFECT 0x3A0001       /* "Perfect! Congratulations!" */
#define STAFF_MSG_KEEP_PLAYING 0x3A0002  /* "Keep on playing!" */
#define STAFF_MSG_ROLES 0x3A0003         /* + StaffSection.role: "Chief Director", ... */
#define STAFF_MSG_NAMES 0x3A0020         /* + StaffSection.names[]: the staff names */

/* ---- Step callbacks ------------------------------------------------------
 * gStaffSteps (data_ov011_021e5b20, 10 entries, filled by
 * __sinit_ov011_021e5a54): the scene's member functions that the sprites
 * and the fade call. A stored copy has the adjustment lowered by
 * SCENE_CALLBACK_ADJUST (see SceneCallback in wwdiy/scene.h). */
enum StaffStep {
    STAFF_STEP_PAUSE = 0,              /* 021e0464 ToggleSceneView: the pause button */
    STAFF_STEP_POKE_HANGER_HIT = 1,    /* 021e03b4 PlayTrackSoundAndToggleControl: press of
                                        * STAFF_STAGE_HANGER_HIT_MAIN */
    STAFF_STEP_POKE_HANGER = 2,        /* 021e03b4: press of STAFF_STAGE_HANGER_MAIN */
    STAFF_STEP_EXIT_3 = 3,             /* 021e0668 ExitSceneAndCommitSave (also 7, 9) */
    STAFF_STEP_RESUME = 4,             /* 021e0538 ResetSceneSelectionState */
    STAFF_STEP_PRESS_QUIT = 5,         /* 021e0578 ActivateEntryAndResetCursor */
    STAFF_STEP_FADE_OUT_QUIT = 6,      /* 021e05f8 StartSceneFadeAndSetCursor */
    STAFF_STEP_EXIT = 7,               /* 021e0668, when the closing fade ends */
    STAFF_STEP_PRESS_CONTINUE = 8,     /* 021e04c0 ActivateEntryOnceAndResetPos */
    STAFF_STEP_EXIT_AFTER_QUIT = 9     /* 021e0668, when the quit fade ends */
};
#define STAFF_STEPS 10
#define gStaffSteps target_021e5b20      /* data_ov011_021e5b20 */
#ifdef __cplusplus
extern "C" {
#endif
extern SceneCallback gStaffSteps[];
#ifdef __cplusplus
}
#endif

/* ---- The sequence --------------------------------------------------------
 * StaffRoll.sequence (ClearFiveWords, AdvanceSequenceCounter; the layout
 * of TitleSequence in wwdiy/title_screen.h): each frame the requested step,
 * if any, becomes the step with its frames and time reset; otherwise
 * frames counts up and time adds the frame time. The steps of
 * UpdateRecordListScene: */
enum StaffRollStep {
    STAFF_ROLL_INTRO = 0,              /* wait STAFF_INTRO_TIME, then lower the hanging figure */
    STAFF_ROLL_OPEN_BOARD = 1,         /* the board opens on the sub screen */
    STAFF_ROLL_SHOW_ROLE = 2,          /* the section's role appears on the board */
    STAFF_ROLL_START_SECTION = 3,      /* the creatures come in (SetupStaffSection) */
    STAFF_ROLL_SECTION = 4,            /* the creatures can be touched */
    STAFF_ROLL_THANKS = 5,             /* after the last section: thanks or perfect */
    STAFF_ROLL_EARTH = 6,              /* sub BG3 scrolls up (earthScroll) */
    STAFF_ROLL_KEEP_PLAYING = 7,       /* "Keep on playing!", the sub BG palette changes */
    STAFF_ROLL_FADE_OUT = 8,           /* waits, then fades out to STAFF_STEP_EXIT */
    STAFF_ROLL_DONE = 9
};
typedef struct StaffSequence {
    int step;                      /* +0x00 enum StaffRollStep */
    int next;                      /* +0x04 the step to start, -1 none (0 after clearing) */
    int frames;                    /* +0x08 frames in the step */
    int time;                      /* +0x0C 20.12 frame times in the step */
    int previousTime;              /* +0x10 */
} StaffSequence;
STAFF_CHECK(sizeof(StaffSequence) == 0x14);
/* Times in the sequence steps (sequence.time, frames in 20.12). */
#define STAFF_INTRO_TIME STAFF_FX(480)
#define STAFF_BOARD_TIME STAFF_FX(20)      /* step 1, and in the closing steps */
#define STAFF_ROLE_TIME STAFF_FX(70)       /* step 2 */
#define STAFF_TARGETS_TIME STAFF_FX(30)    /* step 3 */
#define STAFF_TOUCH_TIME STAFF_FX(210)     /* step 4: no touches after it; the creatures leave */
#define STAFF_SECTION_TIME STAFF_FX(240)   /* step 4 ends; also steps 5-7 */
#define STAFF_MESSAGE_TIME STAFF_FX(90)    /* steps 5, 7: the closing line */
#define STAFF_CLOSE_BOARD_TIME STAFF_FX(120) /* steps 5, 7: the board closes */
#define STAFF_ENDING_SKY_TIME STAFF_FX(240)  /* step 6 */
#define STAFF_FADE_OUT_TIME STAFF_FX(480)    /* step 8 */
/* StaffRoll.endingStep in steps 5 and 7. */
enum StaffEndingStep {
    STAFF_ENDING_WAIT = 0,
    STAFF_ENDING_BOARD_OPEN = 1,
    STAFF_ENDING_MESSAGE = 2,
    STAFF_ENDING_BOARD_CLOSED = 3
};

/* The frame time: field +0x1C of the scene's virtual base, which the code
 * reaches through the offset at vtable[-3]. */
#define STAFF_FRAME_TIME(scene) \
    (*(int *)((unsigned char *)(scene) + (*(int **)(scene))[-3] + 0x1C))

/* ---- Sections ------------------------------------------------------------
 * gStaffSections (data_ov011_021e47a0, STAFF_SECTIONS records): what each
 * section shows. A record whose role is STAFF_NO_ROLE continues the
 * previous section's role with more names (the board stays). */
#define STAFF_SECTIONS 63
#define STAFF_TARGETS 6
#define STAFF_NO_ROLE (-1)
#define STAFF_NO_NAME (-1)
typedef struct StaffSection {
    int role;                      /* +0x00 STAFF_MSG_ROLES + role; STAFF_NO_ROLE */
    int names[STAFF_TARGETS];      /* +0x04 STAFF_MSG_NAMES + name; STAFF_NO_NAME for none */
    int kinds[STAFF_TARGETS];      /* +0x1C enum StaffKind of each name's creature */
    int hits[STAFF_TARGETS];       /* +0x34 touches needed */
} StaffSection;
STAFF_CHECK(sizeof(StaffSection) == 0x4C);
#define gStaffSections target_021e47a0

/* The creatures. Kinds 0-4 take one touch each (in the table); a section
 * with a single name turns it into STAFF_KIND_BIG with 3 hits, unless it
 * is STAFF_KIND_GUARDED. The guarded one can be hit only from below and
 * only while frames % 100 is 45-85 while it stays; otherwise a touch near
 * it plays STAFF_SOUND_GUARDED_MISS. */
enum StaffKind {
    STAFF_KIND_BIG = 5,
    STAFF_KIND_GUARDED = 6
};
#define STAFF_KINDS 7
#define STAFF_LONE_HITS 3
/* gStaffBurstCounts (data_ov011_021e34e0): particles a freed creature
 * bursts into (6, 12 for BIG, 24 for GUARDED). gStaffCreatureOffsets
 * (data_ov011_021e34fc): the creature's y relative to its name
 * (-20 to -42). */
#define gStaffBurstCounts target_021e34e0
#define gStaffCreatureOffsets target_021e34fc
/* Sprite animations (on the target sprites). */
#define STAFF_ANIM_CREATURE 0x28         /* + kind (GetEntrySpriteIndex), BIG 0x2D, GUARDED 0x2E */
#define STAFF_ANIM_GUARDED_OPEN 0x2F     /* GUARDED alternates 0x2E and 0x2F */
#define STAFF_ANIM_CREATURE_LEAVING 0x30 /* + kind, its last 60 frames */
#define STAFF_ANIM_PLATE 0x37            /* the name plate */
#define STAFF_ANIM_PLATE_FREED 0x38      /* + kind % 5, when freed */
#define STAFF_ANIM_PLATE_LEAVING 0x3D    /* + kind % 5, when a freed name leaves */
#define STAFF_LEAVE_WARNING 60           /* frames before stayFrames ends */
/* OAM palettes of the name sprites (MenuSprite.attributes bits 12-15):
 * 6 normal, 7 freed, then 8-15 as a freed name leaves (fades). */
#define STAFF_NAME_PALETTE 6
#define STAFF_NAME_PALETTE_FREED 7
#define STAFF_NAME_PALETTE_FADE 8
#define STAFF_NAME_PALETTE_LAST 15
#define STAFF_NAME_FADE_DELAY 16         /* frames in STAFF_TARGET_LEAVE before the fade */
#define STAFF_GUARDED_PERIOD 100

/* A target's state (StaffTarget.state). */
enum StaffTargetState {
    STAFF_TARGET_WAIT = 0,             /* waits `delay` frames */
    STAFF_TARGET_ENTER = 1,            /* start -> rest in enterFrames */
    STAFF_TARGET_STAY = 2,             /* can be touched; leaves after stayFrames */
    STAFF_TARGET_LEAVE = 3             /* rest -> end in leaveFrames, or a freed name fades */
};

/* One name and its creature (0x54 bytes; StaffRoll.targets). Positions
 * are in pixels. */
typedef struct StaffTarget {
    int state;                     /* +0x00 enum StaffTargetState */
    int timer;                     /* +0x04 frames in the state */
    int x;                         /* +0x08 the name's position */
    int y;                         /* +0x0C */
    int frames;                    /* +0x10 frames since the section started */
    int angle;                     /* +0x14 random at the start; +0x400 a frame while it stays */
    int fadeFrames;                /* +0x18 frames leaving after it was freed */
    int startX;                    /* +0x1C */
    int startY;
    int restX;                     /* +0x24 */
    int restY;
    int endX;                      /* +0x2C */
    int endY;
    int enterFrames;               /* +0x34 */
    int leaveFrames;               /* +0x38 */
    int stayFrames;                /* +0x3C */
    int delay;                     /* +0x40 */
    int kind;                      /* +0x44 enum StaffKind */
    int creatureX;                 /* +0x48 where the creature is drawn; kept once freed */
    int creatureY;                 /* +0x4C */
    int hitsLeft;                  /* +0x50 0 once freed */
} StaffTarget;
STAFF_FIELD(StaffTarget, fadeFrames, 0x18);
STAFF_FIELD(StaffTarget, restX, 0x24);
STAFF_FIELD(StaffTarget, stayFrames, 0x3C);
STAFF_FIELD(StaffTarget, kind, 0x44);
STAFF_FIELD(StaffTarget, hitsLeft, 0x50);
STAFF_CHECK(sizeof(StaffTarget) == 0x54);

/* Formations (0x28-byte records): SetupStaffSection picks one of three
 * per name count at random (tables data_ov011_021e5ba0, 5b94, 5bb8, 5bac,
 * 5b70, 5bc4 for 1-6 names). Start and end are relative to the rest
 * position. */
typedef struct StaffFormation {
    int restX;                     /* +0x00 */
    int restY;
    int startDX;                   /* +0x08 */
    int startDY;
    int endDX;                     /* +0x10 */
    int endDY;
    int enterFrames;               /* +0x18 */
    int leaveFrames;
    int stayFrames;                /* +0x20 155 instead in half the sections (random) */
    int delay;                     /* +0x24 */
} StaffFormation;
STAFF_CHECK(sizeof(StaffFormation) == 0x28);

/* The lone target: when a section has one name, StaffRoll.lone moves it
 * (SetTargetMotionMode, UpdateSceneMotionPattern) inside STAFF_LONE_LEFT-
 * STAFF_LONE_RIGHT and top-STAFF_LONE_BOTTOM, where top is
 * STAFF_LONE_TOP minus the creature's offset (32 more for GUARDED).
 * Once freed it glides to the centre (ProcessSceneDataTable). */
enum StaffLoneMotion {
    STAFF_LONE_STILL = 0,              /* sections 0-2, and GUARDED */
    STAFF_LONE_BOUNCE = 1,             /* sections 3-12; later 1 or 2 at random */
    STAFF_LONE_JUMP = 2,               /* a random place every 45 frames */
    STAFF_LONE_BOUNCE_ANGLE = 3,       /* not chosen by the matched code */
    STAFF_LONE_WANDER = 4              /* not chosen by the matched code */
};
#define STAFF_LONE_LEFT 48
#define STAFF_LONE_RIGHT 208
#define STAFF_LONE_TOP 4
#define STAFF_LONE_BOTTOM 160
#define STAFF_LONE_SPEED STAFF_FX(2)
#define STAFF_LONE_JUMP_FRAMES 45
#define STAFF_CENTER_X 128
#define STAFF_CENTER_Y 104
#define STAFF_LONE_EASE 8              /* a freed lone name moves 1/8 of the way a frame */
typedef struct StaffLone {
    int motion;                    /* +0x00 enum StaffLoneMotion */
    int x;                         /* +0x04 20.12 */
    int y;
    int vx;                        /* +0x0C 20.12 a frame */
    int vy;
    int angle;                     /* +0x14 STAFF_LONE_WANDER: heading, 0-0xFFFF */
    int turn;                      /* +0x18 STAFF_LONE_WANDER: heading change a frame */
} StaffLone;
STAFF_CHECK(sizeof(StaffLone) == 0x1C);

/* ---- Effects ---------------------------------------------------------------- */
/* A burst particle (StaffRoll.particles, the burstSprites): flies for
 * STAFF_PARTICLE_FRAMES or until it leaves the screen. */
#define STAFF_PARTICLES 32
#define STAFF_PARTICLE_FRAMES 48
#define STAFF_ANIM_PARTICLE 66         /* + 0-2 at random */
typedef struct StaffParticle {
    unsigned char active;          /* +0x00 */
    unsigned char pad1[3];
    int frames;                    /* +0x04 */
    int x;                         /* +0x08 20.12 */
    int y;
    int dx;                        /* +0x10 20.12 a frame */
    int dy;
} StaffParticle;
STAFF_CHECK(sizeof(StaffParticle) == 0x18);

/* An explosion (StaffRoll.explosions): a freed BIG or GUARDED creature
 * makes sparks around its place every 8 frames for 64 frames. */
#define STAFF_EXPLOSIONS 6
#define STAFF_EXPLOSION_FRAMES 64
#define STAFF_EXPLOSION_PERIOD 8
typedef struct StaffExplosion {
    unsigned char active;          /* +0x00 */
    unsigned char pad1[3];
    int x;                         /* +0x04 */
    int y;
    int frames;                    /* +0x0C */
} StaffExplosion;
STAFF_CHECK(sizeof(StaffExplosion) == 0x10);

/* A falling sprite (StaffRoll.fallers): falls through both screens,
 * y 0-512 with the sub screen above 256 (the main screen below), at
 * StaffRoll.speed times its own speed. */
#define STAFF_FALLERS 24
#define STAFF_FALL_HEIGHT 512
#define STAFF_FALL_SCREEN 256
#define STAFF_ANIM_FALLER 69           /* 69-71 or 72-74, by speed */
typedef struct StaffFaller {
    int x;                         /* +0x00 20.12 */
    int y;
    int dx;
    int dy;
} StaffFaller;
STAFF_CHECK(sizeof(StaffFaller) == 0x10);

#define STAFF_SPARKS 48                /* StaffRoll.sparks, used in turn */
#define STAFF_ANIM_SPARK 37
#define STAFF_TRAILS 48                /* StaffRoll.trailSprites, used in turn */
#define STAFF_ANIM_TRAIL 38

/* The speed (StaffRoll.speed, 20.12) of the falling sprites and the
 * board's scroll: it rises while every name of the section is freed,
 * and eases back otherwise. */
#define STAFF_SPEED_NORMAL STAFF_FX_ONE
#define STAFF_SPEED_MAX STAFF_FX(6)
#define STAFF_SPEED_RISE 0x100
#define STAFF_SPEED_EASE 0x200
#define STAFF_SPEED_EASE_ENDING 0x40
#define STAFF_SPEED_ENDING 0x100

/* ---- The board -------------------------------------------------------------
 * A 512-pixel-high board scrolls behind on BG2 (or BG0) of both screens in
 * one of three colours (boardOff tilemaps; a crossfade of the two layers
 * changes colour every 10 points). The reveal script gStaffReveals
 * (data_ov011_021e36f8, STAFF_REVEALS steps, one more allowed every 10
 * points) either copies an area (gStaffRevealAreas, data_ov011_021e38c8,
 * in tiles) of each boardOn tilemap into the boardOff one, or shows
 * boardObjects[arg] and [arg + 4] while both are off screen. */
enum StaffColor {
    STAFF_COLOR_BLACK = 0,
    STAFF_COLOR_BLUE = 1,
    STAFF_COLOR_RED = 2
};
#define STAFF_COLORS 3
#define STAFF_BOARD_HEIGHT 512
#define STAFF_REVEALS 13
#define STAFF_REVEAL_AREA 0            /* StaffReveal.kind */
#define STAFF_POINTS_PER_COLOR 10
#define STAFF_SCORE_MAX 999
typedef struct StaffReveal {
    unsigned char kind;            /* +0x00 STAFF_REVEAL_AREA, else objects */
    unsigned char pad1[3];
    int arg;                       /* +0x04 area index, or boardObjects index 0-3 */
} StaffReveal;
STAFF_CHECK(sizeof(StaffReveal) == 0x8);
typedef struct StaffArea {
    int x;
    int y;
    int width;
    int height;
} StaffArea;
#define gStaffReveals target_021e36f8
#define gStaffRevealAreas target_021e38c8

/* ---- Sprite layouts (MenuLayout records; unknown0 is the VRAM target,
 * GRAPHICS_MAIN_ENGINE or GRAPHICS_SUB_ENGINE) ----------------------------- */
#define gStaffPauseButtonLayout target_021e5c84 /* 1: at (227, 14) */
#define gStaffTargetLayout target_021e4320      /* 18 */
#define gStaffDigitLayout target_021e3b38       /* 3 */
#define gStaffStageLayout target_021e6084       /* 11 */
#define gStaffBoardObjectLayout target_021e4120 /* 8: y is on the board */
#define gStaffPauseLayout target_021e5dcc       /* 3 */

/* StaffRoll.targetSprites: per target i, the creature, its name plate
 * and its name (text drawn into the sprite's VRAM). */
#define STAFF_CREATURE(i) (i)
#define STAFF_PLATE(i) ((i) + STAFF_TARGETS)
#define STAFF_NAME(i) ((i) + 2 * STAFF_TARGETS)
#define STAFF_TARGET_SPRITES (3 * STAFF_TARGETS)

/* StaffRoll.stageSprites. */
enum StaffStageSprite {
    STAFF_STAGE_BOARD = 0,             /* sub (128, 93): the role board */
    STAFF_STAGE_BOARD_LEFT = 1,        /* shown while the board opens */
    STAFF_STAGE_BOARD_RIGHT = 2,
    STAFF_STAGE_LEFT_SUB = 3,          /* sub (25, 144) */
    STAFF_STAGE_RIGHT_SUB = 4,         /* sub (225, 144) */
    STAFF_STAGE_LEFT_MAIN = 5,         /* main (25, -48) */
    STAFF_STAGE_HANGER_SUB = 6,        /* the hanging figure, its part on the sub screen */
    STAFF_STAGE_HANGER_MAIN = 7,       /* its part on the main screen; touching it pokes */
    STAFF_STAGE_HANGER_HIT_SUB = 8,    /* the same after a poke */
    STAFF_STAGE_HANGER_HIT_MAIN = 9,
    STAFF_STAGE_ENDING = 10            /* sub (128, -32); moves down in STAFF_ROLL_KEEP_PLAYING */
};
#define STAFF_STAGE_SPRITES 11
#define STAFF_ANIM_BOARD_OPEN 0x12
#define STAFF_ANIM_BOARD 0x13
#define STAFF_ANIM_BOARD_SIDE 0x14
#define STAFF_ANIM_STAGE_LEFT 0x15     /* LEFT_SUB and LEFT_MAIN while no figure hangs */
#define STAFF_ANIM_STAGE_RIGHT 0x16
#define STAFF_ANIM_HANGER 0x17
#define STAFF_ANIM_HANGER_HIT 0x18     /* also HANGER_HIT_MAIN while it falls */
#define STAFF_ANIM_STAGE_RIGHT_HANGING 0x19
#define STAFF_ANIM_STAGE_LEFT_HANGING 0x1A
/* The hanging figure: it hangs at x STAFF_HANGER_X; the sub part's y is
 * hangDrop + 144, the main part's hangDrop - 48. Knocked down, it falls 3
 * pixels a frame until the main part reaches STAFF_HANGER_GONE_Y, then
 * comes back from STAFF_HANGER_START_X, one pixel a frame. */
#define STAFF_HANGER_X 25
#define STAFF_HANGER_START_X (-39)
#define STAFF_HANGER_SUB_Y 144
#define STAFF_HANGER_MAIN_Y (-48)
#define STAFF_HANGER_GONE_Y 208
#define STAFF_HANGER_FALL 3
#define STAFF_HANGER_POKES 3

/* StaffRoll.pauseSprites (pause menu, main screen). */
enum StaffPauseSprite {
    STAFF_PAUSE_PANEL = 0,             /* (128, 96) */
    STAFF_PAUSE_CONTINUE = 1,          /* (167, 140): STAFF_STEP_PRESS_CONTINUE */
    STAFF_PAUSE_QUIT = 2               /* (93, 140): STAFF_STEP_PRESS_QUIT */
};
#define STAFF_PAUSE_SPRITES 3

/* The score digits (StaffRoll.digits: hundreds, tens, ones) show
 * animation STAFF_ANIM_DIGIT + digit. */
#define STAFF_DIGITS 3
#define STAFF_ANIM_DIGIT 8

/* ---- Sounds and display -------------------------------------------------- */
#define STAFF_SOUND_PEN 0x13D          /* sounds[STAFF_SOUND_PEN_HANDLE]: touch held; pan and pitch follow it */
#define STAFF_SOUND_STOP 0x10          /* PlaySoundEffectAlt: stops it */
#define STAFF_SOUND_SPARK 318
#define STAFF_SOUND_EXPLOSION_SPARK 320
#define STAFF_SOUND_GUARDED_SPARK 323  /* every spark once a GUARDED creature came */
#define STAFF_SOUND_BIG_HIT 0x13F
#define STAFF_SOUND_GUARDED_HIT 0x141
#define STAFF_SOUND_GUARDED_MISS 0x142
#define STAFF_SOUND_POKE 0x13C
#define STAFF_SOUND_PAUSE 0x20
#define STAFF_SOUND_RESUME 0x1F
#define STAFF_SOUND_EFFECTS 0          /* StaffRoll.sounds */
#define STAFF_SOUND_PEN_HANDLE 1
#define STAFF_SOUND_FULL_TRACKS 0xFFFF /* track mask of SndPlayerSetTrackPan/Pitch */
#define STAFF_PAN_CENTER 128           /* pan = x - 128, clamped to -128..127 */
#define STAFF_PITCH_CENTER_Y 96        /* pitch = (96 - y) * 8 */

/* The fade (ShowControlWithParams on StaffRoll.fade). */
#define STAFF_FADE_COLOR 16

/* Save data: gSaveRecord2000 = gSaveManager + 0x2000 (wwdiy/save.h).
 * A perfect run sets SaveRecord.unlockStage[119]
 * (offset 0x2CA8) from 0 to 1 and marks the save dirty (SaveManager.dirty,
 * gSaveManagerHigh + 0xB08); leaving saves when it is set. */
#define STAFF_SAVE_RECORD_2000 0x2000
#define STAFF_SAVE_PERFECT_UNLOCK (0x2CA8 - STAFF_SAVE_RECORD_2000) /* unlockStage[119] */
#define STAFF_SAVE_HIGH_DIRTY 0xB08    /* SaveManagerHigh.dirty in wwdiy/save.h */

/* gScreens fields this screen sets that ScreenSettings (wwdiy/scene.h)
 * does not name yet, as byte offsets in a ScreenSettings: probably the
 * colour blending registers (BLDCNT targets and BLDALPHA weights). */
#define STAFF_SCREEN_BLEND_ON 0x118    /* 1 */
#define STAFF_SCREEN_BLEND_FIRST 0x11C /* first target layers */
#define STAFF_SCREEN_BLEND_SECOND 0x120 /* second target layers */
#define STAFF_SCREEN_BLEND_FIRST_WEIGHT 0x124 /* 0-16 */
#define STAFF_SCREEN_BLEND_SECOND_WEIGHT 0x128 /* 16 - the first */
#define STAFF_SCREEN_BG2_PRIORITY 0x64 /* probably: 2 or 3 as the front layer swaps */
#define STAFF_SCREEN_BG0_PRIORITY 0x6C /* probably */

/* A caption (0xDC bytes; ConstructSceneBase_021de4e0: ConstructMenuControlBase,
 * vtable data_020c07b4, +0xD8 = 0; DestructControlWithVirtualCleanup):
 * a control holding text glyphs (BuildTextGlyphs). The layout of
 * TitleCaption in wwdiy/title_screen.h and ComicText in comic_player.h. */
typedef struct StaffCaption {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0xD8 - 0x18];
    int unknownD8;                 /* 0xD8 0 at construction */
} StaffCaption;
STAFF_FIELD(StaffCaption, x, 0x14);
STAFF_CHECK(sizeof(StaffCaption) == 0xDC);
/* Caption positions: one line at (128, 93), two at (128, 80) and
 * (128, 106); the text is centred on the board. */
#define STAFF_CAPTION_X 128
#define STAFF_CAPTION_Y 93
#define STAFF_CAPTION_FIRST_Y 80
#define STAFF_CAPTION_SECOND_Y 106

typedef struct StaffRoll {
    SceneBase base;                          /* 0x00000 */
    /* 0x024C8 Staffroll.NCER and Staffroll.NANR. */
    SceneSpriteSet sprites;
    void *fontFile;                          /* 0x024D8 OrderFont16.NFTR */
    unsigned char font[8];                   /* 0x024DC the font made from it (BuildTextGlyphs) */
    /* 0x024E4 Staff{Black,Blue,Red}Off.NSCR and 0x02520 ...On.NSCR
     * (data_ov011_021e5b7c, 5b88), by enum StaffColor. */
    unsigned char boardOff[STAFF_COLORS][0x14];
    unsigned char boardOn[STAFF_COLORS][0x14];
    MenuList pauseButtonList;                /* 0x0255C */
    MenuSprite pauseButton;                  /* 0x02634 STAFF_STEP_PAUSE */
    MenuList targetList;                     /* 0x027A4 */
    /* 0x0287C STAFF_CREATURE/PLATE/NAME(i). */
    MenuSprite targetSprites[STAFF_TARGET_SPRITES];
    MenuList effectList;                     /* 0x0425C */
    MenuSprite sparks[STAFF_SPARKS];         /* 0x04334 */
    MenuSprite burstSprites[STAFF_PARTICLES]; /* 0x08834 particles[i] */
    MenuList fallerList;                     /* 0x0B634 */
    MenuSprite fallerSprites[STAFF_FALLERS]; /* 0x0B70C */
    MenuList trailList;                      /* 0x0D98C */
    MenuSprite trailSprites[STAFF_TRAILS];   /* 0x0DA64 where the pen touched */
    MenuList digitList;                      /* 0x11F64 */
    MenuSprite digits[STAFF_DIGITS];         /* 0x1203C the score */
    MenuList stageList;                      /* 0x1248C */
    MenuSprite stageSprites[STAFF_STAGE_SPRITES]; /* 0x12564 enum StaffStageSprite */
    MenuList boardObjectList;                /* 0x13534 */
    MenuSprite boardObjects[8];              /* 0x1360C [0-3] sub, [4-7] main */
    MenuList pauseList;                      /* 0x1418C */
    MenuSprite pauseSprites[STAFF_PAUSE_SPRITES]; /* 0x14264 enum StaffPauseSprite */
    SceneFade fade;                          /* 0x146B4 */
    StaffCaption captions[2];                /* 0x14790 the board's text, two lines */
    unsigned char paused;                    /* 0x14948 */
    unsigned char captionShown[2];           /* 0x14949 */
    unsigned char pad1494B;
    StaffSequence sequence;                  /* 0x1494C */
    int endingStep;                          /* 0x14960 enum StaffEndingStep */
    int section;                             /* 0x14964 0 to STAFF_SECTIONS */
    int unknown14968;                        /* 0x14968 cleared at construction and every frame */
    StaffTarget targets[STAFF_TARGETS];      /* 0x1496C */
    int targetCount;                         /* 0x14B64 names in the section */
    StaffLone lone;                          /* 0x14B68 */
    int score;                               /* 0x14B84 names freed, at most 999 */
    int streak;                              /* 0x14B88 names freed; 0 when one escapes */
    unsigned char perfect;                   /* 0x14B8C 1 until a name escapes */
    unsigned char pad14B8D[3];
    int nextSpark;                           /* 0x14B90 */
    StaffExplosion explosions[STAFF_EXPLOSIONS]; /* 0x14B94 */
    int nextTrail;                           /* 0x14BF4 */
    int touchX;                              /* 0x14BF8 last frame's touch; -1 none */
    int touchY;                              /* 0x14BFC */
    StaffParticle particles[STAFF_PARTICLES]; /* 0x14C00 */
    int scroll;                              /* 0x14F00 the board's, 20.12, 0 to 512 */
    StaffFaller fallers[STAFF_FALLERS];      /* 0x14F04 */
    int earthScroll;                         /* 0x15084 sub BG3 y, 20.12: 48 at set-up */
    int frontLayer;                          /* 0x15088 0: BG0 shows `color` (BG2 the next), 1: BG2 */
    unsigned char pad1508C[4];
    int color;                               /* 0x15090 enum StaffColor shown */
    int nextColor;                           /* 0x15094 */
    int colorFade;                           /* 0x15098 frames of the crossfade (16 steps of 4) */
    int revealLimit;                         /* 0x1509C reveal steps allowed (score / 10, at most 13) */
    int revealIndex;                         /* 0x150A0 next step of gStaffReveals */
    int unknown150A4;                        /* 0x150A4 0 at construction */
    int speed;                               /* 0x150A8 20.12 */
    unsigned char hangActive;                /* 0x150AC the figure hangs or falls */
    unsigned char hangReturning;             /* 0x150AD it comes back from the left */
    unsigned char pad150AE[2];
    int hangFrames;                          /* 0x150B0 since it was lowered or knocked down */
    int hangDrop;                            /* 0x150B4 pixels it hangs down */
    int hangPokesLeft;                       /* 0x150B8 */
    unsigned char inputLocked;               /* 0x150BC set when a pause menu item is pressed */
    unsigned char guardedSection;            /* 0x150BD set once a GUARDED creature came */
    unsigned char pad150BE[2];
    unsigned char sounds[2][8];              /* 0x150C0 STAFF_SOUND_EFFECTS, STAFF_SOUND_PEN_HANDLE */
    /* 0x150D0 the scene's virtual base (ConstructResourceHandle builds it
     * first); +0x1C the frame time (STAFF_FRAME_TIME). */
    void *virtualBaseVtable;
    unsigned char virtualBase[0x150F4 - 0x150D4];
} StaffRoll;
STAFF_FIELD(StaffRoll, sprites, 0x24C8);
STAFF_FIELD(StaffRoll, fontFile, 0x24D8);
STAFF_FIELD(StaffRoll, font, 0x24DC);
STAFF_FIELD(StaffRoll, boardOff, 0x24E4);
STAFF_FIELD(StaffRoll, boardOn, 0x2520);
STAFF_FIELD(StaffRoll, pauseButtonList, 0x255C);
STAFF_FIELD(StaffRoll, pauseButton, 0x2634);
STAFF_FIELD(StaffRoll, targetList, 0x27A4);
STAFF_FIELD(StaffRoll, targetSprites, 0x287C);
STAFF_FIELD(StaffRoll, effectList, 0x425C);
STAFF_FIELD(StaffRoll, sparks, 0x4334);
STAFF_FIELD(StaffRoll, burstSprites, 0x8834);
STAFF_FIELD(StaffRoll, fallerList, 0xB634);
STAFF_FIELD(StaffRoll, fallerSprites, 0xB70C);
STAFF_FIELD(StaffRoll, trailList, 0xD98C);
STAFF_FIELD(StaffRoll, trailSprites, 0xDA64);
STAFF_FIELD(StaffRoll, digitList, 0x11F64);
STAFF_FIELD(StaffRoll, digits, 0x1203C);
STAFF_FIELD(StaffRoll, stageList, 0x1248C);
STAFF_FIELD(StaffRoll, stageSprites, 0x12564);
STAFF_FIELD(StaffRoll, boardObjectList, 0x13534);
STAFF_FIELD(StaffRoll, boardObjects, 0x1360C);
STAFF_FIELD(StaffRoll, pauseList, 0x1418C);
STAFF_FIELD(StaffRoll, pauseSprites, 0x14264);
STAFF_FIELD(StaffRoll, fade, 0x146B4);
STAFF_FIELD(StaffRoll, captions, 0x14790);
STAFF_FIELD(StaffRoll, paused, 0x14948);
STAFF_FIELD(StaffRoll, captionShown, 0x14949);
STAFF_FIELD(StaffRoll, sequence, 0x1494C);
STAFF_FIELD(StaffRoll, sequence.time, 0x14958);
STAFF_FIELD(StaffRoll, endingStep, 0x14960);
STAFF_FIELD(StaffRoll, section, 0x14964);
STAFF_FIELD(StaffRoll, unknown14968, 0x14968);
STAFF_FIELD(StaffRoll, targets, 0x1496C);
STAFF_FIELD(StaffRoll, targetCount, 0x14B64);
STAFF_FIELD(StaffRoll, lone, 0x14B68);
STAFF_FIELD(StaffRoll, score, 0x14B84);
STAFF_FIELD(StaffRoll, streak, 0x14B88);
STAFF_FIELD(StaffRoll, perfect, 0x14B8C);
STAFF_FIELD(StaffRoll, nextSpark, 0x14B90);
STAFF_FIELD(StaffRoll, explosions, 0x14B94);
STAFF_FIELD(StaffRoll, nextTrail, 0x14BF4);
STAFF_FIELD(StaffRoll, touchX, 0x14BF8);
STAFF_FIELD(StaffRoll, particles, 0x14C00);
STAFF_FIELD(StaffRoll, scroll, 0x14F00);
STAFF_FIELD(StaffRoll, fallers, 0x14F04);
STAFF_FIELD(StaffRoll, earthScroll, 0x15084);
STAFF_FIELD(StaffRoll, frontLayer, 0x15088);
STAFF_FIELD(StaffRoll, color, 0x15090);
STAFF_FIELD(StaffRoll, revealLimit, 0x1509C);
STAFF_FIELD(StaffRoll, revealIndex, 0x150A0);
STAFF_FIELD(StaffRoll, speed, 0x150A8);
STAFF_FIELD(StaffRoll, hangActive, 0x150AC);
STAFF_FIELD(StaffRoll, hangFrames, 0x150B0);
STAFF_FIELD(StaffRoll, hangPokesLeft, 0x150B8);
STAFF_FIELD(StaffRoll, inputLocked, 0x150BC);
STAFF_FIELD(StaffRoll, guardedSection, 0x150BD);
STAFF_FIELD(StaffRoll, sounds, 0x150C0);
STAFF_FIELD(StaffRoll, virtualBaseVtable, 0x150D0);
STAFF_CHECK(sizeof(StaffRoll) == 0x150F4);

/* Element i of one of the arrays above, addressed as the retail code
 * does: it adds i * sizeof(element) to the scene first and then the
 * member's offset, so STAFF_ELEMENT(scene, targets, i)->targets[0].x
 * stands for scene->targets[i].x. Indexing the array directly compiles
 * to a different address calculation. */
#define STAFF_ELEMENT(scene, array, i)     ((StaffRoll *)((unsigned char *)(scene) + (i) * sizeof((scene)->array[0])))

/* A sprite array as a plain pointer: STAFF_SPRITES(scene->sparks)[i].image
 * adds the image offset after the index, as the retail code does; with
 * scene->sparks[i].image the compiler folds the offset into the base. */
#define STAFF_SPRITES(array) ((MenuSprite *)(array))

#ifdef __cplusplus
extern "C" {
#endif
extern StaffSection gStaffSections[STAFF_SECTIONS];
extern const int gStaffBurstCounts[STAFF_KINDS];
extern const int gStaffCreatureOffsets[STAFF_KINDS];
extern StaffReveal gStaffReveals[STAFF_REVEALS];
extern StaffArea gStaffRevealAreas[];
#ifdef __cplusplus
}
#endif

#endif
