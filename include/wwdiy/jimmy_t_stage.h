/* Jimmy T.'s stage, "Jimmy's Aerobics" (ov022, class CGPJm): Jimmy seen
 * from behind, his legs on the bottom screen and his afro and back on the
 * top screen. The game runs between his legs; the lives are music notes on
 * his back. The hooks it fills: MicrogamePlayScene (wwdiy/microgame_play.h).
 *
 * Every picture of the stage is one of 95 full-screen frames, and each
 * phase of a round plays a table of (end time, bottom frame, top frame).
 *
 * The member names come from what the code does with them and from the
 * picture files (E/Menu/GPJm); the data names are proposals.
 * C and C++ compatible. */
#ifndef WWDIY_JIMMY_T_STAGE_H
#define WWDIY_JIMMY_T_STAGE_H
#include "wwdiy/play_stage.h"

/* The pictures of the intro: JimmyTStage.introImages and introTilemaps
 * (files GPJmBDemo<name>.NCGR and GPJmDemo<name>.NSCR). */
enum JimmyTIntroPicture {
    JIMMY_INTRO_FIST = 0,          /* B0: a fist, grey (bottom) */
    JIMMY_INTRO_LEG = 1,           /* B6: a trouser leg, grey (bottom) */
    JIMMY_INTRO_LEGS_A = 2,        /* B9: silhouette of the legs (bottom) */
    JIMMY_INTRO_LEGS_B = 3,        /* B10: the same, other lights */
    JIMMY_INTRO_FACE = 4,          /* T0: the face, grey (top) */
    JIMMY_INTRO_AFRO = 5,          /* T9: silhouette of the head (top) */
    JIMMY_INTRO_SILHOUETTE = 6,    /* Sc0: the whole silhouette, both screens */
    JIMMY_INTRO_LIGHTS = 7,        /* Sc1: spotlights, both screens */
    JIMMY_INTRO_COAT = 8,          /* Sc2: Jimmy in a coat, both screens */
    JIMMY_INTRO_COAT_TAIL = 9,     /* Sc3: the coat's hem (top) */
    JIMMY_INTRO_LOGO = 10,         /* Logo: "Jimmy's Aerobics" */
    JIMMY_INTRO_PICTURES = 11
};

/* The stage frames: index into gJimmyTFrameChars, gJimmyTFrameTilemapFiles
 * and JimmyTStage.frameTilemaps; a negative frame hides the layer. The
 * letters are those of the files (GPJm<letters><n>.NSCR), B bottom and T
 * top screen. */
enum JimmyTFrame {
    JIMMY_FRAME_NONE = -1,
    JIMMY_IDLE_BOTTOM = 0,         /* IB0-4: 1, 2 lean to the left, 3, 4 to the right */
    JIMMY_IDLE_TOP = 5,            /* IT0-4 */
    /* OB0-9: zoom in between the legs; the gap is colour-keyed, so the
     * microgame shows through it. */
    JIMMY_ZOOM_BOTTOM = 10,
    JIMMY_ZOOM_TOP = 20,           /* OT0, not used */
    JIMMY_WON_BOTTOM = 21,         /* SB0-9: he swings a leg */
    JIMMY_WON_TOP = 31,            /* ST0-9 */
    JIMMY_LOST_BOTTOM = 41,        /* FB0-10: dark; he bends down until his face hangs
                                    * between his legs */
    JIMMY_LOST_TOP = 52,           /* FT0-4 */
    JIMMY_LOST_TOP_BENT = 53,      /* FT1: the notes are squashed here */
    JIMMY_STEP_BOTTOM = 57,        /* PB0-2: the step between rounds */
    JIMMY_STEP_TOP = 60,           /* PT0-2 */
    JIMMY_STEP_TOP_3 = 63,         /* PT3, not used */
    JIMMY_GAME_TOP = 64,           /* GameT0-2: while the microgame runs */
    JIMMY_BOSS_BOTTOM = 67,        /* BossB0-1 */
    JIMMY_BOSS_TOP = 69,           /* BossT0-1 */
    JIMMY_GAME_OVER_BOTTOM = 71,   /* GOverB0-2 */
    JIMMY_GAME_OVER_TOP = 74,      /* GOverT0-2 */
    JIMMY_SPEED_UP_BOTTOM = 77,    /* SpeedB0-2: running on the spot */
    JIMMY_SPEED_UP_TOP = 80,       /* SpeedT0-1 */
    JIMMY_RESULT_BOTTOM = 82,      /* ResultB0-1: the score screen */
    JIMMY_RESULT_TOP = 84,         /* ResultT0-1 */
    JIMMY_1UP_BOTTOM = 86,         /* 1UpB0-1 */
    JIMMY_1UP_TOP = 88,            /* 1UpT0-2: bald in 1 and 2, the hair sprite comes down */
    /* The phone advertisement of the level-up screen: "Got Digits!" on
     * top; no phone, the red "Funky!" phone or the white "Fit!" one. */
    JIMMY_AD_BOTTOM = 91,          /* CmB0-2 */
    JIMMY_AD_TOP = 94,             /* CmT */
    JIMMY_FRAMES = 95
};

