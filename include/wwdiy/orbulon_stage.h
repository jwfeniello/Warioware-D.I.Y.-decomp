/* Orbulon's stage (ov024, class CGPOb): the play scene between microgames
 * as the live broadcast of his rocket's flight on "Diamond News". Field
 * notes: docs/microgame_engine.md, "The play scene (ov020)"; the graphics
 * are in E/Menu/GPOb of the ROM and, packed, in the overlay's own data.
 *
 * During a session the rocket, with Orbulon on its nose, stands in the sky
 * of the top screen on a column of smoke that fills the bottom one. Its
 * four stages are the lives: a lost game blows one off. The score is the
 * height in metres. The sky scrolls by, and changes from blue to red to
 * violet when a level is done; then a "News Flash!" shows a professor who
 * explains the thing.
 *
 * OrbulonStage is MicrogamePlay and the members the subclass adds.
 * STAGE_FIELD checks the offsets. C and C++ compatible. */
#ifndef WWDIY_ORBULON_STAGE_H
#define WWDIY_ORBULON_STAGE_H
#include "wwdiy/stage_scene.h"

/* ---- Pictures --------------------------------------------------------------
 * Full-screen backgrounds, loaded as tilemaps (.NSCR) by
 * OrbulonStage_SetUp. The sky is on BG2, smoke and speed lines on BG1. */
#define ORBULON_NO_PICTURE (-1)
/* OrbulonStage.mainScreens: the bottom screen. */
enum OrbulonMainScreen {
    ORBULON_MAIN_SKY = 0,          /* 0-2 GPObSky0-2 blue, red, violet; 64 tiles high. 0 also
                                    *     means the sky of this level (OrbulonStage.sky) */
    ORBULON_MAIN_SMOKE = 3,        /* 3-10 GPObSmokeB0-7 the smoke under the rocket */
    ORBULON_MAIN_SMOKE_RISES = 11, /* 11-20 GPObSmokeUpB0-9 at the start of a flight */
    /* 21-25 GPObSpeedB0-4 speed lines; the red ones are 26-30, the violet
     * ones 31-35 (+ 5 * sky). */
    ORBULON_MAIN_SPEED = 21,
    ORBULON_MAIN_SMOKE_STARTS = 36, /* 36, 37 GPObStartB0-1 */
    ORBULON_MAIN_SMOKE_SINKS = 38, /* 38-40 GPObDown0-2 */
    ORBULON_MAIN_SMOKE_ORANGE = 41, /* 41-48 GPObSmokeRB0-7, for the boss */
    ORBULON_MAIN_SMOKE_ORANGE_STARTS = 49 /* 49, 50 GPObStartRB0-1 */
};
#define ORBULON_MAIN_SCREENS 51
/* OrbulonStage.subScreens: the top screen. */
enum OrbulonSubScreen {
    ORBULON_SUB_SKY = 0,           /* 0-2 as ORBULON_MAIN_SKY */
    ORBULON_SUB_SMOKE = 3,         /* 3-10 GPObSmokeT0-7 */
    ORBULON_SUB_SMOKE_RISES = 11,  /* GPObSmokeUpT9 */
    ORBULON_SUB_SPEED = 12,        /* 12-16 GPObSpeedT0-4; red 17-21, violet 22-26 */
    ORBULON_SUB_SMOKE_STARTS = 27, /* 27, 28 GPObStartT0-1 */
    ORBULON_SUB_SMOKE_ORANGE = 29, /* 29-36 GPObSmokeRT0-7 */
    ORBULON_SUB_SMOKE_ORANGE_STARTS = 37 /* 37, 38 GPObStartRT0-1 */
};
#define ORBULON_SUB_SCREENS 39
#define ORBULON_SPEED_STEPS 5
/* The smoke parts in front of the microgame (GPObOB, GPObOT); the first
 * pictures, where the sky still shows, also exist with a red (OR) and a
 * violet sky (OP). */
#define ORBULON_MAIN_OPEN_STEPS 8
#define ORBULON_SUB_OPEN_STEPS 9
#define ORBULON_MAIN_OPEN_SKY_STEPS 2
#define ORBULON_SUB_OPEN_SKY_STEPS 8
/* OrbulonStage.demoScreens: the broadcast before the first session.
 * gOrbulonDemoImages gives the characters of each in demoImages. */
