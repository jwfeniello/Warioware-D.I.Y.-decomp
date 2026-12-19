/* The TV stage (ov026, class CGPTv): what both screens show around the
 * microgames when they are not played on a character's stage: the shuffle,
 * ultra hard and mirror stages, test play, single games.
 *
 * The bottom screen is a television with two speakers and Wario's zigzag
 * moustache, whose picture is Wario's face drawn with white lines. On the top
 * screen, which is the top of the set, stands a box with the score, behind
 * Wario's W; the strip below has a dial for every life. To start a microgame
 * the view moves into the television's picture.
 *
 * TvStage is the scene object: MicrogamePlay and the members ov026 adds.
 * The graphics files are in E/Menu/GPTv; the backgrounds' characters are in
 * the overlay itself. C and C++ compatible. */
#ifndef WWDIY_TV_STAGE_H
#define WWDIY_TV_STAGE_H
#include "wwdiy/stage_sprite.h"

/* TvStage.style: how the set looks. The two letters are those of the file
 * names (gTvStyleCodes: GPShB.NSCR, ...). TvStage_SetUp picks it from
 * gPlayMode and, for the stages of the shop (PLAY_MODE_SETS), from gPlaySet. */
enum TvStyle {
    TV_STYLE_SINGLE = 0,           /* "Sh" dark red set: every other mode (one game) */
    TV_STYLE_TEST = 1,             /* "Gt" blue set with a "2!" badge: PLAY_MODE_THREE, the
                                    *      test play of the game maker and the job editor */
    TV_STYLE_SHUFFLE = 2,          /* "Mx" light blue set with a glass bowl: the shuffle stages */
    TV_STYLE_HARD = 3,             /* "Hd" orange set with a glass bowl: the ultra hard stages */
    TV_STYLE_MIRROR = 4,           /* "Mr" green set with a slot machine: the mirror stage */
    /* "Sg" yellow set: gPlaySet 8, 17 and 21, stages without a name in the
     * shop. It has no sprites (null file names, animations -1) and
     * borrows the rest from TV_STYLE_SINGLE, so it is probably left over. */
    TV_STYLE_UNUSED = 5
};
#define TV_STYLES 6

/* TvStage.series: the shop's row of stages, shown on the plate above the
 * picture; it also picks the music (gPlaySet 0-8, 18-21, 9-17). */
enum TvSeries {
    TV_SERIES_NONE = -1,           /* not a stage of the shop; music as TV_SERIES_DIY */
    TV_SERIES_DIAMOND = 0,         /* "Diamond Software", music TV2 */
    TV_SERIES_MIX = 1,             /* "Mix All", music TV3 */
    TV_SERIES_DIY = 2              /* "D.I.Y. 1" to "D.I.Y. 5" or "D.I.Y. All", music TV1 */
};
/* Animation numbers of the plate (GPTvOB2, 3 and 5). */
#define TV_PLATE_DIY_FIRST 2       /* "D.I.Y. 1", gPlaySet 9 */
#define TV_PLATE_DIY_ALL 7
#define TV_SET_DIY_FIRST 9         /* gPlaySet of "D.I.Y. 1: Shuffle" */

/* Sound ids, by the names in the game's sound archive. The music of a
 * series is the TV1 id + 0, 8 or 16. */
enum TvSound {
    TV_SOUND_POWER_ON = 0x115,     /* SEQ_S_STAGE_TV_ON1 */
    TV_MUSIC1_BRIDGE = 0x1C8,      /* SEQ_M_TV1_BRIDGE1: the intros */
    TV_MUSIC1_NEXT = 0x1C9,
    TV_MUSIC1_OK = 0x1CA,
    TV_MUSIC1_NG = 0x1CB,
    TV_MUSIC1_GAME_OVER = 0x1CC,
    TV_MUSIC1_RESULT = 0x1CD,
    TV_MUSIC1_SPEED_UP = 0x1CE,
    TV_MUSIC1_BOSS = 0x1CF,
    TV_MUSIC2_BRIDGE = 0x1D0,
    TV_MUSIC2_NEXT = 0x1D1,
    TV_MUSIC2_OK = 0x1D2,
    TV_MUSIC2_NG = 0x1D3,
    TV_MUSIC2_GAME_OVER = 0x1D4,
    TV_MUSIC2_RESULT = 0x1D5,
    TV_MUSIC2_SPEED_UP = 0x1D6,
    TV_MUSIC2_BOSS = 0x1D7,
    TV_MUSIC3_BRIDGE = 0x1D8,
    TV_MUSIC3_NEXT = 0x1D9,
    TV_MUSIC3_OK = 0x1DA,
    TV_MUSIC3_NG = 0x1DB,
    TV_MUSIC3_GAME_OVER = 0x1DC,
    TV_MUSIC3_RESULT = 0x1DD,
    TV_MUSIC3_SPEED_UP = 0x1DE,
    TV_MUSIC3_BOSS = 0x1DF
};

