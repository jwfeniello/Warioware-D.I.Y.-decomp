/* Mona's stage, "Mona: Temple Explorer!" (ov021, class CGPMn): Mona and a
 * cameraman explore a golden temple by torchlight. The view goes down a
 * corridor of tiki faces; the microgame opens out of the dark at its end.
 * The top screen shows the ceiling with a sign for the score and a torch
 * per life. The hooks it fills: MicrogamePlayScene (wwdiy/microgame_play.h).
 *
 * Both screens show a picture on BG2 and, over it on BG1, a half
 * transparent black layer with a round hole, the light of the torches.
 *
 * The member names come from what the code does with them and from the
 * picture files (E/Menu/GPMn); the data names are proposals.
 * C and C++ compatible. */
#ifndef WWDIY_MONA_STAGE_H
#define WWDIY_MONA_STAGE_H
#include "wwdiy/play_stage.h"

#define MONA_TORCHES 4             /* lives shown at most */
#define MONA_SCORE_DIGITS 3
#define MONA_BATS 7
#define MONA_FILM_SPRITES 6
#define MONA_PRODUCTS 8

/* MonaStage.filmStep and sessionIntroStep: the step ends at the tick
 * gMonaFilmStepEnds gives (150, 330, 408, 660, 793, 818, 900). The session
 * intro is the film from MONA_FILM_WALK on. */
enum MonaFilmStep {
    MONA_FILM_LOGO = 0,            /* the jungle from afar; the logo spins in on top */
    MONA_FILM_SEARCH = 1,          /* Mona and the cameraman in the undergrowth */
    MONA_FILM_FOUND = 2,           /* "!", both look pleased */
    MONA_FILM_TEMPLE = 3,          /* the temple; the view moves up along it */
    MONA_FILM_WALK = 4,            /* the two walk up to its gate; fade to black */
    MONA_FILM_CORRIDOR = 5,        /* the corridor comes out of the black */
    MONA_FILM_LIGHT = 6            /* the circle of light opens */
};
#define MONA_FILM_WALK_START 660
#define MONA_FILM_END 900

/* MonaStage.levelUpStep. */
enum MonaLevelUpStep {
    MONA_LEVEL_UP_LOGO = 0,        /* the logo slides in, the light goes out */
    MONA_LEVEL_UP_SHOP = 1,        /* the shopping channel */
    MONA_LEVEL_UP_RETURN = 2       /* back in the corridor, the logo leaves */
};
#define MONA_LEVEL_UP_SHOP_START 118
#define MONA_LEVEL_UP_SHOP_END 358

/* Animations of filmBank (GPMnDemo.NANR). */
enum MonaFilmSequence {
    MONA_FILM_SEQUENCE_FAR = 1,    /* the explorers as two dots */
    MONA_FILM_SEQUENCE_FOUND = 2,  /* "!" */
    MONA_FILM_SEQUENCE_MONA = 3,   /* Mona, worried */
    MONA_FILM_SEQUENCE_LEGS = 4,   /* Mona's legs (the bottom half of the picture) */
    MONA_FILM_SEQUENCE_CAMERAMAN = 5,
    MONA_FILM_SEQUENCE_MONA_PLEASED = 6,
    MONA_FILM_SEQUENCE_BOTH_PLEASED = 7, /* the cameraman beside Mona's legs */
    MONA_FILM_SEQUENCE_WALK = 8    /* the explorers from behind */
};
/* Animations of bottomBank. */
enum MonaBottomSequence {
    MONA_SEQUENCE_1UP = 1,         /* the banners, and the text they show */
    MONA_SEQUENCE_BOSS = 2,        /* "BOSS STAGE" */
    MONA_SEQUENCE_SPEED_UP = 3,
    MONA_SEQUENCE_GAME_OVER = 4,
    MONA_SEQUENCE_BAT = 5,
    MONA_SEQUENCE_DARK_GROWS = 6,  /* the dark end of the corridor */
    MONA_SEQUENCE_DARK_SHRINKS = 7,
    MONA_SEQUENCE_WALK_IN = 8,     /* the explorers from behind */
    MONA_SEQUENCE_WALK_OUT = 9,    /* and from the front */
    MONA_SEQUENCE_LOGO = 10,       /* "Mona: Temple Explorer!" */
    MONA_SEQUENCE_FALLING_TORCH = 11
};
/* Animations of topBank. */
enum MonaTopSequence {
    MONA_SEQUENCE_DIGIT_0 = 1,     /* 1-10: the score digits */
    MONA_SEQUENCE_TORCH = 11,
    MONA_SEQUENCE_TORCH_OUT = 13,  /* the flame dies, the stick stays */
    MONA_SEQUENCE_TORCH_LIT = 14,  /* the other way round */
    MONA_SEQUENCE_TEMPLE_FACE = 16 /* the face on top of the temple, angry */
};