enum OrbulonDemoScreen {
    ORBULON_DEMO_MOUNTAINS = 0,    /* GPObDemoB */
    ORBULON_DEMO_SKY = 1,          /* GPObDemoT */
    ORBULON_DEMO_LOGO = 2,         /* GPObDemoLogo "DIAMOND NEWS" */
    ORBULON_DEMO_WALL = 3,         /* GPObDemoWall the launch pad */
    ORBULON_DEMO_FACE = 4,         /* 4-11 GPObFaceB0-7 Orbulon on the rocket's nose, close up */
    ORBULON_DEMO_FACE_SKY = 12     /* GPObFaceT */
};
#define ORBULON_DEMO_SCREENS 13
#define ORBULON_DEMO_IMAGES 7      /* .NCGR files */

/* A step of the background animations: up to tick `end`, show these
 * pictures; ORBULON_NO_PICTURE hides the layer. The intro's table
 * (gOrbulonIntroScenery) uses enum OrbulonDemoScreen. */
typedef struct OrbulonStep {
    int end;
    int mainBg1;                   /* enum OrbulonMainScreen */
    int mainBg2;
    int subBg1;                    /* enum OrbulonSubScreen */
    int subBg2;
} OrbulonStep;

/* OrbulonStage.sky, the level (at most 2). */
enum OrbulonSky {
    ORBULON_SKY_BLUE = 0,
    ORBULON_SKY_RED = 1,
    ORBULON_SKY_VIOLET = 2
};

/* ---- Cell animations -------------------------------------------------------- */
/* OrbulonStage.demoSprites (GPObDemoO.NCER/.NANR): the broadcast. */
enum OrbulonDemoAnimation {
    ORBULON_DEMO_NONE = 0,
    ORBULON_DEMO_LIVE = 1,         /* "LIVE" */
    /* The rocket in flight, as tall as the screen; as in enum
     * OrbulonRocketPose: */
    ORBULON_DEMO_ROCKET_STRETCHED = 2,
    ORBULON_DEMO_ROCKET_SETTLES = 3,
    ORBULON_DEMO_ROCKET_STANDS = 4,
    ORBULON_DEMO_CLOUD = 5,        /* a thunder cloud */
    ORBULON_DEMO_CLOUD_LIGHTNING = 6,
    ORBULON_DEMO_CLOUD_DONE = 7,
    ORBULON_DEMO_SMOKE = 8,
    /* The small pink pig-shaped ship Orbulon comes in, probably the
     * Oinker: flying, struck by the lightning, then still. */
    ORBULON_DEMO_OINKER = 9,
    ORBULON_DEMO_OINKER_STRUCK = 10,
    ORBULON_DEMO_OINKER_STILL = 11,
    ORBULON_DEMO_BAND = 12,        /* the dark band behind the subtitles */
    ORBULON_DEMO_REPORTER = 13,    /* a dog with a headset */
    ORBULON_DEMO_REPORTER_MOUTH = 14,
    ORBULON_DEMO_REPORTER_TALKS = 15,
    ORBULON_DEMO_PUFF = 16,
    ORBULON_DEMO_ROCKET = 17,      /* 17-19 the rocket on the pad: empty, hit by Orbulon, with him */
    ORBULON_DEMO_ROCKET_HIT = 18,
    ORBULON_DEMO_ROCKET_MANNED = 19,
    ORBULON_DEMO_LIFTOFF = 20,     /* fire and smoke */
    ORBULON_DEMO_ORBULON = 21      /* Orbulon, tiny */
};
/* OrbulonStage.mainSprites: the bottom screen during a session. 1-11 are
 * the same pictures as OrbulonSubAnimation 1-11. */