/* Sprite animations of the bottom screen (bottomSprites). */
enum JimmyTBottomSequence {
    JIMMY_SEQUENCE_SPARKLE = 1,    /* the same number in both banks */
    JIMMY_SEQUENCE_1UP = 2,        /* the banners, and the text they show */
    JIMMY_SEQUENCE_BOSS = 3,       /* "Boss Stage" */
    JIMMY_SEQUENCE_SPEED_UP = 4,
    JIMMY_SEQUENCE_GAME_OVER = 5,
    JIMMY_SEQUENCE_ARE = 6,        /* the intro's "Are"; + 1: it turns white with a shadow */
    JIMMY_SEQUENCE_YOU = 8,
    JIMMY_SEQUENCE_READY = 10,     /* "Ready?" */
    JIMMY_SEQUENCE_LOGO = 12       /* "Jimmy's Aerobics" */
};
/* Sprite animations of the top screen (topSprites). */
enum JimmyTTopSequence {
    JIMMY_SEQUENCE_NONE = 0,
    JIMMY_SEQUENCE_DIGIT_0 = 2,    /* 2-11: the score digits */
    JIMMY_SEQUENCE_NOTE = 12,
    JIMMY_SEQUENCE_NOTE_LOST = 13, /* the note flips over and vanishes */
    JIMMY_SEQUENCE_NOTE_APPEARS = 14,
    JIMMY_SEQUENCE_NOTE_FLAT = 15,
    JIMMY_SEQUENCE_HAND = 16,      /* a grey hand, in the intro */
    JIMMY_SEQUENCE_HAIR = 17       /* the afro of the 1-Up screen */
};

#define JIMMY_NOTES 4              /* lives shown at most */
#define JIMMY_SCORE_DIGITS 3
#define JIMMY_SPARKLES 4

/* JimmyTStage.introStep; the tick each step ends at. */
enum JimmyTIntroStep {
    JIMMY_INTRO_STEP_FACE = 0,     /* his face and fist, "Are" */
    JIMMY_INTRO_STEP_COAT = 1,     /* the whole man in a coat, "You" */
    JIMMY_INTRO_STEP_LEG = 2,      /* leg, hem and hand, "Ready?" */
    JIMMY_INTRO_STEP_SILHOUETTE = 3, /* silhouette and spotlights scroll in */
    JIMMY_INTRO_STEP_LOGO = 4,     /* the lights flash, the logo rises */
    JIMMY_INTRO_STEP_SESSION = 5   /* as the session intro: the notes appear */
};
#define JIMMY_INTRO_FACE_END 120
#define JIMMY_INTRO_COAT_END 240
#define JIMMY_INTRO_LEG_END 360
#define JIMMY_INTRO_SILHOUETTE_END 420
#define JIMMY_INTRO_LOGO_END 660
#define JIMMY_INTRO_END 900

/* JimmyTStage.levelUpStep. */
enum JimmyTLevelUpStep {
    JIMMY_LEVEL_UP_LOGO = 0,       /* he dances, the logo slides in */
    JIMMY_LEVEL_UP_AD = 1,         /* the phone advertisement */
    JIMMY_LEVEL_UP_RETURN = 2      /* he dances again, the logo leaves */
};
#define JIMMY_LEVEL_UP_AD_START 118
#define JIMMY_LEVEL_UP_AD_END 358

