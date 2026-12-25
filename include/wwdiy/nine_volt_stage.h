/* 9-Volt's stage (ov025, class CGPNv): what both screens show around the
 * microgames of the shop's fifth stage, and of a D.I.Y. stage with his theme.
 *
 * It is an old platform game, "SUPER 9-VOLT": 9-Volt rides his skateboard
 * down a street on the bottom screen, the sky with the score is the top one.
 * To start a microgame he jumps against a "?" block, and the view moves into
 * the block; won, he hits coins out of it; lost, a pit opens under him. A
 * castle scene follows every cycle of the stage.
 *
 * NineVoltStage is the scene object: MicrogamePlay and the members ov025
 * adds. The tilemaps are files of E/Menu/GPNv; palettes, characters, cells
 * and animations are in the overlay itself. C and C++ compatible. */
#ifndef WWDIY_NINE_VOLT_STAGE_H
#define WWDIY_NINE_VOLT_STAGE_H
#include "wwdiy/stage_sprite.h"

/* Sound ids, by the names in the game's sound archive. */
enum NineVoltSound {
    NINE_VOLT_SOUND_JUMP = 0x117,          /* SEQ_S_STAGE_NV_JUMP1 */
    NINE_VOLT_SOUND_SKATEBOARD = 0x118,
    NINE_VOLT_SOUND_HEAD = 0x119,          /* his head hits the block */
    NINE_VOLT_SOUND_COIN = 0x11A,
    NINE_VOLT_SOUND_FALL = 0x11C,
    NINE_VOLT_SOUND_POWER_UP = 0x11D,
    NINE_VOLT_SOUND_ONE_UP = 0x11E,
    NINE_VOLT_SOUND_FLAG = 0x11F,
    NINE_VOLT_SOUND_FIREWORK = 0x120,      /* SEQ_S_STAGE_NV_KILLER1 */
    NINE_VOLT_MUSIC_OPENING = 0x1ED,       /* SEQ_M_NV_OP1 */
    NINE_VOLT_MUSIC_BRIDGE = 0x1EE,
    NINE_VOLT_MUSIC_NEXT = 0x1EF,
    NINE_VOLT_MUSIC_OK = 0x1F0,
    NINE_VOLT_MUSIC_NG = 0x1F1,
    NINE_VOLT_MUSIC_GAME_OVER = 0x1F2,
    NINE_VOLT_MUSIC_RESULT = 0x1F3,
    NINE_VOLT_MUSIC_SPEED_UP = 0x1F4,
    NINE_VOLT_MUSIC_BOSS = 0x1F5,
    NINE_VOLT_MUSIC_CASTLE_IN = 0x1F6,     /* SEQ_M_NV_CM_IN1 ("CM", an interlude) */
    NINE_VOLT_MUSIC_CASTLE = 0x1F7,
    NINE_VOLT_MUSIC_CASTLE_OUT = 0x1F8
};

/* Cell animations of the bottom screen (gNineVoltMainAnimations). */
enum NineVoltAnimation {
    NINE_VOLT_ANIM_KEEP = -1,              /* a keyframe that switches to none */
    NINE_VOLT_ANIM_BOARD = 0,              /* the skateboard */
    NINE_VOLT_ANIM_RUN = 1,                /* 1-10: 9-Volt */
    NINE_VOLT_ANIM_LEAP = 2,               /* jumping onto the board */
    NINE_VOLT_ANIM_OLLIE = 3,              /* jumping with the board */
    NINE_VOLT_ANIM_RIDE = 4,
    NINE_VOLT_ANIM_PUSH = 5,               /* pushing off, then riding on */
    NINE_VOLT_ANIM_BACK = 6,               /* blinking: back after the fall */
    NINE_VOLT_ANIM_EAT_POWER_UP = 7,       /* he eats it, then flashes in colours */
    NINE_VOLT_ANIM_EAT_PEACH = 8,
    NINE_VOLT_ANIM_OLLIE_WON = 9,          /* jumping, beaming */
    NINE_VOLT_ANIM_FALL = 10,              /* without eyes and board */
    NINE_VOLT_ANIM_EYES = 11,
    NINE_VOLT_ANIM_COIN = 12,
    NINE_VOLT_ANIM_BLOCK = 13,             /* the "?" block */
    NINE_VOLT_ANIM_BLOCK_USED = 14,
    NINE_VOLT_ANIM_POWER_UP = 15,          /* something red and hot with a face */
    NINE_VOLT_ANIM_PEACH = 16,             /* a life */
    NINE_VOLT_ANIM_GAME_START = 17,        /* 17-21: the messages */
    NINE_VOLT_ANIM_SPEED_UP = 18,
    NINE_VOLT_ANIM_ONE_UP = 19,
    NINE_VOLT_ANIM_BOSS_STAGE = 20,
    NINE_VOLT_ANIM_GAME_OVER = 21,
    NINE_VOLT_ANIM_SMALL_DIGIT = 22        /* 22-31: 0 to 9 */
};