/* MonaStage.shopSprites, "Home Treasure Shop Channel". */
enum MonaShopSprite {
    MONA_SHOP_ITEM = 0,            /* the picture, the name and the price of the product */
    MONA_SHOP_NAME = 1,
    MONA_SHOP_PRICE = 2,
    MONA_SHOP_OFFER = 3,           /* "While supplies last!" or "Unbelievable bargain!" */
    MONA_SHOP_SPARKLE = 4,         /* 4-6 */
    /* Shown instead of the offer once the player has touched the screen. */
    MONA_SHOP_WINK = 7,            /* Mona's face */
    MONA_SHOP_THANKS = 8,          /* "Thank you!" */
    MONA_SHOP_SOLD_OUT = 9,
    MONA_SHOP_SPRITES = 10
};
#define MONA_SHOP_SHOWN 7          /* the sprites shown at first */

/* A bat flying out of the dark at the player (onLost); all 20.12. */
typedef struct MonaBat {
    int x, y;                      /* 0x00 */
    int speedX, speedY;            /* 0x08 per tick */
    int scale;                     /* 0x10 */
    int scaleSpeed;                /* 0x14 */
    int rotation;                  /* 0x18 a full turn is 0x10000 */
    int start;                     /* 0x1C the tick it starts at */
} MonaBat;
PLAY_STAGE_CHECK(sizeof(MonaBat) == 0x20);
#define MONA_BAT_SCALE 0x30        /* scale at the start */
#define MONA_BAT_SCALE_MAX 0x2200  /* it is hidden when it has grown past this */