typedef struct JimmyTStage {
    MicrogamePlay play;
    StageSpriteBank bottomSprites;                 /* 0x422EC enum JimmyTBottomSequence */
    StageSpriteBank topSprites;                    /* 0x422FC enum JimmyTTopSequence */
    CanvasSurface introImages[JIMMY_INTRO_PICTURES]; /* 0x4230C */
    CanvasSurface blankImage;                      /* 0x424C4 one empty tile, for sub BG3 */
    Tilemap introTilemaps[JIMMY_INTRO_PICTURES];   /* 0x424EC */
    Tilemap frameTilemaps[JIMMY_FRAMES];           /* 0x425C8 enum JimmyTFrame */
    StageSprite scoreDigits[JIMMY_SCORE_DIGITS];   /* 0x42D34 hundreds, tens, ones */
    StageSprite lifeNotes[JIMMY_NOTES];            /* 0x43184 */
    StageSprite sparkles[JIMMY_SPARKLES];          /* 0x43744 after a won game; [0], [1] bottom, [2], [3] top */
    StageSprite hair;                              /* 0x43D04 the afro that lands on his head (1-Up) */
    StageSprite banner;                            /* 0x43E74 "1-Up", "Boss Stage", "Speed Up" ... */
    unsigned char leanLeft;                        /* 0x43FE4 flips every round: the side he leans to */
    unsigned char pad43FE5[3];
    unsigned char sound[PLAY_SOUND_SIZE];          /* 0x43FE8 the beeps of the advertisement */
    StageSprite introHand;                         /* 0x43FF0 */
    StageSprite introWords;                        /* 0x44160 "Are", "You", "Ready?" */
    int introStep;                                 /* 0x442D0 enum JimmyTIntroStep */
    int introLogoY;                                /* 0x442D4 20.12 pixels from its place, 192 to 0 */
    StageSprite logo;                              /* 0x442D8 on the level-up screen */
    int levelUpStep;                               /* 0x44448 enum JimmyTLevelUpStep */
    /* 0x4444C the advertisement's picture: 0 none yet, then every touch
     * changes between 1 and 2 (gJimmyTAdSteps). */
    int phone;
    /* 0x44450 the virtual base (ConstructTask) */
} JimmyTStage;
PLAY_STAGE_FIELD(JimmyTStage, bottomSprites, 0x422EC);
PLAY_STAGE_FIELD(JimmyTStage, topSprites, 0x422FC);
PLAY_STAGE_FIELD(JimmyTStage, introImages, 0x4230C);
PLAY_STAGE_FIELD(JimmyTStage, blankImage, 0x424C4);
PLAY_STAGE_FIELD(JimmyTStage, introTilemaps, 0x424EC);
PLAY_STAGE_FIELD(JimmyTStage, frameTilemaps, 0x425C8);
PLAY_STAGE_FIELD(JimmyTStage, scoreDigits, 0x42D34);
PLAY_STAGE_FIELD(JimmyTStage, lifeNotes, 0x43184);
PLAY_STAGE_FIELD(JimmyTStage, sparkles, 0x43744);
PLAY_STAGE_FIELD(JimmyTStage, hair, 0x43D04);
PLAY_STAGE_FIELD(JimmyTStage, banner, 0x43E74);
PLAY_STAGE_FIELD(JimmyTStage, leanLeft, 0x43FE4);
PLAY_STAGE_FIELD(JimmyTStage, sound, 0x43FE8);
PLAY_STAGE_FIELD(JimmyTStage, introHand, 0x43FF0);
PLAY_STAGE_FIELD(JimmyTStage, introWords, 0x44160);
PLAY_STAGE_FIELD(JimmyTStage, introStep, 0x442D0);
PLAY_STAGE_FIELD(JimmyTStage, introLogoY, 0x442D4);
PLAY_STAGE_FIELD(JimmyTStage, logo, 0x442D8);
PLAY_STAGE_FIELD(JimmyTStage, levelUpStep, 0x44448);
PLAY_STAGE_FIELD(JimmyTStage, phone, 0x4444C);
PLAY_STAGE_CHECK(sizeof(JimmyTStage) == 0x44450);

#define JIMMY_LIFE_NOTES(stage) STAGE_SPRITES(JimmyTStage, stage, lifeNotes)