enum OrbulonMainAnimation {
    ORBULON_MAIN_NONE = 0,
    ORBULON_MAIN_CAPTION_SPEED_UP = 12, /* "SpeedUp" */
    ORBULON_MAIN_CAPTION_ONE_UP = 13,   /* "1-Up" */
    ORBULON_MAIN_CAPTION_BOSS = 14,     /* "BossStage" */
    ORBULON_MAIN_CAPTION_GAME_OVER = 15, /* "GameOver" */
    ORBULON_MAIN_BOOSTER = 16,     /* the tail of a small yellow rocket */
    ORBULON_MAIN_BOOSTER_IGNITES = 17,
    ORBULON_MAIN_NEWS_FLASH = 18   /* a ticker, "News Flash!" */
};
/* OrbulonStage.subSprites: the top screen. */
enum OrbulonSubAnimation {
    ORBULON_SUB_NONE = 0,
    /* 1-4 the four stages of the rocket, from the bottom: blue, orange,
     * green, pink (with Orbulon). */
    ORBULON_PART_BLUE = 1,
    ORBULON_PART_ORANGE = 2,
    ORBULON_PART_GREEN = 3,
    ORBULON_PART_PINK = 4,
    ORBULON_ROCKET_STRETCHED = 5,  /* as ORBULON_DEMO_ROCKET_STRETCHED */
    ORBULON_ROCKET_SETTLES = 6,
    ORBULON_ROCKET_STANDS = 7,
    ORBULON_PART_PINK_FALLS = 8,   /* Orbulon looks up, game over */
    ORBULON_BOOSTER_FLIES = 9,     /* a small yellow rocket on a star */
    ORBULON_FLAME = 10,
    ORBULON_FLAME_LONG = 11,
    ORBULON_SUB_LIVE = 12,         /* "LIVE" */
    ORBULON_SUB_DIGIT_0 = 13,      /* 13-22 the digits 0-9 */
    ORBULON_SUB_METRES = 23,       /* "m" */
    ORBULON_SUB_SMOKE_PUFF = 24,   /* where a stage breaks off */
    ORBULON_SUB_ROCKET_4 = 25,     /* 25-33 the poses with four stages */
    ORBULON_SUB_ROCKET_3 = 34,     /* 34-43 with three */
    ORBULON_SUB_ROCKET_2 = 44,     /* 44-53 with two */
    ORBULON_SUB_ROCKET_1 = 54,     /* 54-62 with one, from pose 1 on */
    ORBULON_SUB_BURST = 63         /* a yellow star, where a stage docks */
};
/* The poses of the rocket, relative to ORBULON_SUB_ROCKET_*
 * (GetOrbulonRocketAnimation). */
enum OrbulonRocketPose {
    ORBULON_POSE_STANDS = 0,
    ORBULON_POSE_SQUASHED = 1,
    ORBULON_POSE_LOSES_STAGE = 2,  /* drawn without its lowest stage */
    ORBULON_POSE_STRETCHES = 3,
    ORBULON_POSE_CROUCHES = 4,     /* before it speeds up */
    ORBULON_POSE_SETTLES = 5,
    ORBULON_POSE_RISES = 6,        /* pulled up, Orbulon's head high */
    ORBULON_POSE_CRIES = 7,        /* one stage less, tears flying */
    ORBULON_POSE_SWAYS = 8,        /* from side to side, before the boss */
    ORBULON_POSE_GAINS_STAGE = 9   /* a stage docks from below */
};
/* OrbulonStage.newsSprites: the news flash of a finished level. */
enum OrbulonNewsAnimation {
    ORBULON_NEWS_NONE = 0,
    ORBULON_NEWS_TITLE = 1,        /* "News Flash!" */
    ORBULON_NEWS_HAPPENING = 2,    /* "Something's...happening!" */
    ORBULON_NEWS_WHAT = 3,         /* "What...is that?" */
    ORBULON_NEWS_ALIEN = 4,        /* "It appears...alien!" */
    ORBULON_NEWS_BAFFLED = 5,      /* "Scientists are baffled!" */
    ORBULON_NEWS_BAND = 6,         /* the dark band behind the line */
    ORBULON_NEWS_PROFESSOR = 7,    /* a dog with a pointer */
    ORBULON_NEWS_PROFESSOR_POINTS = 8,
    ORBULON_NEWS_PICTURE = 9,      /* his picture: the rocket */
    ORBULON_NEWS_PICTURE_ORBULON = 10,  /* Orbulon on its nose */
    ORBULON_NEWS_PICTURE_HEAT = 11,     /* as a heat image */
    ORBULON_NEWS_PICTURE_HAND = 12      /* a map and a footprint */
};

/* The subtitles of the broadcast: message bank 0x38, "Here we go...",
 * "Prepare...", "for liftoff!", "3...", "2...", "1...", "Blastoff!". */
#define ORBULON_MESSAGES 0x38
#define ORBULON_SUBTITLE(n) (ORBULON_MESSAGES << 16 | (n))

