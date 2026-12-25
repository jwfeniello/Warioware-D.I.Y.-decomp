/* The ship screen (ov016, scene mode 28; C++ class CShip, RTTI name
 * "5CShip" at typename_CShip): where a finished creation is packaged
 * and shipped. The game, record and comic editors (ov012, ov013, ov014) and
 * the job editor (ov015) replace themselves with it after "Ship it?"
 * (0x02002288(manager, 28)), with gShipKind set to the kind shipped. The
 * player picks the package's colour and shape, the logo's colour and style,
 * the import setting (lock) and writes a description on the keyboard; the
 * scene then calls the shop (mode 4), and when the shop returns with
 * gShipPlaced set it plays the shipping animation (packages on a conveyor,
 * a truck), saves and shows "The game has been shipped, so its game data has
 * been deleted from the Game MakerMatic". Message banks 9 (MesgShipW.bmg)
 * and 0x1C (MesgShipB.bmg); graphics from Menu/Ship. Notes: the ov016 notes
 * file (later docs/game_menus.md).
 *
 * The scene object derives from SceneBase (wwdiy/scene.h). Its members
 * come from the constructor (ConstructShipScreen, 0x021de4e0) and the
 * destructors (0x021de828, 0x021deab4); the setup routine func_ov016_021df020
 * (not matched) shows what each array holds. Only fields that matched code
 * uses are named; the gaps are padding named after their start offset.
 * SHIP_FIELD checks each named field's offset when a source includes this
 * header. C and C++ compatible, plain C types only; it includes
 * wwdiy/menu_ui.h (Keyboard). */
#ifndef WWDIY_SHIP_SCREEN_H
#define WWDIY_SHIP_SCREEN_H
#include "wwdiy/menu_ui.h"

