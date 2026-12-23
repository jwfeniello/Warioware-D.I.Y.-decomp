/* Ashley's stage (ov023, class CGPAs): the play scene between microgames
 * as a "Magical Witch Ashley" cartoon on an old television. Field notes:
 * docs/microgame_engine.md, "The play scene (ov020)"; the graphics are in
 * E/Menu/GPAs of the ROM and, packed, in the overlay's own data.
 *
 * During a session Ashley stands in a moonlit forest with Red, her imp,
 * beside her; the score and the lives (spell books) are on the top screen.
 * A won game turns the grey film into colour; a lost one inverts it, burns
 * a book and may leave Ashley with a pumpkin or a cat for a head. After the
 * boss game she tries on masks in "Ashley's Mask Boutique".
 *
 * AshleyStage is MicrogamePlay and the members the subclass adds.
 * STAGE_FIELD checks the offsets. C and C++ compatible. */
#ifndef WWDIY_ASHLEY_STAGE_H
#define WWDIY_ASHLEY_STAGE_H
#include "wwdiy/stage_scene.h"

/* ---- Pictures --------------------------------------------------------------
 * Full-screen backgrounds, loaded as tilemaps (.NSCR) by AshleyStage_SetUp.
 * A picture's index also finds its palette and characters (AshleyPicture). */
#define ASHLEY_NO_PICTURE (-1)
/* AshleyStage.mainScreens: the bottom screen. */
enum AshleyMainScreen {
    ASHLEY_MAIN_FOREST = 0,        /* 0-5 GPAsIB01-06 the grey forest, film grain moving */
    ASHLEY_MAIN_FOREST_WON = 6,    /* 6-9 GPAsSB01-04 the same in colour */
    ASHLEY_MAIN_FOREST_LOST = 10,  /* 10 GPAsFB inverted; 11, 12 GPAsFMB01-02 halfway */
    ASHLEY_MAIN_OPEN = 13,         /* 13-16 GPAsOB01-04 the stage on a television; Ashley's
                                    *       silhouette grows until it covers the screen */
    ASHLEY_MAIN_WIPE = 17,         /* 17-23 GPAsGB01-07 a band that widens */
    ASHLEY_MAIN_FOREST_MIXED = 24, /* GPAsMB01 between grey and colour */
    /* From 25 on Ashley alone, for BG1 over the forest: */
    ASHLEY_MAIN_ASHLEY = 25,       /* 25-30 GPAsIAs01-06 standing, her hair swaying */
    ASHLEY_MAIN_ASHLEY_WON = 31,   /* 31-40 GPAsSAs01-10 she turns into colour */
    ASHLEY_MAIN_ASHLEY_LOST = 41   /* 41-52 GPAsFAs01-12; AshleyStage.ashleyHead covers her
                                    *       head in 43-49 */
};
#define ASHLEY_MAIN_SCREENS 53
/* AshleyStage.subScreens: the top screen. */
enum AshleySubScreen {
    ASHLEY_SUB_MOON = 0,           /* 0-5 GPAsIT01-06 the grey moon */
    ASHLEY_SUB_MOON_WON = 6,       /* 6-9 GPAsST01-04 in colour */
    ASHLEY_SUB_MOON_LOST = 10,     /* 10 GPAsFT inverted; 11, 12 GPAsFMT01-02 halfway */
    ASHLEY_SUB_OPEN = 13,          /* 13-18 GPAsOT01-06 as ASHLEY_MAIN_OPEN */
    ASHLEY_SUB_WIPE = 19,          /* 19-33 GPAsGT01-15 */
    ASHLEY_SUB_MOON_MIXED = 34     /* GPAsMT01 */
};
#define ASHLEY_SUB_SCREENS 35
/* AshleyStage.mainDemoScreens: the intro, on the bottom screen. */
enum AshleyMainDemoScreen {
    ASHLEY_MAIN_DEMO_LEADER = 0,   /* 0-8 GPAsDemo01B01-09 the turning clock of a film leader */
    ASHLEY_MAIN_DEMO_MANSION = 9,  /* GPAsDemo02B01 the mansion, 64 tiles wide */
    ASHLEY_MAIN_DEMO_PATH = 10,    /* 10, 11 GPAsDemo03B, 03B01 the path in the forest */
    ASHLEY_MAIN_DEMO_CLOSE = 12,   /* GPAsDemo04B trees close up; 13 GPAsDemo05B in colour */
    ASHLEY_MAIN_DEMO_NOISE = 14    /* 14-21 GPAsNoB01-08 scratches on the film */
};
#define ASHLEY_MAIN_DEMO_SCREENS 22
/* AshleyStage.subDemoScreens: the intro, on the top screen. */
enum AshleySubDemoScreen {
    ASHLEY_SUB_DEMO_LEADER = 0,    /* 0-4 GPAsDemo01T01-05 */
    ASHLEY_SUB_DEMO_TITLE = 5,     /* GPAsDemo02T01 "Magical Witch Ashley" on the moon */
    ASHLEY_SUB_DEMO_PATH = 6,      /* 6, 7 GPAsDemo03T, 03T01 */
    ASHLEY_SUB_DEMO_CLOSE = 8,     /* GPAsDemo04T; 9 GPAsDemo05T in colour */
    ASHLEY_SUB_DEMO_NOISE = 10     /* 10-17 GPAsNoT01-08 */
};
#define ASHLEY_SUB_DEMO_SCREENS 18
/* The .NCGR files of the intro pictures (gAshleyDemoImageFiles). */
#define ASHLEY_DEMO_IMAGES 36
/* AshleyStage.boutiqueScreens: "Ashley's Mask Boutique". */
enum AshleyBoutiqueScreen {
    ASHLEY_BOUTIQUE_ASHLEY = 0,    /* GPAsCmAsh Ashley's face, main BG1 */
    ASHLEY_BOUTIQUE_SHELVES = 1,   /* GPAsCmB walls of masks, main BG2 */
    ASHLEY_BOUTIQUE_SIGN = 2,      /* GPAsCmTitle "Ashley's Mask Boutique", sub BG1 */
    ASHLEY_BOUTIQUE_CURTAIN = 3    /* GPAsCmT sub BG2 */
};
#define ASHLEY_BOUTIQUE_SCREENS 4

