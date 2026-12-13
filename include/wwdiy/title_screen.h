/* The opening and title screen (ov000, scene mode 1): the Nintendo logo,
 * the opening scenes (Diamond City, Crygor Labs, Dr. Crygor and the
 * Super MakerMatic 21, with captions from bank 0x3C, MesgTitle.bmg) and the
 * title. Its graphics are the Op*, Title* and NintendoLogo* files of
 * Menu/Title. Leaving it goes to the main menu (scene mode 2).
 *
 * The scene runs a 16-step sequence (TitleScreen.sequence, steps 0-15,
 * func_ov000_021de96c, not matched yet); LayoutTitleScreen starts step 14
 * and LoadMenuTilePanels step 15, which UpdateIfStateActive jumps to from
 * any step but 0 and 15 (probably skipping the opening).
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. TITLE_SCREEN_FIELD checks each named field's
 * offset when a source includes this header. To add a field: split the pad
 * that covers its offset and add a check. C and C++ compatible; it
 * includes wwdiy/scene.h (and wwdiy/canvas.h through it) and wwdiy/menu_ui.h. */
#ifndef WWDIY_TITLE_SCREEN_H
#define WWDIY_TITLE_SCREEN_H
#include "wwdiy/scene.h"
#include "wwdiy/menu_ui.h"

#define TITLE_SCREEN_CAT2(a, b) a##b
#define TITLE_SCREEN_CAT(a, b) TITLE_SCREEN_CAT2(a, b)
#define TITLE_SCREEN_FIELD(type, field, offset) \
    typedef char TITLE_SCREEN_CAT(title_screen_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define TITLE_SCREEN_CHECK(condition) \
    typedef char TITLE_SCREEN_CAT(title_screen_check_, __LINE__)[(condition) ? 1 : -1]

#define SCENE_MODE_TITLE 1             /* ov000 */
#define SCENE_MODE_MAIN_MENU 2         /* ov001 */

/* Messages: bank 0x3C, MesgTitle.bmg. */
#define TITLE_MESSAGE_BANK 0x3C
#define TITLE_MESSAGE(index) (0x3C0000 + (index))
/* The captions: caption number n (1-based) shows message n - 1: 1 "Diamond
 * City", 2 "Crygor", 3 "Labs" (with "Crygor" in the second caption), 4
 * "Dr. Crygor", 5 "Super MakerMatic 21"; 6-10 are spoken lines. */
#define TITLE_CAPTION_LABS 3
#define TITLE_MESSAGE_CRYGOR 1

/* The files: data_ov000_021e2fec lists the character files of the 25
 * images, data_ov000_021e3158 the 39 tilemaps, data_ov000_021e2f9c the
 * palette files; LoadScreenGraphicsByIndex loads palette file `index` with
 * the start, offset and size (x 32) of record `index` of
 * data_ov000_021e2020 (12 bytes each). */
#define TITLE_IMAGES 25
#define TITLE_TILEMAPS 39
/* The panels (LoadTilePanelSmall and its variants): panel k shows tilemap
 * k with image data_ov000_021e1ee8[k] and palette data_ov000_021e1f84[k]. */
#define TITLE_PANEL_TITLE_TOP 0x25     /* main BG0 at step 15 */
#define TITLE_PANEL_TITLE_TOP_1 0x24   /* main BG1 at step 15 */
#define TITLE_PANEL_TITLE_BOTTOM 0x26  /* sub BG0 at step 15 */

/* The sequence steps (TitleScreen.sequence). */
#define TITLE_STEP_FIRST 0
#define TITLE_STEP_TITLE 14            /* LayoutTitleScreen */
#define TITLE_STEP_TITLE_PANELS 15     /* LoadMenuTilePanels */

/* The fade level: SetFadeLevelNegative clamps to -16..0, SetFadeLevelPositive
 * to 0..16, and both pass it to SetEditorInputParams with the layers. */
#define TITLE_FADE_MAX 16

/* The callback table data_ov000_021e2a20. */
enum TitleCallback {
    TITLE_CALLBACK_LEAVE = 0,      /* SetSpriteFrame2: requests the main menu */
    TITLE_CALLBACK_SKIP = 1        /* UpdateIfStateActive */
};

/* The screen fade control is SceneFade (wwdiy/menu_ui.h). */

/* A step sequence (ClearFiveWords, AdvanceSequenceCounter): each frame the
 * requested step, if any, becomes the step with its frames and time reset;
 * otherwise frames counts up and time adds the frame time. */
typedef struct TitleSequence {
    int step;                      /* +0x00 */
    int next;                      /* +0x04 the step to start, -1 none (0 after clearing) */
    int frames;                    /* +0x08 frames in the step */
    int time;                      /* +0x0C 20.12 ticks in the step */
    int previousTime;              /* +0x10 time of the frame before */
} TitleSequence;
TITLE_SCREEN_CHECK(sizeof(TitleSequence) == 0x14);

/* A 0x14-byte tilemap (ConstructSceneControlBase / DestructImageBufferC,
 * LoadScreenTilemap), as SceneBase.barTilemap. */
typedef struct TitleTilemap {
    unsigned char bytes[0x14];
} TitleTilemap;

/* A caption (ConstructMenuControl, 0xDC bytes: ConstructMenuControlBase,
 * vtable data_020c07b4; DestructControlWithVirtualCleanup): a control
 * holding text glyphs (BuildTextGlyphs). */
typedef struct TitleCaption {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0xD8 - 0x18];
    int unknownD8;                 /* 0xD8 0 at construction */
} TitleCaption;
TITLE_SCREEN_FIELD(TitleCaption, x, 0x14);
TITLE_SCREEN_FIELD(TitleCaption, unknownD8, 0xD8);
TITLE_SCREEN_CHECK(sizeof(TitleCaption) == 0xDC);