/* Cell animations of the top screen (gNineVoltSubAnimations). */
enum NineVoltSubAnimation {
    NINE_VOLT_SUB_COIN = 0,
    NINE_VOLT_SUB_DIGIT = 1,               /* 1-10: the red score, 0 to 9 */
    NINE_VOLT_SUB_GO = 21,
    NINE_VOLT_SUB_NAME = 22,
    NINE_VOLT_SUB_HELMET = 23,
    NINE_VOLT_SUB_LIVES = 24,              /* 24-28: "x00" to "x04" */
    NINE_VOLT_SUB_LIFE_LOST = 29,          /* + lives left: blinks to it from one more */
    NINE_VOLT_SUB_LIVES_FILL = 33,         /* "x00" blinks to "x04" */
    NINE_VOLT_SUB_LIFE_WON = 33            /* + lives so far (1-3): blinks to one more */
};

/* NineVoltStage.introMain and introSub. */
enum NineVoltIntroPicture {
    NINE_VOLT_INTRO_BLACK = 0,
    NINE_VOLT_INTRO_WHITE = 1,
    NINE_VOLT_INTRO_GARBLED = 2,           /* a garbled title, like a console with a bad contact */
    NINE_VOLT_INTRO_TITLE = 3,             /* the street with the title board, 80 tiles wide */
    NINE_VOLT_INTRO_GARBLED_SKY = 4
};

/* NineVoltStage.castleSprites. */
enum NineVoltCastleSprite {
    NINE_VOLT_CASTLE_RIDER = 0,            /* bottom screen: 9-Volt riding into the gate */
    NINE_VOLT_CASTLE_FLAG = 1,             /* top screen, as all the others */
    NINE_VOLT_CASTLE_FIREWORK = 2,         /* 2-5 */
    NINE_VOLT_CASTLE_NAME = 6,             /* 6-8: the bar with the lives, again */
    NINE_VOLT_CASTLE_ICON = 7,
    NINE_VOLT_CASTLE_LIVES = 8
};
#define NINE_VOLT_CASTLE_SPRITES 9
#define NINE_VOLT_FIREWORKS 4
/* Their cell animations (gNineVoltCastleAnimations). */
#define NINE_VOLT_CASTLE_ANIM_RIDE 0
#define NINE_VOLT_CASTLE_ANIM_NAME 12
#define NINE_VOLT_CASTLE_ANIM_HELMET 13
#define NINE_VOLT_CASTLE_ANIM_LIVES 14     /* 14-18: "x00" to "x04" */
#define NINE_VOLT_CASTLE_ANIM_FIREWORK 19
#define NINE_VOLT_CASTLE_ANIM_FLAG 20

/* NineVoltStage.castleStep. */
enum NineVoltCastleStep {
    NINE_VOLT_CASTLE_LEAVING = 0,          /* he rides out of the street; it fades out */
    NINE_VOLT_CASTLE_SHOWN = 1,
    NINE_VOLT_CASTLE_RETURNED = 2          /* he rides back into the street */
};

#define NINE_VOLT_DIGITS 3
#define NINE_VOLT_OPEN_FRAMES 10
#define NINE_VOLT_PIT_FRAMES 6
/* The street scrolls this far between two rounds; its tilemap (80 tiles)
 * shows the same picture at both ends. BG1 holds 64 tiles: from 256 pixels
 * on, the part 32 tiles further is copied and the scroll starts again. */