/* Which palette and which characters a picture uses: indexes into
 * gAshleyPalettes and gAshleyCharacters (files in the overlay), or into
 * gAshleyDemoPaletteFiles and AshleyStage.demoImages for the intro. */
typedef struct AshleyPicture {
    int palette;
    int characters;
} AshleyPicture;

/* A step of a background animation: up to tick `end`, show these pictures
 * on the bottom and on the top screen; ASHLEY_NO_PICTURE hides the layer. */
typedef struct AshleyStep {
    int end;
    int main;                      /* enum AshleyMainScreen or AshleyMainDemoScreen */
    int sub;                       /* enum AshleySubScreen or AshleySubDemoScreen */
} AshleyStep;

/* ---- Cell animations -------------------------------------------------------- */
/* AshleyStage.demoSprites (GPAsDemo.NCER/.NANR): the intro. */
enum AshleyDemoAnimation {
    ASHLEY_DEMO_NONE = 0,
    ASHLEY_DEMO_THREE = 1,         /* the countdown of the film leader */
    ASHLEY_DEMO_TWO = 2,
    ASHLEY_DEMO_ONE = 3,
    ASHLEY_DEMO_PORTRAIT = 4,      /* Ashley's face and Red */
    ASHLEY_DEMO_BLINK = 5,         /* her eyes, over the portrait */
    ASHLEY_DEMO_SMALL = 6,         /* both far away, from behind */
    /* Close up, Ashley's head on the top screen and her dress on the
     * bottom one, grey: */
    ASHLEY_DEMO_HEAD = 7,
    ASHLEY_DEMO_HEAD_BOWED = 8,
    ASHLEY_DEMO_DRESS = 9,
    ASHLEY_DEMO_DRESS_STEP = 10,
    ASHLEY_DEMO_RED = 11,
    ASHLEY_DEMO_RED_TALKS = 12,
    /* and in colour: */
    ASHLEY_DEMO_RED_COLOR = 13,
    ASHLEY_DEMO_EYE_COLOR = 14,
    ASHLEY_DEMO_HEAD_COLOR = 15,
    ASHLEY_DEMO_DRESS_COLOR = 16
};
/* AshleyStage.mainSprites: the bottom screen during a session. */
enum AshleyMainAnimation {
    ASHLEY_MAIN_NONE = 0,
    ASHLEY_MAIN_ONE_UP = 1,        /* "1-UP" */
    ASHLEY_MAIN_BOSS_STAGE = 2,    /* "BOSS STAGE" */
    ASHLEY_MAIN_SPEED_UP = 3,      /* "SPEED UP" */
    ASHLEY_MAIN_SPEED_UP_TRAIL = 4, /* 4-6 darker, for the copies that trail it */
    ASHLEY_MAIN_DOG = 7,           /* a white dog running */
    ASHLEY_MAIN_GAME_OVER = 8,     /* "GAME OVER" */
    ASHLEY_MAIN_RED = 9,           /* Red standing, in colour */
    ASHLEY_MAIN_RED_GREY = 10,
    ASHLEY_MAIN_RED_DANCE = 11,    /* Red waving his trident, in colour */
    ASHLEY_MAIN_RED_DANCE_GREY = 12,
    ASHLEY_MAIN_RED_PEEK = 13,     /* only his head and tail, grey */
    ASHLEY_MAIN_RED_SMIRK = 14,    /* in colour */
    /* Ashley's head after a lost game (enum AshleyCurse): */
    ASHLEY_MAIN_PUMPKIN_FAR = 15,
    ASHLEY_MAIN_PUMPKIN = 16,
    ASHLEY_MAIN_PUMPKIN_NARROW = 17,
    ASHLEY_MAIN_CAT_FAR = 18,
    ASHLEY_MAIN_CAT = 19,
    ASHLEY_MAIN_CAT_NARROW = 20,
    ASHLEY_MAIN_EYES = 21,         /* Ashley's eyes, game over */
    /* The film crew, ghosts with pumpkin heads: */
    ASHLEY_MAIN_DIRECTOR = 22,     /* with a cap and a megaphone */
    ASHLEY_MAIN_SOUND_MAN = 23,    /* with a microphone boom */
    ASHLEY_MAIN_CAMERA_MAN = 24,
    ASHLEY_MAIN_GHOST = 25,
    ASHLEY_MAIN_NAME_IN = 26,      /* "Ashley" lights up */
    ASHLEY_MAIN_NAME_OUT = 27      /* and goes dark */
};
/* AshleyStage.subSprites: the top screen, and the clapperboard. */
enum AshleySubAnimation {
    ASHLEY_SUB_NONE = 0,
    ASHLEY_SUB_DIGIT_0 = 1,        /* 1-10 the digits 0-9 */
    ASHLEY_SUB_BOOK = 11,          /* a life: a spell book */
    ASHLEY_SUB_BOOK_FLAPS = 12,    /* won: the books open and close */
    ASHLEY_SUB_BOOK_BURNS = 13,    /* lost: one goes up in a blue flame */
    ASHLEY_SUB_BOOK_POOF = 14,     /* a life won back: a puff of pink smoke */
    ASHLEY_SUB_BOOK_OPENS = 15,    /* and the new book */
    ASHLEY_SUB_STAR = 16,          /* a shooting star */
    ASHLEY_SUB_THE_END = 17        /* a ghost with a clapperboard, "THE END" */
};
/* AshleyStage.boutiqueSprites: the mask boutique. */
enum AshleyBoutiqueAnimation {
    ASHLEY_BOUTIQUE_NONE = 0,
    ASHLEY_BOUTIQUE_RED = 1,       /* Red holds up a "SALE" sign */
    ASHLEY_BOUTIQUE_RED_COWERS = 2,
    ASHLEY_BOUTIQUE_RED_LAUGHS = 3,
    ASHLEY_BOUTIQUE_RED_CRIES = 4,
    ASHLEY_BOUTIQUE_ARMS = 5,      /* Ashley's arms */
    ASHLEY_BOUTIQUE_ARMS_MOVE = 6, /* while a mask goes on */
    ASHLEY_BOUTIQUE_FACE_1 = 8,    /* her own face at the end, with another look */
    ASHLEY_BOUTIQUE_FACE_2 = 9,
    ASHLEY_BOUTIQUE_MASK_0 = 10,   /* 10-26 the 17 masks (enum AshleyMask) */
    ASHLEY_BOUTIQUE_HANDS = 27
};