/* OrbulonStage.introPhase. */
enum OrbulonIntroPhase {
    ORBULON_INTRO_LOGO = 0,        /* the Diamond News logo slides in and out */
    ORBULON_INTRO_PAD = 1,         /* the reporter; Orbulon falls into the rocket */
    ORBULON_INTRO_FACE = 2,        /* Orbulon close up */
    ORBULON_INTRO_LIFTOFF = 3,
    ORBULON_INTRO_FLIGHT = 4       /* the stage of the session */
};
/* OrbulonStage.levelUpPhase. */
enum OrbulonLevelUpPhase {
    ORBULON_LEVEL_UP_TICKER = 0,   /* the ticker slides in over the flight */
    ORBULON_LEVEL_UP_NEWS = 1,
    ORBULON_LEVEL_UP_BACK = 2      /* the flight again, in the next sky */
};

/* ---- Sounds --------------------------------------------------------------- */
/* Sequences played on MicrogamePlay.music; named after the hook. */
enum OrbulonMusic {
    ORBULON_MUSIC_INTRO = 0x1F9,
    ORBULON_MUSIC_SESSION = 0x1FA,
    ORBULON_MUSIC_ROUND = 0x1FB,
    ORBULON_MUSIC_WON = 0x1FC,
    ORBULON_MUSIC_LOST = 0x1FD,
    ORBULON_MUSIC_GAME_OVER = 0x1FE,
    ORBULON_MUSIC_SCORE = 0x1FF,
    ORBULON_MUSIC_SPEED_UP = 0x200,
    ORBULON_MUSIC_BOSS = 0x201,
    ORBULON_MUSIC_LEVEL_UP = 0x202,
    ORBULON_MUSIC_NEWS = 0x203,
    ORBULON_MUSIC_LEVEL_UP_END = 0x204
};
/* Effects played on OrbulonStage.sound; named after the moment. */
enum OrbulonSound {
    ORBULON_SOUND_ORBULON_POPS_OUT = 0x128,
    ORBULON_SOUND_ORBULON_FALLS = 0x129,
    ORBULON_SOUND_ORBULON_LANDS = 0x12A,
    ORBULON_SOUND_FACE = 0x12B,
    ORBULON_SOUND_STAGE_FALLS = 0x12C,
    ORBULON_SOUND_NEWS = 0x12F,
    ORBULON_SOUND_LIGHTNING = 0x243,
    ORBULON_SOUND_LIFTOFF = 0x244,
    ORBULON_SOUND_SESSION = 0x245,
    ORBULON_SOUND_ROUND = 0x246,
    ORBULON_SOUND_WON = 0x247,
    ORBULON_SOUND_SPEED_UP = 0x248,
    ORBULON_SOUND_BOSS = 0x249
};

/* ---- Scrolling -------------------------------------------------------------- */
/* Positions and scrolling are 20.12 pixels. */
#define ORBULON_PIXELS(n) ((n) << 12)
/* The sky pictures are 512 pixels high and repeat. */
#define ORBULON_SKY_HEIGHT 512
/* A sprite pair that crosses both screens: its top half is on the top
 * screen at y, its bottom half on the bottom screen this much higher up. */
#define ORBULON_SCREEN_STEP 256