/* The pictures on the television (TvStage.pictures, gTvPictureFiles). */
enum TvPicture {
    TV_PICTURE_OFF = 0,
    TV_PICTURE_FLASH = 1,          /* 1-3: switching on: a white burst, a line, its ends */
    TV_PICTURE_LINE = 2,
    TV_PICTURE_LINE_ENDS = 3,
    TV_PICTURE_STATIC_1 = 4,       /* white lines, a disturbed signal */
    TV_PICTURE_STATIC_2 = 5,
    TV_PICTURE_FACE_DIM = 6,       /* Wario's face fading in */
    TV_PICTURE_FACE = 7,           /* 7-9: Wario's face, idle (GPTvIB) */
    TV_PICTURE_FACE_2 = 8,
    TV_PICTURE_FACE_3 = 9,
    TV_PICTURE_FACE_WON = 10,      /* 10, 11: grinning (GPTvSB, S probably for success) */
    TV_PICTURE_FACE_WON_2 = 11,
    TV_PICTURE_FACE_LOST = 12,     /* 12, 13: beaten, crosses for eyes (GPTvFB, F for failure) */
    TV_PICTURE_FACE_LOST_2 = 13
};
#define TV_PICTURES 14

/* A step of a picture timeline (read by 021ebc74). */
typedef struct TvTimelineStep {
    int picture;                   /* 0x0 enum TvPicture */
    int duration;                  /* 0x4 ticks */
} TvTimelineStep;

/* Animation numbers relative to the first one of a style
 * (gTvDialFirst[style], gTvSpeakerFirst[style]). */
enum TvDialAnimation {
    TV_DIAL_STILL = 0,
    TV_DIAL_IDLE = 1,
    TV_DIAL_TURN = 2,              /* while a round starts */
    TV_DIAL_APPEAR = 3,            /* the intro, and a life won */
    TV_DIAL_VANISH = 4             /* a life lost */
};
enum TvSpeakerAnimation {
    TV_SPEAKER_STILL = 0,
    TV_SPEAKER_IDLE = 1,
    TV_SPEAKER_RISE = 2,           /* the intro */
    TV_SPEAKER_BOUNCE = 3,         /* a round starts, speed up, boss */
    TV_SPEAKER_CHEER = 4,          /* won */
    TV_SPEAKER_DROOP = 5           /* lost; held at its end before the set is switched on */
};

/* The set when it opens on a microgame: frames of the zoom into the picture
 * (TvStage.openMain and openSub). */
#define TV_OPEN_MAIN_FRAMES 7
#define TV_OPEN_SUB_FRAMES 9
#define TV_OPEN_TICKS 10           /* PLAY_COMMAND_TICKS, PLAY_RESULT_TICKS: the zoom back */

/* TvStage.messageState: the message that slides over the bottom screen. */
enum TvMessageState {
    TV_MESSAGE_WAITING = 0,
    TV_MESSAGE_SHOWN = 1,          /* slid in from the right (021ec6f0) */
    TV_MESSAGE_GONE = 2            /* slid out to the left (021ec780) */
};
#define TV_MESSAGE_RIGHT 0x180     /* its x before, in the middle and after */
#define TV_MESSAGE_CENTER 0x80
#define TV_MESSAGE_LEFT (-0x80)
#define TV_MESSAGE_Y 0x60
/* The slides take 24 ticks: this many frames at a tempo. */
#define TV_MESSAGE_SLIDE_FRAMES(tempo) (0xB40 / (tempo))
#define TV_INTRO_TICKS 240