#define NINE_VOLT_SCROLL_LENGTH 384
#define NINE_VOLT_SCROLL_WRAP 256
#define NINE_VOLT_INTRO_TICKS 420
#define NINE_VOLT_SESSION_INTRO_TICKS 240

/* Keyframe times. The motions advance one frame at a time whatever the
 * tempo, so a keyframe meant for a time of a phase (in ticks) is put at
 * ticks * 120 / gPlayTempo frames. The CALL form calls the division routine
 * itself, as some functions do. */
#define NINE_VOLT_TICKS(ticks) ((unsigned short)((ticks) * PLAY_TEMPO_BASE / gPlayTempo))
#define NINE_VOLT_TICKS_CALL(ticks) \
    ((unsigned short)_s32_div_f((ticks) * PLAY_TEMPO_BASE, gPlayTempo))

typedef struct NineVoltStage {
    MicrogamePlay play;
    StageSpriteSet mainSprites;            /* 0x422EC the bottom screen's */
    StageSpriteSet subSprites;             /* 0x422FC the top screen's */
    StageSpriteSet castle;                 /* 0x4230C the castle scene's */
    CanvasSurface blankTile;               /* 0x4231C one empty tile, copied over the BGs' first */
    BgLayer introMain[5];                  /* 0x42344 enum NineVoltIntroPicture, bottom */
    BgLayer introSub[5];                   /* 0x423A8 and top screen */
    BgLayer openMain[10];                  /* 0x4240C the zoom into the "?" block, GPNvOB0-9 */
    BgLayer openSub[10];                   /* 0x424D4 GPNvOT0-9 */
    BgLayer bossOpenMain[10];              /* 0x4259C the same under the red sky of the boss */
    BgLayer bossOpenSub[10];               /* 0x42664 */
    BgLayer pit[6];                        /* 0x4272C the street with no pit, 1-5 a pit opens, closes */
    BgLayer streetMain;                    /* 0x427A4 GPNvScrollB0: hills and bricks, 80 tiles wide, */
    BgLayer streetSub;                     /* 0x427B8 and the clouds above them */
    BgLayer skyMain;                       /* 0x427CC GPNvSkyB0, blue */
    BgLayer skySub;                        /* 0x427E0 */
    BgLayer firstStreetMain;               /* 0x427F4 GPNvScrollB1: the street that follows the title, */
    BgLayer firstStreetSub;                /* 0x42808 with an airship */
    BgLayer wonSkyMain;                    /* 0x4281C GPNvSkyB1, yellow */
    BgLayer wonSkySub;                     /* 0x42830 */
    BgLayer lostSkyMain;                   /* 0x42844 GPNvSkyB2, purple */
    BgLayer lostSkySub;                    /* 0x42858 */
    BgLayer bossSkyMain;                   /* 0x4286C GPNvSkyB3, red */
    BgLayer bossSkySub;                    /* 0x42880 */
    BgLayer scoreStreetMain;               /* 0x42894 GPNvScrollResB0: the way back to the title board, */
    BgLayer scoreStreetSub;                /* 0x428A8 shown at the score screen */
    BgLayer castleSkyMain;                 /* 0x428BC GPNvSkyCMB0 */
    BgLayer castleSkySub;                  /* 0x428D0 */
    BgLayer castleMain;                    /* 0x428E4 GPNvScrollCMB0: the gate, GPNvScrollCMT0: the */
    BgLayer castleSub;                     /* 0x428F8 battlements */
    StageSprite scoreDigits[3];            /* 0x4290C top screen, the red score over the "?" block */
    StageSprite livesLabel;                /* 0x42D5C top screen, "x03" in the upper bar */
    StageSprite nineVolt;                  /* 0x42ECC bottom screen, 9-Volt (enum NineVoltAnimation) */
    StageSprite block;                     /* 0x4303C bottom screen, the "?" block over his head */
    StageSprite coinMain;                  /* 0x431AC a coin out of the block: bottom screen */
    StageSprite coinSub;                   /* 0x4331C and, 192 lines further up, top screen */
    StageSprite board;                     /* 0x4348C bottom screen, the skateboard without him */
    StageSprite eyes;                      /* 0x435FC bottom screen, his eyes, which fall last */
    StageSprite powerUp;                   /* 0x4376C bottom screen, the power-up or the peach */
    StageSprite message;                   /* 0x438DC bottom screen, "SPEED UP" and the others */
    StageSprite nameLabel;                 /* 0x43A4C top screen, "9-VOLT" */
    StageSprite livesIcon;                 /* 0x43BBC top screen, his helmet before livesLabel */
    StageSprite goSign;                    /* 0x43D2C top screen, "GO!!" before the first round */
    StageSprite topScoreDigits[3];         /* 0x43E9C bottom screen, the best score after "TOP-" */
    StageSprite castleSprites[9];          /* 0x442EC the castle scene, enum NineVoltCastleSprite */
    int scroll;                            /* 0x44FDC of the street, pixels in 20.12 */
    /* 0x44FE0 the boss is being played: the sky is red. Set by onBoss, cleared
     * when the outro changes the sky. */
    unsigned char bossSky;
    /* 0x44FE1 the first round of a session: the street begins at the title
     * board. Cleared when the first microgame opens. */
    unsigned char firstRound;
    unsigned char scoreScrollDone;         /* 0x44FE2 the score screen's scroll has arrived */
    unsigned char bridgeMusicStarted;      /* 0x44FE3 in the intro */
    int introStep;                         /* 0x44FE4 0 the garbled start, 1 the title */
    int castleStep;                        /* 0x44FE8 enum NineVoltCastleStep */
    unsigned char flagRaised;              /* 0x44FEC the castle was touched */
    /* 0x44FED back from the castle: no block until the next one scrolls in. */
    unsigned char fromCastle;
    unsigned char pad44FEE[2];
    unsigned char sound[8];                /* 0x44FF0 the sound effects */
    unsigned char skateSoundPlayed;        /* 0x44FF8 in this phase */
    unsigned char headSoundPlayed;         /* 0x44FF9 */
    unsigned char itemSoundPlayed;         /* 0x44FFA of the power-up or the peach */
    unsigned char pad44FFB;
    /* 0x44FFC the virtual base. */
} NineVoltStage;
STAGE_FIELD(NineVoltStage, mainSprites, 0x422EC);
STAGE_FIELD(NineVoltStage, subSprites, 0x422FC);
STAGE_FIELD(NineVoltStage, castle, 0x4230C);
STAGE_FIELD(NineVoltStage, blankTile, 0x4231C);
STAGE_FIELD(NineVoltStage, introMain, 0x42344);
STAGE_FIELD(NineVoltStage, introSub, 0x423A8);
STAGE_FIELD(NineVoltStage, openMain, 0x4240C);
STAGE_FIELD(NineVoltStage, openSub, 0x424D4);
STAGE_FIELD(NineVoltStage, bossOpenMain, 0x4259C);
STAGE_FIELD(NineVoltStage, bossOpenSub, 0x42664);
STAGE_FIELD(NineVoltStage, pit, 0x4272C);
STAGE_FIELD(NineVoltStage, streetMain, 0x427A4);
STAGE_FIELD(NineVoltStage, streetSub, 0x427B8);
STAGE_FIELD(NineVoltStage, skyMain, 0x427CC);
STAGE_FIELD(NineVoltStage, skySub, 0x427E0);
STAGE_FIELD(NineVoltStage, firstStreetMain, 0x427F4);
STAGE_FIELD(NineVoltStage, firstStreetSub, 0x42808);
STAGE_FIELD(NineVoltStage, wonSkyMain, 0x4281C);
STAGE_FIELD(NineVoltStage, wonSkySub, 0x42830);
STAGE_FIELD(NineVoltStage, lostSkyMain, 0x42844);
STAGE_FIELD(NineVoltStage, lostSkySub, 0x42858);
STAGE_FIELD(NineVoltStage, bossSkyMain, 0x4286C);
STAGE_FIELD(NineVoltStage, bossSkySub, 0x42880);
STAGE_FIELD(NineVoltStage, scoreStreetMain, 0x42894);
STAGE_FIELD(NineVoltStage, scoreStreetSub, 0x428A8);
STAGE_FIELD(NineVoltStage, castleSkyMain, 0x428BC);
STAGE_FIELD(NineVoltStage, castleSkySub, 0x428D0);
STAGE_FIELD(NineVoltStage, castleMain, 0x428E4);
STAGE_FIELD(NineVoltStage, castleSub, 0x428F8);
STAGE_FIELD(NineVoltStage, scoreDigits, 0x4290C);
STAGE_FIELD(NineVoltStage, livesLabel, 0x42D5C);
STAGE_FIELD(NineVoltStage, nineVolt, 0x42ECC);
STAGE_FIELD(NineVoltStage, block, 0x4303C);
STAGE_FIELD(NineVoltStage, coinMain, 0x431AC);
STAGE_FIELD(NineVoltStage, coinSub, 0x4331C);
STAGE_FIELD(NineVoltStage, board, 0x4348C);
STAGE_FIELD(NineVoltStage, eyes, 0x435FC);
STAGE_FIELD(NineVoltStage, powerUp, 0x4376C);
STAGE_FIELD(NineVoltStage, message, 0x438DC);
STAGE_FIELD(NineVoltStage, nameLabel, 0x43A4C);
STAGE_FIELD(NineVoltStage, livesIcon, 0x43BBC);
STAGE_FIELD(NineVoltStage, goSign, 0x43D2C);
STAGE_FIELD(NineVoltStage, topScoreDigits, 0x43E9C);
STAGE_FIELD(NineVoltStage, castleSprites, 0x442EC);
STAGE_FIELD(NineVoltStage, scroll, 0x44FDC);
STAGE_FIELD(NineVoltStage, bossSky, 0x44FE0);
STAGE_FIELD(NineVoltStage, introStep, 0x44FE4);
STAGE_FIELD(NineVoltStage, castleStep, 0x44FE8);
STAGE_FIELD(NineVoltStage, flagRaised, 0x44FEC);
STAGE_FIELD(NineVoltStage, sound, 0x44FF0);
STAGE_FIELD(NineVoltStage, skateSoundPlayed, 0x44FF8);
STAGE_CHECK(sizeof(NineVoltStage) == 0x44FFC);