#define SHIP_CAT2(a, b) a##b
#define SHIP_CAT(a, b) SHIP_CAT2(a, b)
#define SHIP_FIELD(type, field, offset) \
    typedef char SHIP_CAT(ship_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define SHIP_CHECK(condition) \
    typedef char SHIP_CAT(ship_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Globals the editors and the shop set ------------------------------ */
/* data_021a2c90: the kind of creation shipped (0 game, 1 record, 2 comic;
 * SaveKind of wwdiy/save.h). The editors set it before calling the screen:
 * ov012 0, ov013 1, ov014 2, ov015 (the job editor) 0. */
#define gShipKind target_021a2c90
#define SHIP_KIND_GAME 0
#define SHIP_KIND_RECORD 1
#define SHIP_KIND_COMIC 2
/* data_021a2ca0: 0 when the editors call the screen; the shop sets it to 1
 * (func_ov002_021e4f28) or 0 (func_ov002_021e4eac) before it returns.
 * With 1 the screen plays the shipping animation: probably "the creation
 * was placed in the shop". */
#define gShipPlaced target_021a2ca0
/* data_020c0b54 (a byte): the editors set it to 1; with it the screen
 * starts with its intro (StartShipIntro). The shop sets it
 * like gShipPlaced. */
#define gShipShowIntro target_020c0b54
/* gEditLock (data_021a2c24) as this screen tests it. */
#define SHIP_EDIT_OWN 0                /* the player's own creation */
/* 2: a job of WarioWare, Inc. (ov015): the shipped message says "Job No.
 * n", the code is "wari" and the screen goes straight to the shop. */
#define SHIP_EDIT_JOB 2
/* 3: probably a lesson: the lock texts say "anyone but Wario", the
 * shipping advances the lesson progress (AdvanceLessonAndStartSavingWindow) and
 * the screen returns to the scene below at the end. */
#define SHIP_EDIT_LESSON 3

/* Scene modes this screen requests. */
#define SHIP_MODE_SHOP 4               /* RequestSceneMode, with gShopEntryMode 1 */
/* Cancelling replaces the screen with the editor of gShipKind
 * (0x02002288). */
#define SHIP_MODE_GAME_EDITOR 10       /* ov012 */
#define SHIP_MODE_JOB_EDITOR 15        /* ov015 */
#define SHIP_MODE_RECORD_EDITOR 16     /* ov013 */
#define SHIP_MODE_COMIC_EDITOR 18      /* ov014 */

/* Message banks (LoadMessageBank, FreeMessageBank) and messages
 * (bank << 16 | index). */
#define SHIP_BANK_TEXT 9               /* MesgShipW.bmg */
#define SHIP_BANK_LOCK 0x1C            /* MesgShipB.bmg */
#define SHIP_BANK_CODES 0x20           /* MesgBCode.bmg: 100 four-letter codes */
/* 0-2 + kind: "The game/record/comic has been shipped, so its ... data has
 * been deleted from the ... MakerMatic." */
#define SHIP_MSG_SHIPPED 0x90000
#define SHIP_MSG_SHIPPED_JOB 0x90003   /* "... from Job No. [arg 6]." */
#define SHIP_MSG_DESCRIPTION 0x90004   /* "Write a brief description." */
#define SHIP_MSG_LOGO 0x90005          /* + gShipKind: "Select the color and style of the logo." */
#define SHIP_MSG_IMPORT_SETTING 0x90008 /* "Select an Import Setting." */
/* + kind: "Lock this game and prevent other people from importing it." */
#define SHIP_MSG_PACKAGE 0x90009       /* + gShipKind: "Select the cartridge shape and color." */
#define SHIP_MSG_LOCK 0x1C0000
#define SHIP_MSG_LOCK_LESSON 0x1C0003  /* "... prevent anyone but Wario ..." */
#define SHIP_MSG_UNLOCKED 0x1C0006     /* "Other people can freely import this ..." */
#define SHIP_MSG_CODE 0x200000         /* + (sum of the brand name's bytes) % 100 */

/* ---- The creation's header -----------------------------------------------
 * The creation shipped is SaveManager.writeRecord (gSaveManagerHigh +
 * 0xB2C). Its first 0x100 bytes are the CreationHeader of wwdiy/save.h;
 * this view names the bytes the screen reads and writes. */
#define SHIP_DESCRIPTION_BYTES 0x48    /* 24 keyboard cells of 3 bytes */
#define SHIP_NAME_BYTES 19
#define SHIP_CODE_BYTES 4
typedef struct ShipHeader {
    unsigned char header0[0x35];
    /* 0x35 the brand name, copied from SaveRecord 0x0028 (gSaveManager +
     * 0x28); the code is made from it. Byte 0x47 is cleared first. */
    char brand[SHIP_NAME_BYTES];
    /* 0x48 the player's name, copied from SaveRecord 0x003B. Byte 0x5A is
     * cleared first. */
    char author[SHIP_NAME_BYTES];
    /* 0x5B the description typed on the description page; 0xA3 is cleared
     * before the keyboard's text is written. */
    char description[SHIP_DESCRIPTION_BYTES];
    unsigned char descriptionEnd;  /* 0xA3 */
    unsigned char kindA4;          /* 0xA4 CreationHeader.kind */
    unsigned char unknownA5;       /* 0xA5 */
    unsigned char shape;           /* 0xA6 the package's shape, 0-7 (0 for comics) */
    unsigned char logoStyle;       /* 0xA7 0-7 */
    unsigned char color;           /* 0xA8 the package's colour, 0-7 */
    unsigned char logoColor;       /* 0xA9 0-7 */
    unsigned char padAA[0xCF - 0xAA];
    /* 0xCF four letters: a MesgBCode message picked by the brand name, or
     * "wari" for jobs and lessons (MakeShipCode). Probably a
     * product code shown on the package. */
    char code[SHIP_CODE_BYTES];
    unsigned char padD3[0xE8 - 0xD3];
    unsigned char lock;            /* 0xE8 the import setting: 0 free, 1 locked */
    unsigned char padE9[0x100 - 0xE9];
} ShipHeader;
SHIP_FIELD(ShipHeader, brand, 0x35);
SHIP_FIELD(ShipHeader, author, 0x48);
SHIP_FIELD(ShipHeader, description, 0x5B);
SHIP_FIELD(ShipHeader, descriptionEnd, 0xA3);
SHIP_FIELD(ShipHeader, shape, 0xA6);
SHIP_FIELD(ShipHeader, logoStyle, 0xA7);
SHIP_FIELD(ShipHeader, color, 0xA8);
SHIP_FIELD(ShipHeader, logoColor, 0xA9);
SHIP_FIELD(ShipHeader, code, 0xCF);
SHIP_FIELD(ShipHeader, lock, 0xE8);
SHIP_CHECK(sizeof(ShipHeader) == 0x100);

/* ---- Controls ------------------------------------------------------------
 * The three control classes of the screen share their first 0xC8 bytes
 * (SceneWidget, SceneList, SceneSprite of wwdiy/scene.h); these views name
 * the fields the screen uses. `motion` is the keyframe animation
 * (ClearMotion, PushShownMotionKeyframe, PushAnimationKeyframe);
 * its byte +8 holds flags (bit 0 cleared by SlideShipList,
 * bit 1 by CheckShipSaved) and its +0x14/+0x16 the x and y the
 * keyframes start from. */
#define SHIP_CONTROL_HEAD \
    void *vtable; \
    void *layout;      /* 0x04 sprites: see ShipSprite */ \
    unsigned char pad8[0xC - 0x8]; \
    int timer;         /* 0x0C 20.12 ticks */ \
    unsigned char pad10[0x14 - 0x10]; \
    short x;           /* 0x14 */ \
    short y;           /* 0x16 */ \
    unsigned char pad18[0x1A - 0x18]; \
    short touchWidth;  /* 0x1A */ \
    short touchHeight; /* 0x1C */ \
    unsigned char pad1E[0x20 - 0x1E]; \
    unsigned char flags; /* 0x20 MENU_CONTROL_VISIBLE, SCENE_CONTROL_LOCKED */ \
    unsigned char flags21; \
    unsigned char pad22[0x24 - 0x22]; \
    unsigned char motion[8];  /* 0x24 */ \
    unsigned char motionFlags; /* 0x2C motion + 8 */ \
    unsigned char pad2D[0x38 - 0x2D]; \
    short motionX;     /* 0x38 motion + 0x14 */ \
    short motionY;     /* 0x3A motion + 0x16 */ \
    unsigned char pad3C[0x58 - 0x3C]; \
    void *receiver;    /* 0x58 */ \
    SceneCallback step; /* 0x5C called every frame while set */ \
    unsigned char pad64[0x6C - 0x64]; \
    SceneCallback press; /* 0x6C */ \
    unsigned char pad74[0xA4 - 0x74]; \
    /* 0xA4 called at each keyframe with a callback flag (the tile \
     * animations, the conveyor) */ \
    SceneCallback keyframe; \
    unsigned char padAC[0xB4 - 0xAC]; \
    SceneCallback done; /* 0xB4 called when its animation ends */ \
    unsigned char id;  /* 0xBC */ \
    unsigned char padBD[0xC0 - 0xBD]; \
    unsigned char sound[8] /* 0xC0 */

/* The 0x170-byte sprite (ConstructSpriteB). */
typedef struct ShipSprite {
    SHIP_CONTROL_HEAD;
    unsigned char image[0xF4 - 0xC8]; /* 0xC8 the sprite image */
    /* 0xF4 the intro and the shipping animation set it to 1 when they show
     * a sprite and clear it at setup; meaning unknown (MakerWidget.imageF4
     * in wwdiy/microgame_maker.h). */
    int imageF4;
    unsigned char padF8[0x164 - 0xF8];
    unsigned short attributes;     /* 0x164 OAM attribute 2: bits 10-11 priority, 12-15 palette */
    unsigned char pad166[0x16C - 0x166];
    short target;                  /* 0x16C VRAM target flags (GRAPHICS_* of wwdiy/canvas.h) */
    unsigned char pad16E[0x170 - 0x16E];
} ShipSprite;
/* `layout`: probably the sprite's row of its layout table; the u16 at
 * +8 + 2 * set is its animation for animation set `set` (the intro reads it
 * for gShipKind and sums the animation's frame times). */
#define SHIP_LAYOUT_ANIMATIONS 4       /* index of the first animation, in u16s */
SHIP_FIELD(ShipSprite, layout, 0x04);
SHIP_FIELD(ShipSprite, x, 0x14);
SHIP_FIELD(ShipSprite, touchWidth, 0x1A);
SHIP_FIELD(ShipSprite, flags, 0x20);
SHIP_FIELD(ShipSprite, motion, 0x24);
SHIP_FIELD(ShipSprite, motionFlags, 0x2C);
SHIP_FIELD(ShipSprite, motionX, 0x38);
SHIP_FIELD(ShipSprite, receiver, 0x58);
SHIP_FIELD(ShipSprite, step, 0x5C);
SHIP_FIELD(ShipSprite, press, 0x6C);
SHIP_FIELD(ShipSprite, keyframe, 0xA4);
SHIP_FIELD(ShipSprite, done, 0xB4);
SHIP_FIELD(ShipSprite, id, 0xBC);
SHIP_FIELD(ShipSprite, sound, 0xC0);
SHIP_FIELD(ShipSprite, image, 0xC8);
SHIP_FIELD(ShipSprite, imageF4, 0xF4);
SHIP_FIELD(ShipSprite, attributes, 0x164);
SHIP_FIELD(ShipSprite, target, 0x16C);
SHIP_CHECK(sizeof(ShipSprite) == 0x170);
#define SHIP_SPRITE_SIZE 0x170         /* sizeof(ShipSprite), as an int */

/* The 0xD8-byte widget list (ConstructDisplayContainerB): the sprites of an
 * array are attached to it and move with it. */
typedef struct ShipList {
    SHIP_CONTROL_HEAD;
    unsigned char padC8[0xD8 - 0xC8];
} ShipList;
SHIP_FIELD(ShipList, motion, 0x24);
SHIP_FIELD(ShipList, step, 0x5C);
SHIP_FIELD(ShipList, keyframe, 0xA4);
SHIP_FIELD(ShipList, done, 0xB4);
SHIP_CHECK(sizeof(ShipList) == sizeof(SceneList));

/* The 0xC8-byte widget (ConstructDisplayObjectB); the screen uses one as
 * a timer for its tile animations and the shipped message. */
typedef struct ShipWidget {
    SHIP_CONTROL_HEAD;
} ShipWidget;
SHIP_FIELD(ShipWidget, timer, 0x0C);
SHIP_FIELD(ShipWidget, motion, 0x24);
SHIP_FIELD(ShipWidget, step, 0x5C);
SHIP_FIELD(ShipWidget, keyframe, 0xA4);
SHIP_FIELD(ShipWidget, done, 0xB4);
SHIP_FIELD(ShipWidget, sound, 0xC0);
SHIP_CHECK(sizeof(ShipWidget) == sizeof(SceneWidget));

/* The package preview (class CCase, vtable 020c209c; ConstructCaseBase
 * builds it, DestructCase destroys it, 0x2BC bytes): the case
 * with the creation's title, the description (DrawCaseText) and
 * 29 sprites (ShipScreen.caseSprites). Its virtual slot 20 releases its
 * resources. */
typedef struct ShipCase {
    unsigned char pad0[0x38];
    unsigned short unknown38;      /* 0x38 0x100 at setup */
    unsigned char pad3A[0x2B0 - 0x3A];
    void *receiver;                /* 0x2B0 */
    SceneCallback done;            /* 0x2B4 after StartWidgetFadeInAnimation */
} ShipCase;
SHIP_FIELD(ShipCase, unknown38, 0x38);
SHIP_FIELD(ShipCase, receiver, 0x2B0);
SHIP_FIELD(ShipCase, done, 0x2B4);
SHIP_CHECK(sizeof(ShipCase) == 0x2BC);

/* The saving window (MenuPromptSprite, wwdiy/menu_ui.h), placed at
 * (128, 116). StartSaveJob starts its animation; `done` runs when it
 * ends. */

/* StartSaveJob's second argument, by kind: the saving window
 * variant. Own creations 5/12/19, lessons 6/13/20, jobs 7/14/21. */
#define SHIP_SAVING_OWN 5
#define SHIP_SAVING_LESSON 6
#define SHIP_SAVING_JOB 7
#define SHIP_SAVING_KIND_STEP 7

/* The screen fade control is SceneFade (wwdiy/menu_ui.h). */
/* StartDisplayFade(&fade, SCENE_FADE_IN or SCENE_FADE_OUT, 16, n, 1);
 * this screen sets fade.engines to 16 (main) or 48 (both) before some fades
 * out. */
#define SHIP_FADE_FRAMES 16

/* The script panel (ConstructEventProc, DestructEventProc; 0x30C bytes,
 * JobScriptPanel in wwdiy/job_editor.h): set up only when
 * ResumeTutorialScript says a script runs. */
typedef struct ShipScriptPanel {
    unsigned char pad0[0x58];
    void *receiver;                /* 0x58 */
    unsigned char pad5C[0x114 - 0x5C];
    void *promptList;              /* 0x114 SceneBase.promptList */
    void *fade;                    /* 0x118 ShipScreen.fade */
    void *panel;                   /* 0x11C SceneBase.panel */
    unsigned char pad120[0x30C - 0x120];
} ShipScriptPanel;
SHIP_FIELD(ShipScriptPanel, promptList, 0x114);
SHIP_CHECK(sizeof(ShipScriptPanel) == 0x30C);

/* ---- The pages -----------------------------------------------------------
 * ShipScreen.page and nextPage. The pages are opened in order by the next
 * button (PressShipNext), which stores the page's choices in
 * the creation's header, and left backwards by the back button
 * (PressShipBack). */
enum ShipPage {
    SHIP_PAGE_START = 0,           /* before the first page (the intro) */
    SHIP_PAGE_PACKAGE = 1,         /* colour and shape: OpenShipPackagePage */
    SHIP_PAGE_LOGO = 2,            /* logo colour and style: OpenShipLogoPage */
    SHIP_PAGE_LOCK = 3,            /* import setting: ShowRecordScenePrompt_021e390c */
    SHIP_PAGE_DESCRIPTION = 4,     /* the keyboard: OpenTextPreviewEditor */
    SHIP_PAGE_SHIPPING = 5         /* the shipping animation (gShipPlaced) */
};
#define SHIP_COLORS 8
#define SHIP_SHAPES 9                  /* shapes[] has 9; the header value is taken % 8 */
#define SHIP_LOGO_STYLES 8
#define SHIP_LOCK_OPTIONS 2
#define SHIP_LOCK_FREE 0
#define SHIP_LOCK_LOCKED 1
/* The zoom (ShipScreen.zoom, 20.12): 1.0 normal, 2.0 while the case is
 * shown on the description page; it moves in SHIP_ZOOM_FRAMES steps. */
#define SHIP_ZOOM_NORMAL 0x1000
#define SHIP_ZOOM_CASE 0x2000
#define SHIP_ZOOM_FRAMES 8
/* conveyor[] holds SHIP_CONVEYOR_PAIRS pairs: [2i] the package (shape
 * animation), [2i + 1] the logo. */
#define SHIP_CONVEYOR_PAIRS 8

/* tilemaps[]: the shipping animation's screens (SetUpShipScreen_data_021e41c0),
 * loaded only when gShipPlaced is set. */
enum ShipTilemap {
    SHIP_TILEMAP_TCT0 = 0,         /* ShipTCT0.NSCR */
    SHIP_TILEMAP_TCT1 = 1,
    SHIP_TILEMAP_TCT2 = 2,
    SHIP_TILEMAP_TCT3 = 3,
    SHIP_TILEMAP_FIN0 = 4,         /* ShipFin0.NSCR */
    SHIP_TILEMAP_FIN1 = 5,
    SHIP_TILEMAP_TCB0 = 6,         /* ShipTCB0.NSCR */
    SHIP_TILEMAP_TCB1 = 7,
    SHIP_TILEMAP_TCB2 = 8,
    SHIP_TILEMAP_TCB3 = 9,
    SHIP_TILEMAP_TRUCK = 10,       /* ShipTruck.NSCR */
    SHIP_TILEMAPS = 11
};

/* Sprite array sizes and the cursor sprite after each choice row. */
#define SHIP_COLOR_SPRITES 9           /* 8 colours, [8] the cursor */
#define SHIP_COLOR_CURSOR 8
#define SHIP_SHAPE_SPRITES 10          /* 9 shapes, [9] the cursor */
#define SHIP_SHAPE_CURSOR 9
#define SHIP_LOGO_SPRITES 9            /* 8 styles, [8] the cursor */
#define SHIP_LOGO_CURSOR 8
#define SHIP_LOCK_SPRITES 3            /* free, locked, [2] the cursor */
#define SHIP_LOCK_CURSOR 2
#define SHIP_NAV_BUTTONS 3
/* navButtons[]. */
enum ShipNavButton {
    /* Only on the package page: hidden for lessons, disabled when the next
     * button leaves the page and on the lock page; probably quit
     * (QuitShipping). */
    SHIP_NAV_QUIT = 0,
    SHIP_NAV_BACK = 1,             /* hidden on the package page */
    SHIP_NAV_NEXT = 2              /* probably */
};
#define SHIP_PREVIEW_SPRITES 6
#define SHIP_FINALE_SPRITES 9
#define SHIP_CONVEYOR_SPRITES 16
#define SHIP_TRUCK_SPRITES 2
#define SHIP_SAVED_SPRITES 2
#define SHIP_CASE_SPRITES 29

typedef struct ShipScreen {
    SceneBase base;                          /* 0x00000 */
    /* 0x024C8 [0] Ship0.NCER / Ship0.NANR (the preview, the case, the
     * shipping animation), [1] Ship1.NCER / Ship1.NANR (the choice rows,
     * the buttons). The files are freed by ReleaseShipScreenResources. */
    SceneSpriteSet sprites[2];
    /* 0x024E8 MBaseBWindow0.NCGR (Menu/Misc): DrawPromptText draws each
     * page's instruction into it. */
    CanvasSurface windowImage;
    /* 0x02510 24 x 3 tiles: DrawWrappedMessage draws the import setting's
     * explanation into it and queues it to VRAM (target 23, 0x6B00). */
    CanvasSurface helpImage;
    BgLayer tilemaps[SHIP_TILEMAPS];         /* 0x02538 enum ShipTilemap */
    BgLayer windowTilemap;                   /* 0x02614 MBaseWindow2.NSCR, the prompt's frame */
    /* 0x02628 the package colours (layout SetUpShipScreen_data_021e47b0); the logo
     * colour uses the same row. */
    ShipList colorList;
    ShipSprite colors[SHIP_COLOR_SPRITES];   /* 0x02700 */
    ShipList shapeList;                      /* 0x033F0 layout data_ov016_021e5e88 */
    ShipSprite shapes[SHIP_SHAPE_SPRITES];   /* 0x034C8 */
    ShipList logoList;                       /* 0x04328 layout data_ov016_021e5c48 */
    /* 0x04400 the logo styles; their touch size comes from
     * SetUpShipScreen_data_021e41a6 by kind. */
    ShipSprite logos[SHIP_LOGO_SPRITES];
    ShipList lockList;                       /* 0x050F0 layout data_ov016_021e5990 */
    ShipSprite locks[SHIP_LOCK_SPRITES];     /* 0x051C8 */
    /* 0x05618 three buttons (layout data_ov016_021e58d0), enum ShipNavButton. */
    ShipList navList;
    ShipSprite navButtons[SHIP_NAV_BUTTONS]; /* 0x056F0 */
    /* 0x05B40 the package as chosen (layout SetUpShipScreen_data_021e43f0): [0]-[2]
     * the intro's sprites, [3] the shape, [4] the logo, [5] shown on the
     * lock page; [1]-[3] take the colour as palette. */
    ShipList previewList;
    ShipSprite preview[SHIP_PREVIEW_SPRITES]; /* 0x05C18 */
    /* 0x064B8 the shipping animation (layout SetUpShipScreen_data_021e4570): [1] the
     * shape and [2] the logo of the package; [3] and [4] move together
     * (LiftShipFinaleBox); [7] and [8] a second shape and logo. */
    ShipList finaleList;
    ShipSprite finale[SHIP_FINALE_SPRITES];  /* 0x06590 */
    ShipList conveyorList;                   /* 0x07280 */
    ShipSprite conveyor[SHIP_CONVEYOR_SPRITES]; /* 0x07358 SHIP_CONVEYOR_PAIRS pairs */
    ShipList list8A58;                       /* 0x08A58 layout SetUpShipScreen_data_021e4230 */
    ShipSprite sprite8B30[1];                /* 0x08B30 use unknown */
    /* 0x08CA0 probably the truck: it slides off to x -256 with sound 250
     * (layout SetUpShipScreen_data_021e42f0). */
    ShipList truckList;
    ShipSprite truck[SHIP_TRUCK_SPRITES];    /* 0x08D78 */
    /* 0x09058 a timer: the tile animations run on its motion's keyframes,
     * and it keeps the shipped message up for 300 frames. */
    ShipWidget timer;
    /* 0x09120 shown while the creation is saved, hidden when the saving
     * window ends (layout SetUpShipScreen_data_021e4370). */
    ShipList savedList;
    ShipSprite saved[SHIP_SAVED_SPRITES];    /* 0x091F8 */
    ShipCase packageCase;                    /* 0x094D8 */
    ShipSprite caseSprites[SHIP_CASE_SPRITES]; /* 0x09794 layout SetUpShipScreen_data_021e49f0 */
    MenuPromptSprite savingWindow;           /* 0x0C144 */
    SceneFade fade;                          /* 0x0C2D4 */
    ShipScriptPanel scriptPanel;             /* 0x0C3B0 */
    ShipHeader *creation;                    /* 0x0C6BC SaveManager.writeRecord */
    int page;                                /* 0x0C6C0 enum ShipPage */
    int nextPage;                            /* 0x0C6C4 the page opened when the transition ends */
    /* 0x0C6C8 the choices, loaded from the header (% 8) and written back
     * by the next button; -1 none. */
    int color;
    int shape;                               /* 0x0C6CC 0 for comics */
    int logoColor;                           /* 0x0C6D0 */
    int logoStyle;                           /* 0x0C6D4 */
    int lock;                                /* 0x0C6D8 SHIP_LOCK_* */
    /* 0x0C6DC set when the saving window ends; the conveyor waits for it. */
    unsigned char saveDone;
    unsigned char pad0C6DD[3];
    /* 0x0C6E0 counts the timer's keyframes in the tile animations, then
     * the conveyor pair shown next (0-7). */
    int animationStep;
    unsigned char pad0C6E4[0xC6E8 - 0xC6E4];
    int zoomTarget;                          /* 0x0C6E8 SHIP_ZOOM_* */
    int zoom;                                /* 0x0C6EC the BG scale (SetScrollScale) */
    int zoomStep;                            /* 0x0C6F0 added each frame */
    Keyboard keyboard;                       /* 0x0C6F4 the description page */
    /* 0x17D40 the virtual base: a subclass would put it elsewhere, so the
     * code finds it through vtable[-3]. */
} ShipScreen;
SHIP_FIELD(ShipScreen, sprites, 0x24C8);
SHIP_FIELD(ShipScreen, sprites[1], 0x24D8);
SHIP_FIELD(ShipScreen, windowImage, 0x24E8);
SHIP_FIELD(ShipScreen, helpImage, 0x2510);
SHIP_FIELD(ShipScreen, tilemaps, 0x2538);
SHIP_FIELD(ShipScreen, windowTilemap, 0x2614);
SHIP_FIELD(ShipScreen, colorList, 0x2628);
SHIP_FIELD(ShipScreen, colors, 0x2700);
SHIP_FIELD(ShipScreen, colors[SHIP_COLOR_CURSOR], 0x3280);
SHIP_FIELD(ShipScreen, shapeList, 0x33F0);
SHIP_FIELD(ShipScreen, shapes, 0x34C8);
SHIP_FIELD(ShipScreen, shapes[SHIP_SHAPE_CURSOR], 0x41B8);
SHIP_FIELD(ShipScreen, logoList, 0x4328);
SHIP_FIELD(ShipScreen, logos, 0x4400);
SHIP_FIELD(ShipScreen, logos[SHIP_LOGO_CURSOR], 0x4F80);
SHIP_FIELD(ShipScreen, lockList, 0x50F0);
SHIP_FIELD(ShipScreen, locks, 0x51C8);
SHIP_FIELD(ShipScreen, locks[SHIP_LOCK_CURSOR], 0x54A8);
SHIP_FIELD(ShipScreen, navList, 0x5618);
SHIP_FIELD(ShipScreen, navButtons, 0x56F0);
SHIP_FIELD(ShipScreen, previewList, 0x5B40);
SHIP_FIELD(ShipScreen, preview, 0x5C18);
SHIP_FIELD(ShipScreen, preview[3], 0x6068);
SHIP_FIELD(ShipScreen, finaleList, 0x64B8);
SHIP_FIELD(ShipScreen, finale, 0x6590);
SHIP_FIELD(ShipScreen, finale[7], 0x6FA0);
SHIP_FIELD(ShipScreen, conveyorList, 0x7280);
SHIP_FIELD(ShipScreen, conveyor, 0x7358);
SHIP_FIELD(ShipScreen, list8A58, 0x8A58);
SHIP_FIELD(ShipScreen, sprite8B30, 0x8B30);
SHIP_FIELD(ShipScreen, truckList, 0x8CA0);
SHIP_FIELD(ShipScreen, truck, 0x8D78);
SHIP_FIELD(ShipScreen, timer, 0x9058);
SHIP_FIELD(ShipScreen, timer.done, 0x910C);
SHIP_FIELD(ShipScreen, savedList, 0x9120);
SHIP_FIELD(ShipScreen, saved, 0x91F8);
SHIP_FIELD(ShipScreen, packageCase, 0x94D8);
SHIP_FIELD(ShipScreen, packageCase.done, 0x978C);
SHIP_FIELD(ShipScreen, caseSprites, 0x9794);
SHIP_FIELD(ShipScreen, savingWindow, 0xC144);
SHIP_FIELD(ShipScreen, savingWindow.sprite.done, 0xC1F8);
SHIP_FIELD(ShipScreen, fade, 0xC2D4);
SHIP_FIELD(ShipScreen, fade.done, 0xC388);
SHIP_FIELD(ShipScreen, fade.engines, 0xC39C);
SHIP_FIELD(ShipScreen, scriptPanel, 0xC3B0);
SHIP_FIELD(ShipScreen, creation, 0xC6BC);
SHIP_FIELD(ShipScreen, page, 0xC6C0);
SHIP_FIELD(ShipScreen, nextPage, 0xC6C4);
SHIP_FIELD(ShipScreen, color, 0xC6C8);
SHIP_FIELD(ShipScreen, shape, 0xC6CC);
SHIP_FIELD(ShipScreen, logoColor, 0xC6D0);
SHIP_FIELD(ShipScreen, logoStyle, 0xC6D4);
SHIP_FIELD(ShipScreen, lock, 0xC6D8);
SHIP_FIELD(ShipScreen, saveDone, 0xC6DC);
SHIP_FIELD(ShipScreen, animationStep, 0xC6E0);
SHIP_FIELD(ShipScreen, zoomTarget, 0xC6E8);
SHIP_FIELD(ShipScreen, zoom, 0xC6EC);
SHIP_FIELD(ShipScreen, zoomStep, 0xC6F0);
SHIP_FIELD(ShipScreen, keyboard, 0xC6F4);
SHIP_FIELD(ShipScreen, keyboard.onConfirm, 0x17D24);
SHIP_CHECK(sizeof(ShipScreen) == 0x17D40);
#define SHIP_VIRTUAL_BASE 0x17D40
/* The offset of a ShipScreen field, for code that addresses the scene as
 * bytes because member access compiles differently (each source says
 * where). */
#define SHIP_OFFSET(field) ((int)&((ShipScreen *)0)->field)
/* The field +0x1C of the virtual base, found through the offset in
 * vtable[-3]: the time of one frame (20.12), as in ov020 and ov007. */
#define SHIP_FRAME_TIME_OFFSET 0x1C

/* ---- The callback table --------------------------------------------------
 * gShipCallbacks (data_ov016_021e53f0, 65 entries): pointers to member
 * functions of the scene with adjustment 0; a stored copy has the
 * adjustment lowered by SCENE_CALLBACK_ADJUST (wwdiy/scene.h). Several
 * entries point to the same routine. The ones matched code stores: */
#define gShipCallbacks target_021e53f0
enum ShipCallback {
    SHIP_CB_MESSAGE_STEP = 2,      /* 021e25b4 StepShippedMessage */
    SHIP_CB_OPEN_FIRST_PAGE = 4,   /* 021e2688 HandleRecordScreenSelection */
    SHIP_CB_OPEN_PAGE_BACK = 9,    /* 021e2688 */
    SHIP_CB_FADE_IN_DONE = 11,     /* 021e27dc ResetWidgetMotion_021e27dc */
    SHIP_CB_OPEN_PAGE_NEXT = 13,   /* 021e2688 */
    SHIP_CB_BACK_TO_LOGO = 14,     /* 021e0ed0 OpenRecordSelectionAndHideControls */
    SHIP_CB_COLOR_PRESS = 15,      /* 021e1020 PressShipColor */
    SHIP_CB_BACK_TO_PACKAGE = 16,  /* 021e0ed0 */
    SHIP_CB_RETURN_TO_EDITOR = 41, /* 021e2834 SetWidgetSpriteAnimation */
    SHIP_CB_LOGO_COLOR_PRESS = 22, /* 021e10a0 PressShipLogoColor */
    SHIP_CB_FINALE_SCROLL = 23,    /* 021e1868 UpdateWidgetAbsoluteYAnimation */
    SHIP_CB_FINALE_LIFT_DONE = 25, /* 021e1b58 StartSceneWidgetPulse */
    SHIP_CB_NEXT_TO_LOGO = 26,     /* 021e0f70 UpdateSceneWidgetVisibility */
    SHIP_CB_FINALE_START = 27,     /* 021e1484 InitializeScenePulseLayers */
    SHIP_CB_MESSAGE_DONE = 28,     /* 021e25f0 UpdateControlCallbacks_021e25f0 */
    SHIP_CB_SHOW_MESSAGE = 30,     /* 021e242c ShowSceneRecordMessage */
    SHIP_CB_RETURN_LESSON = 31,    /* 021e2938 MarkField10Dirty_021e2938 */
    SHIP_CB_FINALE_END = 32,       /* 021e2344 UpdateSceneControls_021e2344 */
    SHIP_CB_TRUCK_GONE = 33,       /* 021e2268 FinishWidgetPairTransition */
    SHIP_CB_TRUCK_DRIVE = 34,      /* 021e21d0 SlideWidgetPairOffscreen */
    SHIP_CB_TRUCK_LOAD = 35,       /* 021e2140 StartWidgetPairTimer */
    SHIP_CB_TRUCK_ARRIVE = 36,     /* 021e2094 RestartAndShowControlAnimation */
    SHIP_CB_WAIT_SAVED = 37,       /* 021e2018 AssignNextWidgetPairAction */
    SHIP_CB_CONVEYOR_RUNNING = 38, /* 021e1fcc SetSceneCallbackClearPending */
    SHIP_CB_NEXT_PAIR = 39,        /* 021e1f44 ShowNextWidgetPair */
    SHIP_CB_FINALE_CONVEYOR = 40,  /* 021e1d6c CloseSceneWidgetPulse */
    SHIP_CB_KEYBOARD_OK = 42,      /* 021e0c18 CommitSceneRecordSelections */
    SHIP_CB_GO_TO_SHOP = 43,       /* 021e28bc SetRecordSelectionSceneMode */
    SHIP_CB_NEXT_TO_LOCK = 44,     /* 021e0f70 */
    SHIP_CB_INTRO_FIRST = 45,      /* 021e1258 ActivateSelectedSceneWidget_021e1258 */
    SHIP_CB_ZOOM_IN = 46,          /* 021e1188 ResetPositionAndScroll */
    SHIP_CB_FINALE_LIFT = 47,      /* 021e18f0 PlayTimedWidgetSequence */
    SHIP_CB_TILE_FRAME = 48,       /* 021e1d2c StepShipFinaleBackground */
    SHIP_CB_TOGGLE_TILE_FRAME = 51, /* 021e162c StepShipTruckBackground */
    SHIP_CB_FINALE_BOX = 52,       /* 021e1694 RestoreSceneWidgetPriorities */
    SHIP_CB_INTRO_SECOND = 53,     /* 021e1304 ActivateSelectedSceneWidget_021e1304 */
    SHIP_CB_INTRO_END = 54,        /* 021e13c4 UpdateControlCallbacks_021e13c4 */
    SHIP_CB_KEYBOARD_CHANGE = 56,  /* 021e1220 WriteEditedTextToControl */
    SHIP_CB_KEYBOARD_CANCEL = 57,  /* 021e0a94 DispatchSceneRecordAction */
    SHIP_CB_SAVED = 58,            /* 021e2948 SetFlagAndHideControl */
    SHIP_CB_SAVED_SETUP = 59,      /* 021e2948, stored by the setup */
    SHIP_CB_RETURN = 60,           /* 021e2938 MarkField10Dirty_021e2938 */
    SHIP_CB_ZOOM_OUT = 61          /* 021e11b4 ResetTouchStateAndScroll */
};
#define SHIP_CALLBACK_BYTES 8          /* sizeof(SceneCallback): byte offset = index * 8 */
/* Stores entry `index` of gShipCallbacks in a callback field. */
#define SHIP_SET_CALLBACK(field, index) do { \
    SceneCallback entry_ = gShipCallbacks[index]; \
    entry_.adjust -= SCENE_CALLBACK_ADJUST; \
    (field) = entry_; } while (0)

/* Sounds (PlaySoundEffect on SceneBase.sounds[0]). */
#define SHIP_SOUND_BOX 369             /* StartSceneWidgetPulse */
#define SHIP_SOUND_CONVEYOR 243        /* CloseSceneWidgetPulse */
#define SHIP_SOUND_TRUCK 250           /* SlideWidgetPairOffscreen */

#endif