typedef struct MonaStage {
    MicrogamePlay play;
    StageSpriteBank filmBank;                      /* 0x422EC enum MonaFilmSequence */
    StageSpriteBank bottomBank;                    /* 0x422FC enum MonaBottomSequence */
    StageSpriteBank topBank;                       /* 0x4230C enum MonaTopSequence */
    StageSpriteBank shopBank;                      /* 0x4231C the products (MonaShopPlace.sequence) */
    /* The film's pictures; with the tilemaps below. */
    CanvasSurface jungleImages[3];                 /* 0x4232C C02B2 bushes, C02B1 frame, C02T top */
    CanvasSurface templeImage;                     /* 0x423A4 C03 */
    CanvasSurface blankImage;                      /* 0x423CC one empty tile */
    Tilemap jungleTilemaps[3];                     /* 0x423F4 */
    Tilemap templeTilemap;                         /* 0x42430 both screens and more */
    Tilemap walkBottom[6];                         /* 0x42444 IB01-06: a few steps down the corridor */
    Tilemap walkTop[6];                            /* 0x424BC IT01-06: the next sign comes nearer */
    Tilemap wonBottom[4];                          /* 0x42534 IB06, SB01-03: the tiki faces light up and laugh */
    Tilemap wonTop[4];                             /* 0x42584 IT06, ST01-03 */
    Tilemap lostBottom[4];                         /* 0x425D4 FB01-04: the corridor shakes */
    Tilemap lostTop[4];                            /* 0x42624 FT01-04 */
    Tilemap shopBottom;                            /* 0x42674 CmB */
    Tilemap shopTop;                               /* 0x42688 CmT */
    /* OB01-06, OT01-04: a colour-keyed hole grows out of the dark until the
     * microgame fills the screen. */
    Tilemap zoomBottom[6];                         /* 0x4269C */
    Tilemap zoomTop[4];                            /* 0x42714 */
    Tilemap lightBottom[6];                        /* 0x42764 ShadowB03-08: from a wide circle of light to none */
    Tilemap swayLight[6];                          /* 0x427DC ShadowIB01-05, 01: the light sways while they walk */
    Tilemap lightTop[3];                           /* 0x42854 ShadowT01-03: from much light to none */
    unsigned char sound[PLAY_SOUND_SIZE];          /* 0x42890 effects */
    StageSprite filmSprites[MONA_FILM_SPRITES];    /* 0x42898 far explorers, Mona, legs, cameraman, "!", walk */
    StageSprite scoreDigits[MONA_SCORE_DIGITS];    /* 0x43138 on the sign: hundreds, tens, ones */
    StageSprite torches[MONA_TORCHES];             /* 0x43588 one per life (top) */
    StageSprite fallingTorches[MONA_TORCHES];      /* 0x43B48 their sticks when they fall to the bottom screen */
    StageSprite bats[MONA_BATS];                   /* 0x44108 */
    StageSprite corridorEnd;                       /* 0x44B18 the dark at the end of the corridor */
    StageSprite explorers;                         /* 0x44C88 in front of the temple (bottom) */
    StageSprite templeFace;                        /* 0x44DF8 (top) */
    StageSprite logo;                              /* 0x44F68 on the level-up screen */
    StageSprite shopSprites[MONA_SHOP_SPRITES];    /* 0x450D8 enum MonaShopSprite */
    int torchX, torchY;                            /* 0x45F38 the falling torch, 20.12, from the top */
    int torchSpeedX, torchSpeedY;                  /* 0x45F40   of the top screen; per tick */
    unsigned char torchBounced;                    /* 0x45F48 it has hit the floor */
    unsigned char pad45F49[3];
    MonaBat batStates[MONA_BATS];                  /* 0x45F4C */
    StageSprite banner;                            /* 0x4602C "1-UP!", "BOSS STAGE" ... */
    unsigned char bannerLeaving;                   /* 0x4619C set by MoveBannerOut (021ece3c) */
    unsigned char leftTemple;                      /* 0x4619D game over: the view is outside */
    unsigned char pad4619E[2];
    int filmStep;                                  /* 0x461A0 enum MonaFilmStep */
    int sessionIntroStep;                          /* 0x461A4 likewise, from MONA_FILM_WALK */
    int gateTick;                                  /* 0x461A8 when the explorers reached the gate, or 0 */
    int levelUpStep;                               /* 0x461AC enum MonaLevelUpStep */
    /* 0x461B0 the virtual base (ConstructTask) */
} MonaStage;
PLAY_STAGE_FIELD(MonaStage, filmBank, 0x422EC);
PLAY_STAGE_FIELD(MonaStage, shopBank, 0x4231C);
PLAY_STAGE_FIELD(MonaStage, jungleImages, 0x4232C);
PLAY_STAGE_FIELD(MonaStage, templeImage, 0x423A4);
PLAY_STAGE_FIELD(MonaStage, blankImage, 0x423CC);
PLAY_STAGE_FIELD(MonaStage, jungleTilemaps, 0x423F4);
PLAY_STAGE_FIELD(MonaStage, templeTilemap, 0x42430);
PLAY_STAGE_FIELD(MonaStage, walkBottom, 0x42444);
PLAY_STAGE_FIELD(MonaStage, walkTop, 0x424BC);
PLAY_STAGE_FIELD(MonaStage, wonBottom, 0x42534);
PLAY_STAGE_FIELD(MonaStage, wonTop, 0x42584);
PLAY_STAGE_FIELD(MonaStage, lostBottom, 0x425D4);
PLAY_STAGE_FIELD(MonaStage, lostTop, 0x42624);
PLAY_STAGE_FIELD(MonaStage, shopBottom, 0x42674);
PLAY_STAGE_FIELD(MonaStage, shopTop, 0x42688);
PLAY_STAGE_FIELD(MonaStage, zoomBottom, 0x4269C);
PLAY_STAGE_FIELD(MonaStage, zoomTop, 0x42714);
PLAY_STAGE_FIELD(MonaStage, lightBottom, 0x42764);
PLAY_STAGE_FIELD(MonaStage, swayLight, 0x427DC);
PLAY_STAGE_FIELD(MonaStage, lightTop, 0x42854);
PLAY_STAGE_FIELD(MonaStage, sound, 0x42890);
PLAY_STAGE_FIELD(MonaStage, filmSprites, 0x42898);
PLAY_STAGE_FIELD(MonaStage, scoreDigits, 0x43138);
PLAY_STAGE_FIELD(MonaStage, torches, 0x43588);
PLAY_STAGE_FIELD(MonaStage, fallingTorches, 0x43B48);
PLAY_STAGE_FIELD(MonaStage, bats, 0x44108);
PLAY_STAGE_FIELD(MonaStage, corridorEnd, 0x44B18);
PLAY_STAGE_FIELD(MonaStage, explorers, 0x44C88);
PLAY_STAGE_FIELD(MonaStage, templeFace, 0x44DF8);
PLAY_STAGE_FIELD(MonaStage, logo, 0x44F68);
PLAY_STAGE_FIELD(MonaStage, shopSprites, 0x450D8);
PLAY_STAGE_FIELD(MonaStage, torchX, 0x45F38);
PLAY_STAGE_FIELD(MonaStage, torchBounced, 0x45F48);
PLAY_STAGE_FIELD(MonaStage, batStates, 0x45F4C);
PLAY_STAGE_FIELD(MonaStage, banner, 0x4602C);
PLAY_STAGE_FIELD(MonaStage, bannerLeaving, 0x4619C);
PLAY_STAGE_FIELD(MonaStage, filmStep, 0x461A0);
PLAY_STAGE_FIELD(MonaStage, gateTick, 0x461A8);
PLAY_STAGE_FIELD(MonaStage, levelUpStep, 0x461AC);
PLAY_STAGE_CHECK(sizeof(MonaStage) == 0x461B0);