/* One step of a phase: these frames are shown up to and including tick
 * `end` of the phase (or of its 30-tick cycle). */
typedef struct JimmyTStep {
    int end;
    int bottom;                    /* enum JimmyTFrame */
    int top;
} JimmyTStep;
#define JIMMY_STEP_LAST 999        /* `end` of a table's last step */
#define JIMMY_CYCLE_TICKS 30

typedef struct JimmyTNotePosition {
    int x, y;                      /* -64 hides the note */
} JimmyTNotePosition;

/* ---- Sounds (PlaySoundIfEnabled ids) ---- */
#define JIMMY_MUSIC_INTRO 0x17E
#define JIMMY_MUSIC_SESSION_INTRO 0x180
#define JIMMY_MUSIC_LEVEL_UP 0x1B6
#define JIMMY_MUSIC_AD 0x1B7
#define JIMMY_MUSIC_AD_END 0x1B8
#define JIMMY_MUSIC_SPEED_UP 0x1B9
#define JIMMY_MUSIC_SCORE_SCREEN 0x1BB
#define JIMMY_SOUND_PHONE 0x130

/* ---- Data of ov022 ---- */
#define gJimmyTStageVtable target_021ed4c8
#define gJimmyTStageVirtualBaseVtable target_021ed628
#define gJimmyTStageControlVtable target_021ed528
#define gJimmyTStageBaseVtables target_021ecf44    /* the table of vtables for the base class */
#define gJimmyTDirectory target_021ed7d4           /* "Menu/GPJm" */
#define gJimmyTIntroPaletteFile target_021ed7e0    /* "GPJmDemo.NCLR" */
#define gJimmyTIntroTilemapFiles target_021ecf68   /* 11 names */
#define gJimmyTIntroImageFiles target_021ecf94     /* 11 names */
#define gJimmyTFrameTilemapFiles target_021ed340   /* 95 names, enum JimmyTFrame */
#define gJimmyTFrameChars target_021ed1c4          /* 95 NCGR files in the overlay */
#define gJimmyTNotePositions target_021ebb44       /* per frame */
#define gJimmyTPalette target_021ed7f0             /* NCLR files */
#define gJimmyTSpritePalette target_021ed8d4
#define gJimmyTAdPalette target_02227ed8
#define gJimmyTBottomSpriteChars target_022180ac   /* NCGR */
#define gJimmyTTopSpriteChars target_0221a974
#define gJimmyTBottomSpriteCells target_0221bf24   /* NCER, NANR */
#define gJimmyTBottomSpriteAnimations target_0221c3a0
#define gJimmyTTopSpriteCells target_0221c63c
#define gJimmyTTopSpriteAnimations target_0221c8e0
/* The step tables. */
#define gJimmyTScoreScreenSteps target_021eb58c    /* 2, cycle */
#define gJimmyTPlaySteps target_021eb5a4           /* 3, cycle */
#define gJimmyTBossSteps target_021eb5c8           /* 3, cycle */
#define gJimmyTAdSteps target_021eb5f0             /* 3 frame pairs, by JimmyTStage.phone */
#define gJimmyTSpeedUpSteps target_021eb610        /* 4, cycle */
#define gJimmyTLevelUpSteps target_021eb640        /* 4, cycle */
#define gJimmyTWonLifeSteps target_021eb670        /* 6 */
#define gJimmyTSessionIntroSteps target_021eb6b8   /* 9 */
#define gJimmyTCommandSteps target_021eb724        /* 10: the zoom in */
#define gJimmyTResultSteps target_021eb79c         /* 10: the zoom out */
#define gJimmyTWonSteps target_021eb814            /* 10 */
#define gJimmyTRoundStartLeftSteps target_021eb88c  /* 12 */
#define gJimmyTRoundStartRightSteps target_021eb91c /* 12 */
#define gJimmyTLostSteps target_021eb9ac           /* 13 */
#define gJimmyTGameOverSteps target_021eba48       /* 21 */

#ifdef __cplusplus
extern "C" {
/* ShowBottomFrame and ShowTopFrame (proposed names; see the sources). */
void target_021eb180(JimmyTStage *stage, int frame);
void target_021eb1f8(JimmyTStage *stage, int frame, int resetNotes, int allNotes);
}
#endif

#endif