/* The masks, in the order of their animations. */
enum AshleyMask {
    ASHLEY_MASK_PUMPKIN = 0,
    ASHLEY_MASK_PUMPKIN_ANGRY = 1,
    ASHLEY_MASK_SKULL_YAWNS = 2,
    ASHLEY_MASK_SKULL = 3,
    ASHLEY_MASK_SKULL_ANGRY = 4,
    ASHLEY_MASK_FROG = 5,
    ASHLEY_MASK_FROG_ANGRY = 6,
    ASHLEY_MASK_FROG_HAPPY = 7,
    ASHLEY_MASK_MONSTER = 8,
    ASHLEY_MASK_MONSTER_ANGRY = 9,
    ASHLEY_MASK_CAT_WHITE = 10,
    ASHLEY_MASK_CAT_SPOTTED = 11,
    ASHLEY_MASK_CAT_SUNGLASSES = 12,
    ASHLEY_MASK_CLOWN = 13,
    ASHLEY_MASK_TIKI = 14,
    ASHLEY_MASK_SUNGLASSES = 15,
    ASHLEY_MASK_RED = 16           /* Red's face */
};
#define ASHLEY_MASKS 17
/* The masks that frighten Red. */
#define ASHLEY_MASK_IS_SCARY(mask) \
    ((mask) == ASHLEY_MASK_PUMPKIN_ANGRY || (mask) == ASHLEY_MASK_SKULL_ANGRY || \
     (mask) == ASHLEY_MASK_FROG_ANGRY || (mask) == ASHLEY_MASK_MONSTER_ANGRY || \
     (mask) == ASHLEY_MASK_TIKI)