/* The torches by address, for functions that only match with this form. */
#define MONA_TORCH(stage) STAGE_SPRITES(MonaStage, stage, torches)

/* Where a shop sprite goes for a product, and its animation in shopBank
 * (-1 shows nothing). */
typedef struct MonaShopPlace {
    short x, y, sequence;
} MonaShopPlace;

/* The overlay's tables of pictures at 0x021ed694, one after another: NSCR
 * file names (Files), NCGR files in the overlay (Chars) and NCLR files
 * (Palettes), each with the same index as the tilemaps in MonaStage. The
 * code loads some entries through the first table's address and the others
 * by their own; gMonaTables is for the first kind, the defines below for
 * the second. */
typedef struct MonaStageTables {
    int lightTopFiles[3];          /* 0x000 */
    int zoomTopFiles[4];           /* 0x00C */
    int wonBottomPalettes[4];      /* 0x01C */
    int wonTopChars[4];            /* 0x02C */
    int wonBottomFiles[4];         /* 0x03C */
    int wonTopFiles[4];            /* 0x04C */
    int wonTopPalettes[4];         /* 0x05C */
    int lostBottomChars[4];        /* 0x06C */
    int lostTopChars[4];           /* 0x07C */
    int lostBottomFiles[4];        /* 0x08C */
    int lostTopFiles[4];           /* 0x09C */
    int lostBottomPalettes[4];     /* 0x0AC */
    int lostTopPalettes[4];        /* 0x0BC */
    int zoomTopChars[4];           /* 0x0CC */
    int wonBottomChars[4];         /* 0x0DC */
    int zoomBottomFiles[6];        /* 0x0EC */
    int walkBottomPalettes[6];     /* 0x104 */
    int walkBottomChars[6];        /* 0x11C */
    int walkTopChars[6];           /* 0x134 */
    int walkBottomFiles[6];        /* 0x14C */
    int walkTopFiles[6];           /* 0x164 */
    int walkTopPalettes[6];        /* 0x17C */
    int lightBottomFiles[6];       /* 0x194 */
    int swayLightFiles[6];         /* 0x1AC */
    int zoomBottomChars[6];        /* 0x1C4 */
} MonaStageTables;
PLAY_STAGE_FIELD(MonaStageTables, wonBottomChars, 0x0DC);
PLAY_STAGE_FIELD(MonaStageTables, walkBottomPalettes, 0x104);
PLAY_STAGE_FIELD(MonaStageTables, walkTopPalettes, 0x17C);
PLAY_STAGE_CHECK(sizeof(MonaStageTables) == 0x1DC);
#define gMonaTables target_021ed694
#define gMonaZoomTopFiles target_021ed6a0
#define gMonaWonBottomPalettes target_021ed6b0
#define gMonaWonTopChars target_021ed6c0
#define gMonaWonBottomFiles target_021ed6d0
#define gMonaWonTopFiles target_021ed6e0
#define gMonaWonTopPalettes target_021ed6f0
#define gMonaLostBottomChars target_021ed700
#define gMonaLostTopChars target_021ed710
#define gMonaLostBottomFiles target_021ed720
#define gMonaLostTopFiles target_021ed730
#define gMonaLostBottomPalettes target_021ed740
#define gMonaLostTopPalettes target_021ed750
#define gMonaZoomTopChars target_021ed760
#define gMonaWonBottomChars target_021ed770
#define gMonaZoomBottomFiles target_021ed780
#define gMonaWalkBottomPalettes target_021ed798
#define gMonaWalkBottomChars target_021ed7b0
#define gMonaWalkTopChars target_021ed7c8
#define gMonaWalkBottomFiles target_021ed7e0
#define gMonaWalkTopFiles target_021ed7f8
#define gMonaWalkTopPalettes target_021ed810
#define gMonaLightBottomFiles target_021ed828
#define gMonaSwayLightFiles target_021ed840
#define gMonaZoomBottomChars target_021ed858