#define TV_DIALS 4
#define TV_SCORE_DIGITS 3
#define TV_SCORE_SAMPLE 30         /* animation of GPTvOT1: "Sample" */
#define TV_SIGNAL_NONE 0x1D        /* GPTvOT1: no signal; the 3 before it 1 to 3 bars */

typedef struct TvStage {
    MicrogamePlay play;
    StageSpriteSet mainSprites;                    /* 0x422EC GPTvOB0-5: the bottom screen */
    StageSpriteSet subSprites;                     /* 0x422FC GPTvOT0-5: the top screen */
    CanvasSurface blankTile;                       /* 0x4230C one empty tile, copied over the BGs' first */
    BgLayer openMain[TV_OPEN_MAIN_FRAMES];         /* 0x42334 the zoom into the picture, */
    BgLayer openSub[TV_OPEN_SUB_FRAMES];           /* 0x423C0 bottom and top screen */
    BgLayer pictures[TV_PICTURES];                 /* 0x42474 enum TvPicture */
    BgLayer frameMain;                             /* 0x4258C the television around its picture */
    BgLayer frameSub;                              /* 0x425A0 the top of the set with the dials' strip */
    BgLayer gameOverMain;                          /* 0x425B4 the set switched off, behind the */
    BgLayer gameOverSub;                           /* 0x425C8 score panel */
    unsigned char sound[8];                        /* 0x425DC TV_SOUND_POWER_ON */
    StageSprite scoreDigits[TV_SCORE_DIGITS];      /* 0x425E4 top screen, hundreds first */
    StageSprite dials[TV_DIALS];                   /* 0x42A34 top screen, a dial per life */
    StageSprite emblem;                            /* 0x42FF4 top screen, Wario's W */
    /* 0x43164 top screen, what the score stands in: a robot's head, a glass
     * bowl or a slot machine's window. */
    StageSprite scoreBox;
    StageSprite unused432D4;                       /* 0x432D4 constructed and destructed only */
    StageSprite mustache[2];                       /* 0x43444 bottom screen, left and right half */
    StageSprite speakers[2];                       /* 0x43724 bottom screen, left and right */
    StageSprite message;                           /* 0x43A04 "SPEED UP", "BOSS STAGE", "1UP", "GAME OVER" */
    StageSprite plate;                             /* 0x43B74 bottom screen, the name of the series */
    /* 0x43CE4 top screen, upper right, only in PLAY_MODE_7 (a game opened in
     * the Center, ov005): three bars, probably the wireless link. */
    StageSprite signal;
    int style;                                     /* 0x43E54 enum TvStyle */
    int series;                                    /* 0x43E58 enum TvSeries */
    unsigned char gameOverSettled;                 /* 0x43E5C set 60 ticks into the game over */
    unsigned char pad43E5D[3];
    int messageState;                              /* 0x43E60 enum TvMessageState */
    unsigned char noIntro;                         /* 0x43E64 the modes other than PLAY_MODE_SETS */
    unsigned char isSample;                        /* 0x43E65 PLAY_MODE_SLOT_8: "Sample" for the score */
    unsigned char showsDials;                      /* 0x43E66 off in modes 3, 6, 8 and 11 */
    unsigned char pad43E67;
    /* 0x43E68 the virtual base. */
} TvStage;
STAGE_FIELD(TvStage, mainSprites, 0x422EC);
STAGE_FIELD(TvStage, mainSprites.cells, 0x422F4);
STAGE_FIELD(TvStage, subSprites, 0x422FC);
STAGE_FIELD(TvStage, subSprites.cells, 0x42304);
STAGE_FIELD(TvStage, blankTile, 0x4230C);
STAGE_FIELD(TvStage, openMain, 0x42334);
STAGE_FIELD(TvStage, openSub, 0x423C0);
STAGE_FIELD(TvStage, pictures, 0x42474);
STAGE_FIELD(TvStage, frameMain, 0x4258C);
STAGE_FIELD(TvStage, frameSub, 0x425A0);
STAGE_FIELD(TvStage, gameOverMain, 0x425B4);
STAGE_FIELD(TvStage, gameOverSub, 0x425C8);
STAGE_FIELD(TvStage, sound, 0x425DC);
STAGE_FIELD(TvStage, scoreDigits, 0x425E4);
STAGE_FIELD(TvStage, dials, 0x42A34);
STAGE_FIELD(TvStage, emblem, 0x42FF4);
STAGE_FIELD(TvStage, scoreBox, 0x43164);
STAGE_FIELD(TvStage, mustache, 0x43444);
STAGE_FIELD(TvStage, speakers, 0x43724);
STAGE_FIELD(TvStage, message, 0x43A04);
STAGE_FIELD(TvStage, plate, 0x43B74);
STAGE_FIELD(TvStage, signal, 0x43CE4);
STAGE_FIELD(TvStage, style, 0x43E54);
STAGE_FIELD(TvStage, series, 0x43E58);
STAGE_FIELD(TvStage, gameOverSettled, 0x43E5C);
STAGE_FIELD(TvStage, messageState, 0x43E60);
STAGE_FIELD(TvStage, noIntro, 0x43E64);
STAGE_FIELD(TvStage, showsDials, 0x43E66);
STAGE_CHECK(sizeof(TvStage) == 0x43E68);