/* The most masks of one visit. */
#define ASHLEY_MASKS_WORN 10
/* Frames it takes to change masks, and when the new one appears. */
#define ASHLEY_MASK_CHANGE_FRAMES 14
#define ASHLEY_MASK_APPEARS 7

/* AshleyStage.curse: what a lost game does to Ashley's head. */
enum AshleyCurse {
    ASHLEY_CURSE_NONE = 0,
    ASHLEY_CURSE_PUMPKIN = 1,
    ASHLEY_CURSE_CAT = 2,
    ASHLEY_CURSES = 3
};

/* AshleyStage.introPhase. */
enum AshleyIntroPhase {
    ASHLEY_INTRO_LEADER = 0,       /* a film leader counts 3, 2, 1 */
    ASHLEY_INTRO_TITLE = 1,        /* the mansion and the title; the picture pans to Ashley */
    ASHLEY_INTRO_PATH = 2,         /* Ashley and Red walk into the forest */
    ASHLEY_INTRO_CLOSE = 3,        /* both close up; she bows her head, Red speaks */
    ASHLEY_INTRO_STAGE = 4         /* the stage of the session */
};
/* AshleyStage.levelUpPhase. */
enum AshleyLevelUpPhase {
    ASHLEY_LEVEL_UP_NAME = 0,      /* her name over the forest, then black */
    ASHLEY_LEVEL_UP_BOUTIQUE = 1,
    ASHLEY_LEVEL_UP_BACK = 2       /* the stage again, her name goes dark */
};
/* AshleyStage.sessionIntroPhase. */
enum AshleySessionIntroPhase {
    ASHLEY_SESSION_FADE = 0,       /* the film crew's scene goes dark */
    ASHLEY_SESSION_CLOSE = 1,      /* the close-up of the intro, first in colour */
    ASHLEY_SESSION_STAGE = 2
};

/* ---- Places --------------------------------------------------------------- */
#define ASHLEY_RED_X 177           /* Red's place beside Ashley */
#define ASHLEY_RED_Y 137
#define ASHLEY_RED_PEEK_X 209      /* with ASHLEY_MAIN_RED_PEEK */
#define ASHLEY_RED_PEEK_Y 112
#define ASHLEY_BOOK_SPACING 48     /* the books stand in a row around x 128 */
#define ASHLEY_BOOK_Y 94
#define ASHLEY_BOOK_X(index, lives) \
    ((index) * ASHLEY_BOOK_SPACING + (128 - ((lives) - 1) * ASHLEY_BOOK_SPACING / 2))

/* ---- Sounds --------------------------------------------------------------- */
/* Sequences played on MicrogamePlay.music; named after the hook. */
enum AshleyMusic {
    ASHLEY_MUSIC_INTRO = 0x1E0,
    ASHLEY_MUSIC_INTRO_END = 0x1E1,
    ASHLEY_MUSIC_ROUND = 0x1E2,
    ASHLEY_MUSIC_WON = 0x1E3,
    ASHLEY_MUSIC_LOST = 0x1E4,
    ASHLEY_MUSIC_GAME_OVER = 0x1E5,
    ASHLEY_MUSIC_SCORE = 0x1E6,
    ASHLEY_MUSIC_SESSION = 0x1E7,
    ASHLEY_MUSIC_SPEED_UP = 0x1E8,
    ASHLEY_MUSIC_BOSS = 0x1E9,
    ASHLEY_MUSIC_LEVEL_UP = 0x1EA,
    ASHLEY_MUSIC_BOUTIQUE = 0x1EB,
    ASHLEY_MUSIC_LEVEL_UP_END = 0x1EC
};
/* Effects played on AshleyStage.sound; named after the moment. */
enum AshleySound {
    ASHLEY_SOUND_INTRO = 0x122,
    ASHLEY_SOUND_STARS = 0x123,    /* the shooting stars */
    ASHLEY_SOUND_LOST = 0x124,
    ASHLEY_SOUND_MASK = 0x125,     /* a mask is changed */
    ASHLEY_SOUND_SESSION = 0x126,
    ASHLEY_SOUND_DOGS = 0x127      /* the speed-up screen */
};