/* ---- Sounds (PlaySoundIfEnabled and PlaySoundEffect ids) ---- */
#define MONA_MUSIC_FILM 0x1BC
#define MONA_MUSIC_SESSION_INTRO 0x1BD
#define MONA_MUSIC_ROUND 0x1BE
#define MONA_MUSIC_WON 0x1BF
#define MONA_MUSIC_LOST 0x1C0
#define MONA_MUSIC_GAME_OVER 0x1C1
#define MONA_MUSIC_SCORE_SCREEN 0x1C2
#define MONA_MUSIC_LEVEL_UP 0x1C3
#define MONA_MUSIC_SHOP 0x1C4
#define MONA_MUSIC_SHOP_END 0x1C5
#define MONA_MUSIC_SPEED_UP 0x1C6
#define MONA_MUSIC_BOSS 0x1C7
#define MONA_SOUND_FILM 0x111      /* during the film; probably the jungle */
#define MONA_SOUND_BUY 0x12E
#define MONA_SOUND_WON 0x24A
#define MONA_SOUND_LOST 0x24B

/* ---- Other data of ov021 ---- */
#define gMonaStageVtable target_021ede50
#define gMonaStageVirtualBaseVtable target_021edfb0
#define gMonaStageControlVtable target_021edeb0
#define gMonaStageBaseVtables target_021ed894      /* the table of vtables for the base class */
#define gMonaFilmStepEnds target_021ed34c          /* 7 ticks, enum MonaFilmStep */
/* [9][8]: the weights out of 256 of the 8 products, by level: the first
 * products are the likeliest at first, at level 9 all are equal. From the
 * tenth level up UpdateLevelUp reads a row past the end. */