/* The 0xC8-byte widget at 0x91A0 (ConstructWidget_0200dcd0), the layout
 * of SceneWidget with the fields set at set-up named. */
typedef struct TitleWidget {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    unsigned short centerX;        /* 0x14 128 */
    unsigned short centerY;        /* 0x16 96 */
    unsigned char pad18[0x1A - 0x18];
    unsigned short center2X;       /* 0x1A 128 */
    unsigned short center2Y;       /* 0x1C 96 */
    unsigned char pad1E[0x24 - 0x1E];
    unsigned char motion[8];       /* 0x24 (DestroyMemberAt20) */
    unsigned char pad2C[0x58 - 0x2C];
    void *receiver;                /* 0x58 */
    unsigned char pad5C[0x6C - 0x5C];
    /* 0x6C a callback: TITLE_CALLBACK_SKIP, probably run on a touch or a
     * button press. */
    SceneCallback onPress;
    unsigned char pad74[0xC0 - 0x74];
    unsigned char sound[8];        /* 0xC0 a sound handle (DestroySoundHandle) */
} TitleWidget;
TITLE_SCREEN_FIELD(TitleWidget, centerX, 0x14);
TITLE_SCREEN_FIELD(TitleWidget, center2X, 0x1A);
TITLE_SCREEN_FIELD(TitleWidget, receiver, 0x58);
TITLE_SCREEN_FIELD(TitleWidget, motion, 0x24);
TITLE_SCREEN_FIELD(TitleWidget, onPress, 0x6C);
TITLE_SCREEN_FIELD(TitleWidget, sound, 0xC0);
TITLE_SCREEN_CHECK(sizeof(TitleWidget) == 0xC8);

/* The title sprites (TitleScreen.actors), as LayoutTitleScreen and
 * InitSceneDisplayResources use them. */
#define TITLE_ACTORS 36
#define TITLE_ACTOR_FIRST_LOGO 27      /* 27-32 shown at the title */
#define TITLE_PARTICLES 32