/* ---- The tables ----------------------------------------------------------
 * All indexed by style except the timelines and the pictures. The names are
 * proposals (renames file); the link names stay target_XXXXXXXX. */

/* Cell animation numbers. The moustache's halves have their own tables. */
#define gTvMustacheLeftStill target_021ec958
#define gTvMustacheLeftIdle target_021ec94c
#define gTvMustacheLeftRise target_021ec964     /* the intro */
#define gTvMustacheLeftBounce target_021ec934   /* a round starts */
#define gTvMustacheLeftCheer target_021ec91c    /* won */
#define gTvMustacheLeftDroop target_021ec940    /* lost */
#define gTvMustacheRightStill target_021ec9a0
#define gTvMustacheRightIdle target_021eca18
#define gTvMustacheRightRise target_021eca3c
#define gTvMustacheRightBounce target_021eca00
#define gTvMustacheRightCheer target_021ec970
#define gTvMustacheRightDroop target_021ec910
#define gTvEmblemStill target_021ec9e8
#define gTvEmblemIdle target_021ec97c
#define gTvEmblemRise target_021ec9b8
#define gTvEmblemBounce target_021ec988
#define gTvEmblemDroop target_021ec994
#define gTvDialFirst target_021ec9dc            /* + enum TvDialAnimation */
#define gTvSpeakerFirst target_021eca0c         /* + enum TvSpeakerAnimation */
#define gTvScoreBoxAnimation target_021eca48
#define gTvDigitZero target_021eca24            /* the digit 0; the others follow */
#define gTvMessageSpeedUp target_021ec9f4
#define gTvMessageBoss target_021ec9c4
#define gTvMessageOneUp target_021ec9ac
#define gTvMessageGameOver target_021ec9d0
/* The score's y and the distance of its digits, in pixels. */
#define gTvScoreY target_021ec928
#define gTvDigitSpacing target_021eca30

/* What the television shows in each phase (TvTimelineStep). */
#define gTvPowerOnTimeline target_021ecbac      /* 15 steps, loops from 12 */
#define gTvRoundStartTimeline target_021eca6c   /* 5, from 4 */
#define gTvWonTimeline target_021eca94          /* 5, from 1 */
#define gTvLostTimeline target_021ecabc         /* 5, from 3 */
#define gTvOneUpTimeline target_021eca54        /* 3, from 2 */
#define gTvSpeedUpTimeline target_021ecb44      /* 6, from 5 */
#define gTvBossTimeline target_021ecb14         /* 6, from 5 */
#define gTvGameOverTimeline target_021ecae4     /* 6, from 0 */

/* The character sets of the pictures: gTvPictureChars[gTvPictureCharIndex
 * [picture]]; the pictures up to TV_PICTURE_STATIC_2 share set 0. */
#define gTvPictureCharIndex target_021ecb74
#define gTvPictureChars target_021ed338
/* The character sets of the zoom, [style][frame]. */
#define gTvOpenMainChars target_021ed4f4
#define gTvOpenSubChars target_021ed59c
#define gTvFrameMainChars target_021ed2e0
#define gTvFrameSubChars target_021ed2c8
#define gTvGameOverMainChars target_021ed1d8
#define gTvGameOverSubChars target_021ed1c0