#define gMonaProductWeights target_021ed548
#define gMonaProducts target_021ed870              /* 8 tables of MONA_SHOP_SPRITES MonaShopPlace */
#define gMonaDirectory target_021ee15c             /* "Menu/GPMn" */
#define gMonaShopBottomFile target_021ee168        /* "GPMnCmB.NSCR" */
#define gMonaShopTopFile target_021ee178           /* "GPMnCmT.NSCR" */
#define gMonaFilmCellsFile target_021ee188         /* "GPMnDemo.NCER" */
#define gMonaFilmAnimationsFile target_021ee198    /* "GPMnDemo.NANR" */
#define gMonaJungleBottomCharsFile target_021ee1a8 /* "GPMnDemoC02B2.NCGR" */
#define gMonaJungleFrameCharsFile target_021ee1bc  /* "GPMnDemoC02B1.NCGR" */
#define gMonaJungleTopCharsFile target_021ee1d0    /* "GPMnDemoC02T.NCGR" */
#define gMonaTempleCharsFile target_021ee1e4       /* "GPMnDemoC03.NCGR" */
#define gMonaJungleBottomFile target_021ee1f8      /* the same with .NSCR */
#define gMonaJungleFrameFile target_021ee20c
#define gMonaJungleTopFile target_021ee220
#define gMonaTempleFile target_021ee234
#define gMonaFilmPaletteFile target_021ee248       /* "GPMnDemo.NCLR" */
#define gMonaFarBottomCharsFile target_021ee258    /* "GPMnDemoC01B.NCGR" */
#define gMonaFarTopCharsFile target_021ee26c       /* "GPMnDemoC01T.NCGR" */
#define gMonaLogoCharsFile target_021ee280         /* "GPMnDemoLogo.NCGR" */
#define gMonaFilmSpriteCharsFile target_021ee294   /* "GPMnDemoO.NCGR" */
#define gMonaFarBottomFile target_021ee2a4         /* "GPMnDemoC01B.NSCR" */
#define gMonaFarTopFile target_021ee2b8            /* "GPMnDemoC01T.NSCR" */
#define gMonaLogoFile target_021ee2cc              /* "GPMnDemoLogo.NSCR" */
#define gMonaZoomPalette target_021eedd8           /* NCLR files */
#define gMonaSpritePalette target_021eee54
#define gMonaLightPalette target_021eef14
#define gMonaShopPalette target_0220f108
#define gMonaLightChars target_021ff258            /* NCGR files */
#define gMonaBottomSpriteChars target_02200440
#define gMonaTopSpriteChars target_02202ce4
#define gMonaShopBottomChars target_0220a6ec
#define gMonaShopTopChars target_0220cd34
#define gMonaShopSpriteChars target_0220b370
#define gMonaBottomCells target_0220d828           /* NCER and NANR files */
#define gMonaBottomAnimations target_0220db08
#define gMonaTopCells target_0220ddc0
#define gMonaTopAnimations target_0220e0b8
#define gMonaShopCells target_0220ea80
#define gMonaShopAnimations target_0220e490

/* The palette entries the light layer uses: 0x20-0x2F, after the
 * picture's 32 colours (byte offset and size). */
#define MONA_LIGHT_PALETTE_OFFSET 0x40
#define MONA_LIGHT_PALETTE_BYTES 0x20
/* Weight of the light layer, out of 16: how dark its black is. */
#define MONA_DARKNESS_MIN 6
#define MONA_DARKNESS_FULL 16

#endif