typedef struct TitleScreen {
    SceneBase base;                /* 0x0000 */
    /* 0x24C8 the files of the sprites: [0] Op.NCER/.NANR (the actors),
     * [1] Title.NCER/.NANR (the particles and the logo). */
    SceneSpriteSet sprites[2];
    CanvasSurface images[TITLE_IMAGES];      /* 0x24E8 */
    TitleTilemap tilemaps[TITLE_TILEMAPS];   /* 0x28D0 */
    void *fontFile;                /* 0x2BDC OrderFont16.NFTR */
    unsigned char font[8];         /* 0x2BE0 the captions' font (NNS_G2dFontInitAuto) */
    SceneList actorList;           /* 0x2BE8 (layout data_ov000_021e2110) */
    SceneSprite actors[TITLE_ACTORS];        /* 0x2CC0 */
    SceneList particleList;        /* 0x6080 */
    /* 0x6158 animations 3-11 in turn, placed off screen at (-32, -32). */
    SceneSprite particles[TITLE_PARTICLES];
    SceneList logoList;            /* 0x8F58 (layout data_ov000_021e1ea8) */
    SceneSprite logo[1];           /* 0x9030 */
    TitleWidget widget;            /* 0x91A0 */
    SceneFade fade;                /* 0x9268 */
    unsigned char pad9344[0x9644 - 0x9344];
    TitleCaption captions[2];      /* 0x9644 */
    TitleSequence sequence;        /* 0x97FC */
    int caption;                   /* 0x9810 the caption number shown last */
    /* 0x9814-0x981C ScrollIntroScreenLayers: x scroll = (scroll9814 -
     * scroll981C) >> 12 + 256, at most 256; y scroll = scroll9818 >> 12. */
    int scroll9814;
    int scroll9818;
    int scroll981C;
    int rowScroll;                 /* 0x9820 ScrollIntroBackgroundRows, 20.12 pixels */
    int unknown9824;
    int unknown9828;
    unsigned char unknown982C;
    unsigned char unknown982D;
    unsigned char pad982E[0x983A - 0x982E];
    unsigned char unknown983A;
    unsigned char unknown983B;
    /* 0x983C the scene's virtual base (ConstructResourceHandle); its field
     * +0x1C (probably the frame time) advances the sequence. */
    void *virtualBaseVtable;
    unsigned char virtualBase[0x9860 - 0x9840];
} TitleScreen;
TITLE_SCREEN_FIELD(TitleScreen, sprites, 0x24C8);
TITLE_SCREEN_FIELD(TitleScreen, sprites[1], 0x24D8);
TITLE_SCREEN_FIELD(TitleScreen, images, 0x24E8);
TITLE_SCREEN_FIELD(TitleScreen, tilemaps, 0x28D0);
TITLE_SCREEN_FIELD(TitleScreen, fontFile, 0x2BDC);
TITLE_SCREEN_FIELD(TitleScreen, actorList, 0x2BE8);
TITLE_SCREEN_FIELD(TitleScreen, actors, 0x2CC0);
TITLE_SCREEN_FIELD(TitleScreen, particleList, 0x6080);
TITLE_SCREEN_FIELD(TitleScreen, particles, 0x6158);
TITLE_SCREEN_FIELD(TitleScreen, logoList, 0x8F58);
TITLE_SCREEN_FIELD(TitleScreen, logo, 0x9030);
TITLE_SCREEN_FIELD(TitleScreen, widget, 0x91A0);
TITLE_SCREEN_FIELD(TitleScreen, fade, 0x9268);
TITLE_SCREEN_FIELD(TitleScreen, fade.done, 0x931C);
TITLE_SCREEN_FIELD(TitleScreen, captions, 0x9644);
TITLE_SCREEN_FIELD(TitleScreen, sequence, 0x97FC);
TITLE_SCREEN_FIELD(TitleScreen, sequence.time, 0x9808);
TITLE_SCREEN_FIELD(TitleScreen, caption, 0x9810);
TITLE_SCREEN_FIELD(TitleScreen, rowScroll, 0x9820);
TITLE_SCREEN_FIELD(TitleScreen, unknown982C, 0x982C);
TITLE_SCREEN_FIELD(TitleScreen, unknown983A, 0x983A);
TITLE_SCREEN_FIELD(TitleScreen, virtualBaseVtable, 0x983C);
TITLE_SCREEN_CHECK(sizeof(TitleScreen) == 0x9860);

#define gTitleCallbacks target_021e2a20    /* data_ov000_021e2a20 */

#endif