/* ---- The stage ------------------------------------------------------------- */
typedef struct OrbulonStage {
    MicrogamePlay play;
    /* Sprite sets: a cell bank and an animation bank (STAGE_USE_SPRITES). */
    PlaySpriteSet demoSprites;                     /* 0x422EC enum OrbulonDemoAnimation */
    PlaySpriteSet mainSprites;                     /* 0x422FC enum OrbulonMainAnimation */
    PlaySpriteSet subSprites;                      /* 0x4230C enum OrbulonSubAnimation */
    PlaySpriteSet newsSprites;                     /* 0x4231C enum OrbulonNewsAnimation */
    CanvasSurface blankTile;                       /* 0x4232C one empty tile, to clear a BG */
    BgLayer mainScreens[ORBULON_MAIN_SCREENS];     /* 0x42354 enum OrbulonMainScreen */
    BgLayer subScreens[ORBULON_SUB_SCREENS];       /* 0x42750 enum OrbulonSubScreen */
    BgLayer mainOpen[ORBULON_MAIN_OPEN_STEPS];     /* 0x42A5C the smoke parts */
    BgLayer subOpen[ORBULON_SUB_OPEN_STEPS];       /* 0x42AFC */
    BgLayer mainOpenRed[ORBULON_MAIN_OPEN_SKY_STEPS];    /* 0x42BB0 with a red sky */
    BgLayer subOpenRed[ORBULON_SUB_OPEN_SKY_STEPS];      /* 0x42BD8 */
    BgLayer mainOpenViolet[ORBULON_MAIN_OPEN_SKY_STEPS]; /* 0x42C78 with a violet one */
    BgLayer subOpenViolet[ORBULON_SUB_OPEN_SKY_STEPS];   /* 0x42CA0 */
    BgLayer newsMainScreen;                        /* 0x42D40 GPObCMB the news studio */
    BgLayer newsSubScreen;                         /* 0x42D54 GPObCMT "News Flash!" */
    /* The top screen. */
    SceneSprite heightDigits[STAGE_SCORE_DIGITS];  /* 0x42D68 the score, hundreds first */
    SceneSprite rocket;                            /* 0x431B8 */
    /* 0x43328 a stage of the rocket that falls off or comes up from below,
     * [0] on the top and [1] on the bottom screen. */
    SceneSprite loosePart[2];
    SceneSprite live;                              /* 0x43608 "LIVE" */
    SceneSprite metres;                            /* 0x43778 "m" behind the height */
    /* 0x438E8 the two small rockets that overtake after a won game: [0]
     * left and [1] right on the top screen, [2] and [3] on the bottom. */
    SceneSprite boosters[4];
    SceneSprite smokePuff;                         /* 0x43EA8 */
    SceneSprite burst;                             /* 0x44018 */
    SceneSprite flames[2];                         /* 0x44188 [0] bottom, [1] top screen */
    SceneSprite caption;                           /* 0x44468 "SpeedUp" and the others */
    SceneSprite ticker;                            /* 0x445D8 "News Flash!" */
    /* 0x44748 how far the sky has scrolled by; an update moves it from
     * skyScrollFrom to skyScrollTo. */
    int skyScroll;
    int skyScrollFrom;
    int skyScrollTo;                               /* 0x44750 */
    int loosePartY;                                /* 0x44754 */
    int boosterY;                                  /* 0x44758 */
    int sky;                                       /* 0x4475C enum OrbulonSky */
    int shownMainBg2;                              /* 0x44760 the sky pictures shown now, or */
    int shownSubBg2;                               /* 0x44764 ORBULON_NO_PICTURE */
    /* The broadcast before the first session. */
    CanvasSurface demoImages[ORBULON_DEMO_IMAGES]; /* 0x44768 */
    BgLayer logoScreen;                            /* 0x44880 GPObDemoLogo, as it slides */
    BgLayer demoScreens[ORBULON_DEMO_SCREENS];     /* 0x44894 enum OrbulonDemoScreen */
    SceneSprite demoLive;                          /* 0x44998 "LIVE" */
    SceneSprite demoCloud;                         /* 0x44B08 */
    SceneSprite reporter;                          /* 0x44C78 */
    SceneSprite subtitleBand;                      /* 0x44DE8 */
    SceneSprite demoRocket[2];                     /* 0x44F58 [0] bottom, [1] top screen */
    SceneSprite oinker;                            /* 0x45238 Orbulon's ship, top screen */
    SceneSprite demoSmoke;                         /* 0x453A8 */
    SceneSprite demoOrbulon[2];                    /* 0x45518 [0] bottom, [1] top screen */
    SceneSprite liftoff;                           /* 0x457F8 */
    SceneSprite demoPuff;                          /* 0x45968 */
    PlayLabel subtitle;                            /* 0x45AD8 */
    int introPhase;                                /* 0x45BB4 enum OrbulonIntroPhase */
    int subtitleStep;                              /* 0x45BB8 0-10 */
    int logoX;                                     /* 0x45BBC how far the logo has slid */
    /* 0x45BC0 set while the intro has already loaded the sprite characters
     * and the palette of the session; PrepareSession then skips them. */
    unsigned char tilesLoaded;
    unsigned char paletteLoaded;
    unsigned char pad45BC2[2];
    /* The news flash. */
    int levelUpPhase;                              /* 0x45BC4 enum OrbulonLevelUpPhase */
    unsigned char newsTouched;                     /* 0x45BC8 the professor points at the next picture */
    unsigned char pad45BC9[3];
    SceneSprite newsTitle;                         /* 0x45BCC */
    SceneSprite newsLine;                          /* 0x45D3C */
    SceneSprite newsBand;                          /* 0x45EAC */
    SceneSprite professor;                         /* 0x4601C */
    SceneSprite newsPicture;                       /* 0x4618C */
    unsigned char sound[PLAY_SOUND_SIZE];          /* 0x462FC the stage's own effects */
    /* Effects that have played: */
    unsigned char lightningPlayed;                 /* 0x46304 */
    unsigned char faceSoundPlayed;                 /* 0x46305 */
    unsigned char faceSound2Played;                /* 0x46306 */
    unsigned char fallSoundPlayed;                 /* 0x46307 ORBULON_SOUND_STAGE_FALLS */
    void *virtualBase;                             /* 0x46308 the vtable of the virtual base */
} OrbulonStage;
STAGE_FIELD(OrbulonStage, demoSprites, 0x422EC);
STAGE_FIELD(OrbulonStage, newsSprites, 0x4231C);
STAGE_FIELD(OrbulonStage, blankTile, 0x4232C);
STAGE_FIELD(OrbulonStage, mainScreens, 0x42354);
STAGE_FIELD(OrbulonStage, subScreens, 0x42750);
STAGE_FIELD(OrbulonStage, mainOpen, 0x42A5C);
STAGE_FIELD(OrbulonStage, subOpen, 0x42AFC);
STAGE_FIELD(OrbulonStage, mainOpenRed, 0x42BB0);
STAGE_FIELD(OrbulonStage, subOpenRed, 0x42BD8);
STAGE_FIELD(OrbulonStage, mainOpenViolet, 0x42C78);
STAGE_FIELD(OrbulonStage, subOpenViolet, 0x42CA0);
STAGE_FIELD(OrbulonStage, newsMainScreen, 0x42D40);
STAGE_FIELD(OrbulonStage, newsSubScreen, 0x42D54);
STAGE_FIELD(OrbulonStage, heightDigits, 0x42D68);
STAGE_FIELD(OrbulonStage, rocket, 0x431B8);
STAGE_FIELD(OrbulonStage, loosePart, 0x43328);
STAGE_FIELD(OrbulonStage, live, 0x43608);
STAGE_FIELD(OrbulonStage, metres, 0x43778);
STAGE_FIELD(OrbulonStage, boosters, 0x438E8);
STAGE_FIELD(OrbulonStage, smokePuff, 0x43EA8);
STAGE_FIELD(OrbulonStage, burst, 0x44018);
STAGE_FIELD(OrbulonStage, flames, 0x44188);
STAGE_FIELD(OrbulonStage, caption, 0x44468);
STAGE_FIELD(OrbulonStage, ticker, 0x445D8);
STAGE_FIELD(OrbulonStage, skyScroll, 0x44748);
STAGE_FIELD(OrbulonStage, loosePartY, 0x44754);
STAGE_FIELD(OrbulonStage, boosterY, 0x44758);
STAGE_FIELD(OrbulonStage, sky, 0x4475C);
STAGE_FIELD(OrbulonStage, shownMainBg2, 0x44760);
STAGE_FIELD(OrbulonStage, demoImages, 0x44768);
STAGE_FIELD(OrbulonStage, logoScreen, 0x44880);
STAGE_FIELD(OrbulonStage, demoScreens, 0x44894);
STAGE_FIELD(OrbulonStage, demoLive, 0x44998);
STAGE_FIELD(OrbulonStage, reporter, 0x44C78);
STAGE_FIELD(OrbulonStage, demoRocket, 0x44F58);
STAGE_FIELD(OrbulonStage, oinker, 0x45238);
STAGE_FIELD(OrbulonStage, demoOrbulon, 0x45518);
STAGE_FIELD(OrbulonStage, liftoff, 0x457F8);
STAGE_FIELD(OrbulonStage, subtitle, 0x45AD8);
STAGE_FIELD(OrbulonStage, introPhase, 0x45BB4);
STAGE_FIELD(OrbulonStage, tilesLoaded, 0x45BC0);
STAGE_FIELD(OrbulonStage, levelUpPhase, 0x45BC4);
STAGE_FIELD(OrbulonStage, newsTouched, 0x45BC8);
STAGE_FIELD(OrbulonStage, newsTitle, 0x45BCC);
STAGE_FIELD(OrbulonStage, newsPicture, 0x4618C);
STAGE_FIELD(OrbulonStage, sound, 0x462FC);
STAGE_FIELD(OrbulonStage, fallSoundPlayed, 0x46307);
STAGE_FIELD(OrbulonStage, virtualBase, 0x46308);