/* ---- Data ----------------------------------------------------------------
 * The names are proposals (renames file); the link names stay
 * target_XXXXXXXX. */
#define gNineVoltFolder target_021f0810  /* "Menu/GPNv" */
#define gNineVoltIntroMainFiles target_021efd98  /* tilemap files, by the members */
#define gNineVoltIntroSubFiles target_021efdac
#define gNineVoltPitFiles target_021efdc0
#define gNineVoltOpenMainFiles target_021efec8
#define gNineVoltOpenSubFiles target_021efdd8
#define gNineVoltBossOpenMainFiles target_021efe00
#define gNineVoltBossOpenSubFiles target_021efea0
#define gNineVoltStreetMainFile target_021f081c
#define gNineVoltStreetSubFile target_021f0830
#define gNineVoltSkyMainFile target_021f0844
#define gNineVoltSkySubFile target_021f0854
#define gNineVoltFirstStreetMainFile target_021f0864
#define gNineVoltFirstStreetSubFile target_021f0878
#define gNineVoltWonSkyMainFile target_021f088c
#define gNineVoltWonSkySubFile target_021f089c
#define gNineVoltLostSkyMainFile target_021f08ac
#define gNineVoltLostSkySubFile target_021f08bc
#define gNineVoltBossSkyMainFile target_021f08cc
#define gNineVoltBossSkySubFile target_021f08dc
#define gNineVoltScoreStreetMainFile target_021f08ec
#define gNineVoltScoreStreetSubFile target_021f0904
#define gNineVoltCastleSkyMainFile target_021f091c
#define gNineVoltCastleSkySubFile target_021f0930
#define gNineVoltCastleMainFile target_021f0944
#define gNineVoltCastleSubFile target_021f0958
#define gNineVoltIntroPaletteFile target_021f096c  /* "GPNvDemoB.NCLR", for the garbled pictures */
#define gNineVoltIntroCharFile target_021f097c  /* "GPNvDemoB.NCGR" */
#define gNineVoltStreetPalette target_021f098c  /* embedded palettes (NCLR) */
#define gNineVoltObjPalette target_021f0a4c
#define gNineVoltOpenMainPalette target_021f0b30
#define gNineVoltOpenSubPalette target_021f0bac
#define gNineVoltCastlePalette target_021f0c6c
#define gNineVoltCastleObjPalette target_021f0d2c
#define gNineVoltStreetChars target_021f0e10  /* embedded characters (NCGR, LZ77) */
#define gNineVoltMainObjChars target_021f1858
#define gNineVoltSubObjChars target_021f3310
#define gNineVoltCastleChars target_021f727c
#define gNineVoltCastleObjChars target_021f765c
#define gNineVoltOpenMainChars target_021efe28  /* [frame], for both skies */
#define gNineVoltOpenSubChars target_021efe78
#define gNineVoltMainCells target_021f7b30  /* embedded cells (NCER) and cell animations (NANR) */
#define gNineVoltMainAnimations target_021f8314
#define gNineVoltSubCells target_021f8bf8
#define gNineVoltSubAnimations target_021f8ffc
#define gNineVoltCastleCells target_021f9a98
#define gNineVoltCastleAnimations target_021f9dec
#define gNineVoltFireworkX target_021efd90  /* the fireworks over the castle */
#define gNineVoltFireworkY target_021efd88
#define gNineVoltConstructionTables target_021efe54  /* passed to the base's constructor and destructor */
#define gNineVoltStageVtable target_021f0504
#define gNineVoltStageControlVtable target_021f0564
#define gNineVoltStageVirtualBaseVtable target_021f0664
#ifdef __cplusplus
extern "C" {
#endif
extern char gNineVoltFolder[], gNineVoltStreetMainFile[], gNineVoltStreetSubFile[],
    gNineVoltSkyMainFile[], gNineVoltSkySubFile[], gNineVoltFirstStreetMainFile[],
    gNineVoltFirstStreetSubFile[], gNineVoltWonSkyMainFile[], gNineVoltWonSkySubFile[],
    gNineVoltLostSkyMainFile[], gNineVoltLostSkySubFile[], gNineVoltBossSkyMainFile[],
    gNineVoltBossSkySubFile[], gNineVoltScoreStreetMainFile[], gNineVoltScoreStreetSubFile[],
    gNineVoltCastleSkyMainFile[], gNineVoltCastleSkySubFile[], gNineVoltCastleMainFile[],
    gNineVoltCastleSubFile[], gNineVoltIntroPaletteFile[], gNineVoltIntroCharFile[];
extern const char *gNineVoltIntroMainFiles[], *gNineVoltIntroSubFiles[], *gNineVoltPitFiles[],
    *gNineVoltOpenMainFiles[], *gNineVoltOpenSubFiles[], *gNineVoltBossOpenMainFiles[],
    *gNineVoltBossOpenSubFiles[];
extern unsigned char gNineVoltStreetPalette[], gNineVoltObjPalette[], gNineVoltOpenMainPalette[],
    gNineVoltOpenSubPalette[], gNineVoltCastlePalette[], gNineVoltCastleObjPalette[],
    gNineVoltStreetChars[], gNineVoltMainObjChars[], gNineVoltSubObjChars[],
    gNineVoltCastleChars[], gNineVoltCastleObjChars[], gNineVoltMainCells[],
    gNineVoltMainAnimations[], gNineVoltSubCells[], gNineVoltSubAnimations[],
    gNineVoltCastleCells[], gNineVoltCastleAnimations[];
extern const void *gNineVoltOpenMainChars[], *gNineVoltOpenSubChars[];
/* volatile is needed for the exact match: each burst reads its position again */
extern const volatile short gNineVoltFireworkX[4], gNineVoltFireworkY[4];
extern void *gNineVoltConstructionTables[], *gNineVoltStageVtable[],
    *gNineVoltStageControlVtable[], *gNineVoltStageVirtualBaseVtable[];
#ifdef __cplusplus
}
#endif

#endif