/* File names. */
#define gTvStyleCodes target_021ed220           /* "Sh", "Gt", "Mx", "Hd", "Mr", "Sh" */
#define gTvOpenMainFiles target_021ed2f8        /* "GP%sOpB0.NSCR" ...: the style's letters */
#define gTvOpenSubFiles target_021ed314
#define gTvPictureFiles target_021ed384
#define gTvFrameMainFiles target_021ed1a8
#define gTvFrameSubFiles target_021ed190
#define gTvGameOverMainFiles target_021ed208
#define gTvGameOverSubFiles target_021ed1f0
#define gTvMainCellFiles target_021ed238
#define gTvMainAnimationFiles target_021ed250
#define gTvMainCharFiles target_021ed268
#define gTvSubCellFiles target_021ed280
#define gTvSubAnimationFiles target_021ed298
#define gTvSubCharFiles target_021ed2b0
#define gTvFolder target_021eda88               /* "Menu/GPTv" */
#define gTvPaletteFile target_021eda94          /* "GPTvB.NCLR": the set and its pictures */
#define gTvMainObjPaletteFile target_021edaa0   /* "GPTvOB.NCLR" */
#define gTvSubObjPaletteFile target_021edaac    /* "GPTvOT.NCLR" */
#define gTvOpenPaletteFile target_021edab8      /* "GPTvOpen.NCLR" */
#define gTvGameOverPaletteFile target_021edac8  /* "GPTvGameover.NCLR" */

/* The class's tables. */
#define gTvStageConstructionTables target_021ed360 /* passed to the base's constructor and destructor */
#define gTvStageVtable target_021ed77c
#define gTvStageControlVtable target_021ed7dc
#define gTvStageVirtualBaseVtable target_021ed8dc

#ifdef __cplusplus
extern "C" {
#endif
extern short gTvMustacheLeftStill[], gTvMustacheLeftIdle[], gTvMustacheLeftRise[],
    gTvMustacheLeftBounce[], gTvMustacheLeftCheer[], gTvMustacheLeftDroop[];
extern short gTvMustacheRightStill[], gTvMustacheRightIdle[], gTvMustacheRightRise[],
    gTvMustacheRightBounce[], gTvMustacheRightCheer[], gTvMustacheRightDroop[];
extern short gTvEmblemStill[], gTvEmblemIdle[], gTvEmblemRise[], gTvEmblemBounce[],
    gTvEmblemDroop[];
extern short gTvDialFirst[], gTvSpeakerFirst[], gTvScoreBoxAnimation[];
extern short gTvMessageSpeedUp[], gTvMessageBoss[], gTvMessageOneUp[], gTvMessageGameOver[];
extern const short gTvScoreY[], gTvDigitSpacing[], gTvDigitZero[];
extern TvTimelineStep gTvPowerOnTimeline[], gTvRoundStartTimeline[], gTvWonTimeline[],
    gTvLostTimeline[], gTvOneUpTimeline[], gTvSpeedUpTimeline[], gTvBossTimeline[],
    gTvGameOverTimeline[];
extern int gTvPictureCharIndex[TV_PICTURES];
extern const void *gTvPictureChars[];
extern const void *gTvOpenMainChars[TV_STYLES][TV_OPEN_MAIN_FRAMES];
extern const void *gTvOpenSubChars[TV_STYLES][TV_OPEN_SUB_FRAMES];
extern const void *gTvFrameMainChars[], *gTvFrameSubChars[], *gTvGameOverMainChars[],
    *gTvGameOverSubChars[];
extern const char *gTvStyleCodes[], *gTvOpenMainFiles[], *gTvOpenSubFiles[], *gTvPictureFiles[],
    *gTvFrameMainFiles[], *gTvFrameSubFiles[], *gTvGameOverMainFiles[], *gTvGameOverSubFiles[],
    *gTvMainCellFiles[], *gTvMainAnimationFiles[], *gTvMainCharFiles[], *gTvSubCellFiles[],
    *gTvSubAnimationFiles[], *gTvSubCharFiles[];
extern char gTvFolder[], gTvPaletteFile[], gTvMainObjPaletteFile[], gTvSubObjPaletteFile[],
    gTvOpenPaletteFile[], gTvGameOverPaletteFile[];
extern void *gTvStageConstructionTables[], *gTvStageVtable[], *gTvStageControlVtable[],
    *gTvStageVirtualBaseVtable[];
#ifdef __cplusplus
}
#endif

#endif