/* ---- The stage ------------------------------------------------------------- */
#define ASHLEY_STARS 3
typedef struct AshleyStarMotion {
    int x;                         /* 20.12 pixels */
    int y;
    int speedX;                    /* per frame */
    int speedY;
} AshleyStarMotion;

typedef struct AshleyStage {
    MicrogamePlay play;
    /* Sprite sets: a cell bank and an animation bank (STAGE_USE_SPRITES). */
    PlaySpriteSet demoSprites;                     /* 0x422EC enum AshleyDemoAnimation */
    PlaySpriteSet mainSprites;                     /* 0x422FC enum AshleyMainAnimation */
    PlaySpriteSet subSprites;                      /* 0x4230C enum AshleySubAnimation */
    PlaySpriteSet boutiqueSprites;                 /* 0x4231C enum AshleyBoutiqueAnimation */
    CanvasSurface demoImages[ASHLEY_DEMO_IMAGES];  /* 0x4232C characters of the intro pictures */
    CanvasSurface blankTile;                       /* 0x428CC one empty tile, to clear a BG */
    BgLayer mainScreens[ASHLEY_MAIN_SCREENS];      /* 0x428F4 enum AshleyMainScreen */
    BgLayer subScreens[ASHLEY_SUB_SCREENS];        /* 0x42D18 enum AshleySubScreen */
    BgLayer mainDemoScreens[ASHLEY_MAIN_DEMO_SCREENS]; /* 0x42FD4 */
    BgLayer subDemoScreens[ASHLEY_SUB_DEMO_SCREENS];   /* 0x4318C */
    BgLayer boutiqueScreens[ASHLEY_BOUTIQUE_SCREENS];  /* 0x432F4 */
    SceneSprite scoreDigits[STAGE_SCORE_DIGITS];   /* 0x43344 hundreds first, top screen */
    SceneSprite books[STAGE_MAX_LIVES];            /* 0x43794 the lives, top screen */
    SceneSprite caption;                           /* 0x43D54 "SPEED UP" and the others */
    SceneSprite captionTrail[3];                   /* 0x43EC4 darker copies following "SPEED UP" */
    /* 0x44314 the dogs of the speed-up screen, the ghost of the boss
     * screen ([0]), the film crew of the game over screen ([3] is the
     * clapperboard, drawn from subSprites). */
    SceneSprite extras[4];
    SceneSprite stars[ASHLEY_STARS];               /* 0x448D4 shooting stars, top screen */
    SceneSprite ashleyHead;                        /* 0x44D24 the pumpkin or cat head, or her eyes */
    SceneSprite red;                               /* 0x44E94 */
    /* What each background shows now, so that a picture is loaded only
     * once; ASHLEY_NO_PICTURE for nothing. ShowAshleyWipeStep
     * draws on BG1 but remembers the picture in the BG2 fields. */
    int shownMainBg2;                              /* 0x45004 */
    int shownSubBg2;                               /* 0x45008 */
    int shownMainBg1;                              /* 0x4500C */
    int shownSubBg1;                               /* 0x45010 */
    int curse;                                     /* 0x45014 enum AshleyCurse */
    int sessionIntroPhase;                         /* 0x45018 enum AshleySessionIntroPhase */
    unsigned char musicStarted;                    /* 0x4501C the intro has started its next music */
    unsigned char pad4501D[3];
    AshleyStarMotion starMotion[ASHLEY_STARS];     /* 0x45020 */
    /* The intro; StartSessionIntro uses them again. */
    SceneSprite countdownDigit;                    /* 0x45050 */
    SceneSprite demoAshley;                        /* 0x451C0 bottom screen: portrait, small, dress */
    SceneSprite demoAshleyHead;                    /* 0x45330 top screen */
    SceneSprite demoAshleyEyes;                    /* 0x454A0 */
    SceneSprite demoRed;                           /* 0x45610 */
    int introPhase;                                /* 0x45780 enum AshleyIntroPhase */
    /* The mask boutique. */
    int levelUpPhase;                              /* 0x45784 enum AshleyLevelUpPhase */
    int maskTimer;                                 /* 0x45788 frames left of changing masks */
    int masksShown;                                /* 0x4578C index of the mask she wears */
    SceneSprite name;                              /* 0x45790 "Ashley", before and after */
    SceneSprite boutiqueArms;                      /* 0x45900 */
    SceneSprite boutiqueHands;                     /* 0x45A70 shown while she changes masks */
    SceneSprite mask;                              /* 0x45BE0 the mask she wears, at last her face */
    SceneSprite oldMask;                           /* 0x45D50 the one she has taken off */
    SceneSprite boutiqueRed;                       /* 0x45EC0 */
    int maskCount;                                 /* 0x46030 masks of this visit: 1, 3, 5 or 10 */
    int masks[ASHLEY_MASKS_WORN];                  /* 0x46034 enum AshleyMask */
    /* 0x4605C what is under the last mask: 0 the face of the background,
     * 1 ASHLEY_BOUTIQUE_FACE_1, else ASHLEY_BOUTIQUE_FACE_2. */
    int lastFace;
    unsigned char sound[PLAY_SOUND_SIZE];          /* 0x46060 the stage's own effects */
    unsigned char soundPlayed;                     /* 0x46068 the effect of this phase has started */
    unsigned char pad46069[3];
    void *virtualBase;                             /* 0x4606C the vtable of the virtual base */
} AshleyStage;
STAGE_FIELD(AshleyStage, demoSprites, 0x422EC);
STAGE_FIELD(AshleyStage, boutiqueSprites, 0x4231C);
STAGE_FIELD(AshleyStage, demoImages, 0x4232C);
STAGE_FIELD(AshleyStage, blankTile, 0x428CC);
STAGE_FIELD(AshleyStage, mainScreens, 0x428F4);
STAGE_FIELD(AshleyStage, subScreens, 0x42D18);
STAGE_FIELD(AshleyStage, mainDemoScreens, 0x42FD4);
STAGE_FIELD(AshleyStage, subDemoScreens, 0x4318C);
STAGE_FIELD(AshleyStage, boutiqueScreens, 0x432F4);
STAGE_FIELD(AshleyStage, scoreDigits, 0x43344);
STAGE_FIELD(AshleyStage, books, 0x43794);
STAGE_FIELD(AshleyStage, caption, 0x43D54);
STAGE_FIELD(AshleyStage, captionTrail, 0x43EC4);
STAGE_FIELD(AshleyStage, extras, 0x44314);
STAGE_FIELD(AshleyStage, stars, 0x448D4);
STAGE_FIELD(AshleyStage, ashleyHead, 0x44D24);
STAGE_FIELD(AshleyStage, red, 0x44E94);
STAGE_FIELD(AshleyStage, shownMainBg2, 0x45004);
STAGE_FIELD(AshleyStage, curse, 0x45014);
STAGE_FIELD(AshleyStage, sessionIntroPhase, 0x45018);
STAGE_FIELD(AshleyStage, musicStarted, 0x4501C);
STAGE_FIELD(AshleyStage, starMotion, 0x45020);
STAGE_FIELD(AshleyStage, countdownDigit, 0x45050);
STAGE_FIELD(AshleyStage, demoRed, 0x45610);
STAGE_FIELD(AshleyStage, introPhase, 0x45780);
STAGE_FIELD(AshleyStage, levelUpPhase, 0x45784);
STAGE_FIELD(AshleyStage, maskTimer, 0x45788);
STAGE_FIELD(AshleyStage, masksShown, 0x4578C);
STAGE_FIELD(AshleyStage, name, 0x45790);
STAGE_FIELD(AshleyStage, boutiqueArms, 0x45900);
STAGE_FIELD(AshleyStage, boutiqueHands, 0x45A70);
STAGE_FIELD(AshleyStage, mask, 0x45BE0);
STAGE_FIELD(AshleyStage, oldMask, 0x45D50);
STAGE_FIELD(AshleyStage, boutiqueRed, 0x45EC0);
STAGE_FIELD(AshleyStage, maskCount, 0x46030);
STAGE_FIELD(AshleyStage, masks, 0x46034);
STAGE_FIELD(AshleyStage, lastFace, 0x4605C);
STAGE_FIELD(AshleyStage, sound, 0x46060);
STAGE_FIELD(AshleyStage, soundPlayed, 0x46068);
STAGE_FIELD(AshleyStage, virtualBase, 0x4606C);