/* ---- Tables (data of ov024; the names are proposals) ----------------------- */
/* Background animations. */
#define gOrbulonSmokeSinks target_021ef958       /* 4 steps; won, lost, speed up */
#define gOrbulonWonLifeScenery target_021efc28   /* 14 */
#define gOrbulonBossScenery target_021f0204      /* 32 */
#define gOrbulonRoundScenery target_021efb10     /* 14 */
#define gOrbulonSessionScenery target_021efe58   /* 15 */
#define gOrbulonIntroScenery target_021efd40     /* demo screens; 14 */
#define gOrbulonLevelUpScenery target_021eff84   /* 16 */
#define gOrbulonLevelUpEndScenery target_021f00c4 /* 16 */
#define ORBULON_SINK_STEPS 4
#define ORBULON_WON_LIFE_STEPS 14
#define ORBULON_BOSS_STEPS 32
#define ORBULON_ROUND_STEPS 14
#define ORBULON_SESSION_STEPS 15
#define ORBULON_INTRO_STEPS 14
#define ORBULON_LEVEL_UP_STEPS 16
/* The characters of each picture: an index into gOrbulonCharacters, the
 * packed NCGR files in the overlay. */
#define gOrbulonMainCharacters target_021efa44
#define gOrbulonSubCharacters target_021ef9a8
#define gOrbulonCharacters target_021f111c
#define gOrbulonMainOpenCharacters target_021f0500 /* the files themselves */
#define gOrbulonSubOpenCharacters target_021f0560
/* The index into demoImages of each demo screen. */
#define gOrbulonDemoImages target_021ef924
/* The first pose with each number of lives (pose 0); -1 for one life. */
#define gOrbulonRocketAnimations target_021ef8f8
/* The stage that falls off or docks with each number of lives left. */
#define gOrbulonLoosePartMain target_021ef900
#define gOrbulonLoosePartSub target_021ef908
/* File names. */
#define gOrbulonFolder target_021f17a8           /* "Menu/GPOb" */
#define gOrbulonDemoImageFiles target_021f04c4
#define gOrbulonMainScreenFiles target_021f12c8
#define gOrbulonSubScreenFiles target_021f122c
#define gOrbulonMainOpenFiles target_021f0520
#define gOrbulonSubOpenFiles target_021f0584
#define gOrbulonMainOpenRedFiles target_021f04a8
#define gOrbulonSubOpenRedFiles target_021f0540
#define gOrbulonMainOpenVioletFiles target_021f04b0
#define gOrbulonSubOpenVioletFiles target_021f04e0
#define gOrbulonDemoScreenFiles target_021f05d0
#define gOrbulonNewsMainFile target_021f17b4     /* "GPObCMB.NSCR" */
#define gOrbulonNewsSubFile target_021f17c4      /* "GPObCMT.NSCR" */
#define gOrbulonLogoFile target_021f17d4         /* "GPObDemoLogo.NSCR" */
#define gOrbulonDemoCellsFile target_021f17e8    /* "GPObDemoO.NCER" */
#define gOrbulonDemoAnimationsFile target_021f17f8 /* "GPObDemoO.NANR" */
#define gOrbulonDemoPaletteFile target_021f1808  /* "GPObODemoO.NCLR" */
#define gOrbulonWallTilesFile target_021f1818    /* "GPObWallBB.NCGR" */
#define gOrbulonMountainTilesFile target_021f1828 /* "GPObDemoBB.NCGR" */
#define gOrbulonLogoTilesFile target_021f1838    /* "GPObDemoLogo.NCGR" */
#define gOrbulonSkyTilesFile target_021f184c     /* "GPObDemoTB.NCGR" */
#define gOrbulonDemoTilesFile target_021f185c    /* "GPObODemo.NCGR" */
#define gOrbulonWallScreenFile target_021f186c   /* "GPObDemoWall.NSCR" */
#define gOrbulonMountainScreenFile target_021f1880 /* "GPObDemoB.NSCR" */
#define gOrbulonSkyScreenFile target_021f1890    /* "GPObDemoT.NSCR" */
/* Files in the overlay. */
#define gOrbulonMainCells target_0221a378        /* NCER and NANR of the sprite sets */
#define gOrbulonMainAnimations target_0221a810
#define gOrbulonSubCells target_0221abb4
#define gOrbulonSubAnimations target_0221bd2c
#define gOrbulonNewsCells target_0221fcd4
#define gOrbulonNewsAnimations target_0222018c
#define gOrbulonBgPalette target_021f18a0        /* NCLR */
#define gOrbulonSpritePalettes target_021f04b8   /* NCLR files, by enum OrbulonSky */
#define gOrbulonMainSpriteTiles target_021f2df0  /* NCGR */
#define gOrbulonSubSpriteTiles target_021fef20
#define gOrbulonNewsPalette target_0221c9f0
#define gOrbulonNewsSpriteTiles target_0221d488  /* packed NCGR */
#define gOrbulonNewsMainTiles target_0221cb38
#define gOrbulonNewsSubTiles target_0221cf0c
#ifdef __cplusplus
extern "C" {
#endif
extern OrbulonStep gOrbulonSmokeSinks[], gOrbulonWonLifeScenery[], gOrbulonBossScenery[],
    gOrbulonRoundScenery[], gOrbulonSessionScenery[], gOrbulonIntroScenery[],
    gOrbulonLevelUpScenery[], gOrbulonLevelUpEndScenery[];
extern const int gOrbulonMainCharacters[], gOrbulonSubCharacters[], gOrbulonDemoImages[];
extern const void *gOrbulonCharacters[], *gOrbulonMainOpenCharacters[],
    *gOrbulonSubOpenCharacters[], *gOrbulonSpritePalettes[];
extern short gOrbulonRocketAnimations[], gOrbulonLoosePartMain[], gOrbulonLoosePartSub[];
extern const char *gOrbulonDemoImageFiles[], *gOrbulonMainScreenFiles[],
    *gOrbulonSubScreenFiles[], *gOrbulonMainOpenFiles[], *gOrbulonSubOpenFiles[],
    *gOrbulonMainOpenRedFiles[], *gOrbulonSubOpenRedFiles[], *gOrbulonMainOpenVioletFiles[],
    *gOrbulonSubOpenVioletFiles[], *gOrbulonDemoScreenFiles[];
extern char gOrbulonFolder[], gOrbulonNewsMainFile[], gOrbulonNewsSubFile[], gOrbulonLogoFile[],
    gOrbulonDemoCellsFile[], gOrbulonDemoAnimationsFile[], gOrbulonDemoPaletteFile[],
    gOrbulonWallTilesFile[], gOrbulonMountainTilesFile[], gOrbulonLogoTilesFile[],
    gOrbulonSkyTilesFile[], gOrbulonDemoTilesFile[], gOrbulonWallScreenFile[],
    gOrbulonMountainScreenFile[], gOrbulonSkyScreenFile[];
extern unsigned char gOrbulonMainCells[], gOrbulonMainAnimations[], gOrbulonSubCells[],
    gOrbulonSubAnimations[], gOrbulonNewsCells[], gOrbulonNewsAnimations[], gOrbulonBgPalette[],
    gOrbulonMainSpriteTiles[], gOrbulonSubSpriteTiles[], gOrbulonNewsPalette[],
    gOrbulonNewsSpriteTiles[], gOrbulonNewsMainTiles[], gOrbulonNewsSubTiles[];
#ifndef STAGE_OWN_PROTOTYPES
/* Helpers of ov024. The first four show a picture on one layer, or hide
 * the layer for ORBULON_NO_PICTURE. */
void target_021ef100(OrbulonStage *, int picture);  /* SetOrbulonMainBg1: main BG1 */
void target_021ef200(OrbulonStage *, int picture);  /* SetOrbulonMainBg2: main BG2 */
void target_021ef180(OrbulonStage *, int picture);  /* SetOrbulonSubBg1: sub BG1 */
void target_021ef2e0(OrbulonStage *, int picture);  /* SetOrbulonSubBg2: sub BG2 */
void target_021ef5f8(OrbulonStage *, int scroll);   /* ScrollOrbulonSky */
int target_021ef6ec(OrbulonStage *, int lives, int pose); /* GetOrbulonRocketAnimation */
void target_021ef674(OrbulonStage *, int visible);  /* ShowOrbulonOverlay: "LIVE", the height */
void target_021eef68(OrbulonStage *, int score);    /* SetOrbulonHeight: the height */
void target_021ef748(OrbulonStage *, int y);        /* SetOrbulonLoosePartY: loosePart */
void target_021ef77c(OrbulonStage *, int y);        /* SetOrbulonBoosterY: boosters */
void target_021ef7e8(OrbulonStage *, int main, int sub); /* SetOrbulonBoosterAnimations: boosters */
void target_021eed68(OrbulonStage *);               /* ReleaseOrbulonBroadcast: the intro */
#endif
#ifdef __cplusplus
}
#endif

#endif