/* ---- Tables (data of ov023; the names are proposals) ----------------------- */
/* Background animations. The scenery goes on BG2 of both screens, Ashley
 * on main BG1. */
#define gAshleyIdleScenery target_021ee4c8       /* the grey forest, twice; 12 steps */
#define gAshleyIdleFigure target_021ee708        /* 13 */
#define gAshleyLoopScenery target_021ee1d4       /* the grey forest once, 60 ticks; 6 */
#define gAshleyOpenScenery target_021ee558       /* to the microgame; 7 */
#define gAshleyCloseScenery target_021ee18c      /* back from it; 6 */
#define gAshleyWonScenery target_021ee920        /* 19 */
#define gAshleyWonFigure target_021ee5e8         /* 12 */
#define gAshleyLostScenery target_021ee0c8       /* 5 */
#define gAshleyLostFigure target_021ee678        /* 12 */
#define gAshleyWonLifeScenery target_021ee330    /* 11 */
#define gAshleyWonLifeFigure target_021ee3b4     /* 11 */
#define gAshleyGameOverScenery target_021ee21c   /* 6 */
#define gAshleyGameOverFigure target_021ee2c4    /* 9 */
#define gAshleyIntroScenery target_021eeb1c      /* demo screens; 28 */
#define gAshleySessionScenery target_021ee0b0    /* demo screens; 2 */
#define gAshleySessionWipe target_021ee854       /* 17 */
#define gAshleyFilmNoise target_021ee264         /* demo screens, BG1, 64 ticks; 8 */
#define ASHLEY_IDLE_SCENERY_STEPS 12
#define ASHLEY_IDLE_FIGURE_STEPS 13
#define ASHLEY_LOOP_SCENERY_STEPS 6
#define ASHLEY_OPEN_STEPS 7
#define ASHLEY_CLOSE_STEPS 6
#define ASHLEY_WON_SCENERY_STEPS 19
#define ASHLEY_WON_FIGURE_STEPS 12
#define ASHLEY_LOST_SCENERY_STEPS 5
#define ASHLEY_LOST_FIGURE_STEPS 12
#define ASHLEY_WON_LIFE_STEPS 11
#define ASHLEY_GAME_OVER_SCENERY_STEPS 6
#define ASHLEY_GAME_OVER_FIGURE_STEPS 9
#define ASHLEY_INTRO_STEPS 28
#define ASHLEY_SESSION_STEPS 2
#define ASHLEY_SESSION_WIPE_STEPS 17
#define ASHLEY_NOISE_STEPS 8
#define ASHLEY_NOISE_TICKS 64
/* Palette and characters of each picture. */
#define gAshleyMainPictures target_021eec6c
#define gAshleySubPictures target_021eea04
#define gAshleyMainDemoPictures target_021ee7a4
#define gAshleySubDemoPictures target_021ee438
#define gAshleyPalettes target_021efb2c          /* NCLR files in the overlay */
#define gAshleyCharacters target_021eff90        /* packed NCGR files in the overlay */
/* File names. */
#define gAshleyFolder target_021f03f4            /* "Menu/GPAs" */
#define gAshleyDemoPaletteFiles target_021eee3c
#define gAshleyDemoImageFiles target_021efd30
#define gAshleyMainScreenFiles target_021efdc0
#define gAshleySubScreenFiles target_021efca4
#define gAshleyMainDemoScreenFiles target_021efad4
#define gAshleySubDemoScreenFiles target_021efa8c
#define gAshleyBoutiqueScreenFiles target_021eee2c
#define gAshleyDemoCellsFile target_021f0400     /* "GPAsDemo.NCER" */
#define gAshleyDemoAnimationsFile target_021f0410 /* "GPAsDemo.NANR" */
#define gAshleyDemoPaletteFile target_021f0420   /* "GPAsDemo.NCLR" */
#define gAshleyDemoTilesFile target_021f0430     /* "GPAsDemo.NCGR.P" */
/* Files in the overlay. */
#define gAshleyMainCells target_0223cecc         /* NCER and NANR of the sprite sets */
#define gAshleyMainAnimations target_0223d5b0
#define gAshleySubCells target_0223db3c
#define gAshleySubAnimations target_0223dfa0
#define gAshleyBoutiqueCells target_022465c8
#define gAshleyBoutiqueAnimations target_02246c14
#define gAshleyBgPalette target_021f0440         /* NCLR */
#define gAshleySpritePalette target_021f0d50
#define gAshleyMainSpriteTiles target_02215d3c   /* packed NCGR */
#define gAshleySubSpriteTiles target_0221957c
#define gAshleyBoutiquePalette target_0223e3d0   /* bottom screen and sprites */
#define gAshleyBoutiqueSubPalette target_0223e4d4
#define gAshleyBoutiqueSpriteTiles target_0223e594
#define gAshleyBoutiqueAshleyTiles target_02241b28 /* of the four screens */
#define gAshleyBoutiqueShelvesTiles target_022426a4
#define gAshleyBoutiqueSignTiles target_02245a28
#define gAshleyBoutiqueCurtainTiles target_02243f7c
/* Positions. */
#define gAshleyDigitX target_021eee26
#define gAshleyDigitY target_021eee20
#define gAshleyStarX target_021ee0a4             /* added to ASHLEY_STAR_START_X */
#define gAshleyStarY target_021ee08c
#define gAshleyStarSpeed target_021ee098         /* pixels a tick */
#define gAshleyMaskPlaces target_021ee104        /* a mask on her face, by enum AshleyMask */
#define gAshleyOldMaskPlaces target_021ee148     /* and taken off */
#define ASHLEY_STAR_START_X 304
typedef struct AshleyPlace {
    short x;
    short y;
} AshleyPlace;
#ifdef __cplusplus
extern "C" {
#endif
extern AshleyStep gAshleyIdleScenery[], gAshleyIdleFigure[], gAshleyLoopScenery[],
    gAshleyOpenScenery[], gAshleyCloseScenery[], gAshleyWonScenery[], gAshleyWonFigure[],
    gAshleyLostScenery[], gAshleyLostFigure[], gAshleyWonLifeScenery[], gAshleyWonLifeFigure[],
    gAshleyGameOverScenery[], gAshleyGameOverFigure[], gAshleyIntroScenery[],
    gAshleySessionScenery[], gAshleySessionWipe[], gAshleyFilmNoise[];
extern AshleyPicture gAshleyMainPictures[], gAshleySubPictures[], gAshleyMainDemoPictures[],
    gAshleySubDemoPictures[];
extern const void *gAshleyPalettes[], *gAshleyCharacters[], *gAshleyDemoPaletteFiles[];
extern const char *gAshleyDemoImageFiles[], *gAshleyMainScreenFiles[], *gAshleySubScreenFiles[],
    *gAshleyMainDemoScreenFiles[], *gAshleySubDemoScreenFiles[], *gAshleyBoutiqueScreenFiles[];
extern unsigned char gAshleyFolder[], gAshleyDemoCellsFile[], gAshleyDemoAnimationsFile[],
    gAshleyDemoPaletteFile[], gAshleyDemoTilesFile[];
extern unsigned char gAshleyMainCells[], gAshleyMainAnimations[], gAshleySubCells[],
    gAshleySubAnimations[], gAshleyBoutiqueCells[], gAshleyBoutiqueAnimations[],
    gAshleyBgPalette[], gAshleySpritePalette[], gAshleyMainSpriteTiles[], gAshleySubSpriteTiles[],
    gAshleyBoutiquePalette[], gAshleyBoutiqueSubPalette[], gAshleyBoutiqueSpriteTiles[],
    gAshleyBoutiqueAshleyTiles[], gAshleyBoutiqueShelvesTiles[], gAshleyBoutiqueSignTiles[],
    gAshleyBoutiqueCurtainTiles[];
extern short gAshleyDigitX[], gAshleyDigitY[];
extern int gAshleyStarX[], gAshleyStarY[], gAshleyStarSpeed[];
extern const AshleyPlace gAshleyMaskPlaces[], gAshleyOldMaskPlaces[];
#ifndef STAGE_OWN_PROTOTYPES
/* Helpers of ov023. The first five find the step of `steps` that `ticks`
 * falls in and show its pictures (loading them only when they change):
 * Ashley on main BG1, the scenery on BG2, and the intro's film scratches
 * (BG1), scenery (BG2) and band (BG1). */
void target_021ed69c(AshleyStage *, int ticks, AshleyStep *steps, int count); /* ShowAshleyFigureStep */
void target_021ed7c4(AshleyStage *, int ticks, AshleyStep *steps, int count); /* ShowAshleySceneryStep */
void target_021ed9a8(AshleyStage *, int ticks, AshleyStep *steps, int count); /* ShowAshleyFilmNoiseStep */
void target_021edba4(AshleyStage *, int ticks, AshleyStep *steps, int count); /* ShowAshleyDemoStep */
void target_021edde4(AshleyStage *, int ticks, AshleyStep *steps, int count); /* ShowAshleyWipeStep */
void target_021ed56c(AshleyStage *);              /* RemoveAshleyIntroSprites */
void target_021ed604(AshleyStage *, int score);   /* SetAshleyScoreDigits */
void target_021e920c(SceneSprite *, short x, short y); /* SetStageSpritePosition_ov023 */
#endif
#ifdef __cplusplus
}
#endif

#endif
