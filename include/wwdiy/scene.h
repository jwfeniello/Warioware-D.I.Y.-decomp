/* The scene base class: the part every screen's scene object starts with.
 * ConstructSceneBaseControls (0x02035084) builds it; the scene constructors
 * of ov002, ov005, ov007, ov011, ov012, ov016-ov018, ov020 and ov027 call it
 * first. Its layout ends at 0x24C8, where a scene's own members start
 * (MicrogamePlay.sprites in wwdiy/microgame_play.h, the editors' fields in
 * their headers).
 *
 * Besides the scene's control (a second base class), the base holds a
 * prompt window with up to three buttons, drawn on main BG1 and opened and
 * closed by the step routines at 0x02035e38-0x02037180, and a message bar
 * at the bottom of the sub screen. Field notes: docs/microgame_engine.md,
 * "The scene base".
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. SCENE_FIELD checks each named field's offset when
 * a source includes this header. C and C++ compatible, plain C types only;
 * it includes wwdiy/canvas.h. */
#ifndef WWDIY_SCENE_H
#define WWDIY_SCENE_H
#include "wwdiy/canvas.h"

#define SCENE_CAT2(a, b) a##b
#define SCENE_CAT(a, b) SCENE_CAT2(a, b)
#define SCENE_FIELD(type, field, offset) \
    typedef char SCENE_CAT(scene_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define SCENE_CHECK(condition) \
    typedef char SCENE_CAT(scene_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Display globals (main binary) -------------------------------------
 * Scenes draw on both screens through these. Names are proposals. */
/* gScreens: the settings of the two screens, [0] main and [1] sub
 * engine, 0x128 bytes each. */
typedef struct ScreenSettings {
    unsigned char pad0[4];
    /* 0x04 the brightness (0 to -8, the BLDY of `blend` mode 2) of the
     * screen BEFORE this one: the last field of a screen's settings lies in
     * the next record, see `blend`. */
    int previousBrightness;
    /* 0x08 of the sub screen: its BG mode; of the main screen: whether BG0 is
     * 2D or 3D (DisplaySettings in wwdiy/system.h). */
    int subBgMode;
    int brightness;                /* 0x0C master brightness, -16 to 16: not 0 while the
                                    *      screen fades (the intros can't be skipped then) */
    /* 0x10 the visible layers, as DISPCNT bits 8-12 (1 BG0, 4 BG2, 8 BG3,
     * 0x10 OBJ): 0x1D in play, 0x10 while paused, 0x11 in the set intro. */
    int layers;
    /* 0x14 The BGs, as ApplyDisplaySettings passes them to the NitroSDK's
     * G2_SetBG...Control: the size (of BG2 and BG3 one for each kind, the BG
     * mode picks which is used), 16 or 256 colours, and the blocks of video
     * memory with the map (2 KB) and the tiles (16 KB; GetGraphicsTileBase). */
    int bg0ScreenSize;
    int bg0ColorMode;
    int bg0ScreenBase;
    int bg0CharBase;               /* 0x20 */
    int bg1ScreenSize;
    int bg1ColorMode;
    int bg1ScreenBase;
    int bg1CharBase;               /* 0x30 */
    int bg2TextSize;
    int bg2AffineSize;
    int bg2ExtendedSize;
    int bg2ColorMode;
    int bg2ScreenBase;
    int bg2CharBase;               /* 0x48 4 in play */
    int bg3TextSize;
    int bg3AffineSize;
    int bg3BitmapSize;
    int bg3ColorMode;
    int bg3ScreenBase;
    int bg3CharBase;               /* 0x60 6 in play */
    /* 0x64 the priorities of BG0-BG3 (0 in front; ApplyDisplaySettings writes
     * them to the BG control registers). The staff roll swaps 2 and 3 between
     * BG0 and BG2 as its layers swap. */
    int bgPriority[4];
    unsigned char bgAffine[2][0x20]; /* 0x74 BG2 and BG3: DisplayAffine in wwdiy/system.h */
    int bgScroll[4][2];            /* 0xB4 x and y of BG0-BG3 */
    /* 0xD4 the display windows' rectangles in pixels: window 0, window 1,
     * each {left, top, right, bottom} (ov016 SetShipPageWindow,
     * the mask code (MenuDisplayWindows in wwdiy/menu_ui.h), the shelf's
     * ScrollCase). */
    int windows[2][4];
    /* 0xF4 the layers shown inside window 0, as DISPCNT bits like `layers`
     * (ov016 writes 31). */
    int windowInside;
    unsigned char windowInsideEffect; /* 0xF8 nonzero: the colour effect also works inside window 0 */
    unsigned char padF9[0x10C - 0xF9]; /* 0xFC and 0x100 the same for window 1 (see MenuDisplayWindows) */
    int windowOutside;             /* 0x10C the layers shown outside the windows (ov016: 15 or 11) */
    unsigned char windowOutsideEffect; /* 0x110 nonzero: the colour effect works outside the windows */
    unsigned char pad111[0x114 - 0x111];
    int windowEnable;              /* 0x114 bit 0 window 0, bit 1 window 1 */
    /* 0x118 probably the colour effect registers (BLDCNT, BLDALPHA): the
     * mode (ov011 writes 1, the mask 2), the two layer masks at 0x11C and
     * 0x120 and the first weight at 0x124; ov011 writes the second weight
     * (the two add up to 16) at 0x128, past this record, so the records
     * probably do not start exactly at gScreens (see MenuDisplayWindows). */
    int blend[4];
} ScreenSettings;
SCENE_FIELD(ScreenSettings, brightness, 0x0C);
SCENE_FIELD(ScreenSettings, layers, 0x10);
SCENE_FIELD(ScreenSettings, bg0CharBase, 0x20);
SCENE_FIELD(ScreenSettings, bg1CharBase, 0x30);
SCENE_FIELD(ScreenSettings, bg2CharBase, 0x48);
SCENE_FIELD(ScreenSettings, bg3CharBase, 0x60);
SCENE_FIELD(ScreenSettings, bgPriority, 0x64);
SCENE_FIELD(ScreenSettings, bgScroll, 0xB4);
SCENE_FIELD(ScreenSettings, windows, 0xD4);
SCENE_FIELD(ScreenSettings, windowInside, 0xF4);
SCENE_FIELD(ScreenSettings, windowOutside, 0x10C);
SCENE_FIELD(ScreenSettings, windowEnable, 0x114);
SCENE_FIELD(ScreenSettings, blend, 0x118);
SCENE_CHECK(sizeof(ScreenSettings) == 0x128);
#define SCREEN_MAIN 0
#define SCREEN_SUB 1
#define SCREEN_LAYER_BG0 0x01
#define SCREEN_LAYER_BG2 0x04
#define SCREEN_LAYER_BG3 0x08
#define SCREEN_LAYER_OBJ 0x10
/* ScreenSettings.windows[i] */
#define SCREEN_WINDOW_LEFT 0
#define SCREEN_WINDOW_TOP 1
#define SCREEN_WINDOW_RIGHT 2
#define SCREEN_WINDOW_BOTTOM 3

/* gPalettes: the palette buffers, [screen * 2 + (OBJ ? 1 : 0)]. The array has
 * seven (that many are destroyed at exit); the last three are separate uses.
 * (GetPaletteIndexForTarget turns VRAM target flags into the index:
 * main BG 0, sub BG 2). Colour 0 of a BG palette is the backdrop. */
typedef struct PaletteBuffer {
    int unknown0;
    unsigned short *colors;        /* 0x04 */
    int unknown8;
} PaletteBuffer;
SCENE_CHECK(sizeof(PaletteBuffer) == 0xC);
#define PALETTE_MAIN_BG 0
#define PALETTE_MAIN_OBJ 1
#define PALETTE_SUB_BG 2
#define PALETTE_SUB_OBJ 3
#define PALETTE_BACKDROP 0         /* colour index */

/* gBgLayers: eight BG layers, probably [screen * 4 + BG]: ov020 sets
 * `visible` on 0, 2, 3, 4, 6 and 7, the BGs of ScreenSettings.layers 0x1D.
 * Each is a tilemap: the tilemap routines (FillTilemapRange,
 * CopyTilemapRectangle, DrawTiledWindow) take them as their destination. */
typedef struct BgLayer {
    /* 0x00 the tilemap class's vtable (gTilemapVtable, ConstructTilemap);
     * the tilemap routines are in wwdiy/widget.h (Tilemap). */
    int unknown0;
    void *cells;                   /* 0x04 the screen data (NNS_G2dMapScrToCharText) */
    unsigned short size;           /* 0x08 bytes of `cells` (AllocTilemapBuffer) */
    unsigned short width;          /* 0x0A in tiles (DrawTiledWindow, on its source) */
    unsigned short height;         /* 0x0C */
    unsigned short format;         /* 0x0E TILEMAP_TEXT or TILEMAP_AFFINE (wwdiy/widget.h) */
    /* 0x10 set: UploadTilemapCells copies `cells` to the BG's screen base
     * every frame (UploadBgLayers, from RunSceneLoop). */
    unsigned char visible;
    unsigned char pad11[3];
} BgLayer;
SCENE_FIELD(BgLayer, cells, 0x04);
SCENE_FIELD(BgLayer, size, 0x08);
SCENE_FIELD(BgLayer, width, 0x0A);
SCENE_FIELD(BgLayer, visible, 0x10);
SCENE_CHECK(sizeof(BgLayer) == 0x14);

/* The code also loads the addresses of some elements directly, which the
 * build links as symbols of their own; they are declared apart so that the
 * relocations stay the same. */
#define gScreens target_020c94f4         /* data_020c94f4 */
#define gPalettes target_021a0a6c        /* data_021a0a6c, [PALETTE_MAIN_BG] */
#define gMainObjPalette target_021a0a78  /* gPalettes[PALETTE_MAIN_OBJ] */
#define gSubBgPalette target_021a0a84    /* gPalettes[PALETTE_SUB_BG] */
#define gSubObjPalette target_021a0a90   /* gPalettes[PALETTE_SUB_OBJ] */
#define gBgLayers target_021a0ad0        /* data_021a0ad0, main BG0 */
#define gMainBg1 target_021a0ae4         /* gBgLayers[1]: the prompt window */
#define gMainBg2 target_021a0af8         /* gBgLayers[2] */
#define gMainBg3 target_021a0b0c         /* gBgLayers[3] */
#define gSubBg0 target_021a0b20          /* gBgLayers[4] */
#define gSubBg1 target_021a0b34          /* gBgLayers[5]: the message bar text */
#define gSubBg2 target_021a0b48          /* gBgLayers[6]: the message bar */
/* gFont: the NitroSystem font (NNSG2dFont) the scene texts are
 * drawn with: the prompt, the message bar, sprite texts. */
#define gFont target_021a0a38
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char gFont[];
extern ScreenSettings gScreens[2];
extern PaletteBuffer gPalettes[7];
extern PaletteBuffer gMainObjPalette, gSubBgPalette, gSubObjPalette;
extern BgLayer gBgLayers[8];
extern BgLayer gMainBg1, gMainBg2, gMainBg3, gSubBg0, gSubBg1, gSubBg2;
#ifdef __cplusplus
}
#endif

/* ---- Callbacks -----------------------------------------------------------
 * A C++ pointer to a member function, as the ARM C++ ABI stores it: the
 * function and the `this` adjustment, doubled. The scene's callbacks run on
 * its control (scene + 0x38, `receiver`), so a stored copy of an entry of a
 * callback table has the adjustment lowered by 2 * 0x38 =
 * SCENE_CALLBACK_ADJUST, which brings `this` back to the scene. Both words
 * 0 (gNoCallback) is the empty callback. Sources that call one cast it to
 * a pointer-to-member type of their own. */
typedef union SceneCallback {
    struct {
        int function;
        int adjust;
    };
    int words[2];
} SceneCallback;
#define SCENE_CALLBACK_ADJUST 0x70

/* gSceneSteps: the main binary's callback table for the scene base (53
 * entries). The ones the prompt and message bar code stores: */
enum SceneStep {
    SCENE_STEP_UPDATE_BAR = 2,           /* 02037438 UpdateMessageBar */
    SCENE_STEP_PRESS_THIRD = 3,          /* 02036108: three-button window, button 3 */
    /* 02037180 ClosePromptSingleAlt, a copy of SCENE_STEP_CLOSE_SINGLE;
     * CancelPromptWindow (0x020387d4) starts it
     * (MENU_SCENE_STEP_CLOSE_SINGLE_ALT in wwdiy/menu_ui.h). */
    SCENE_STEP_CLOSE_SINGLE_ALT = 7,
    SCENE_STEP_PRESS_SECOND = 9,         /* 020360ac: button 2 */
    SCENE_STEP_BG_SCROLL_1E4 = 12,       /* 0200fbd8 ScrollSubBg1WithObject */
    SCENE_STEP_DRAW_BAR_TEXT = 13,       /* 0203724c DrawMessageBarText */
    SCENE_STEP_PRESS_FIRST = 20,         /* 02036050: button 1 */
    SCENE_STEP_BG_SCROLL_C4 = 21,        /* 0200fba4 ScrollMainBg2WithObject */
    SCENE_STEP_BG_SCROLL_1EC = 24,       /* 0200fc0c ScrollSubBg2WithObject */
    SCENE_STEP_OPEN_CHOICE_2 = 25,       /* 02036574: buttons 2 and 3 */
    SCENE_STEP_OPEN_SINGLE_B = 26,       /* 02036f60: button 6 */
    SCENE_STEP_OPEN_PLAIN = 29,          /* 02037090: no buttons */
    SCENE_STEP_OPEN_SINGLE_A = 31,       /* 02036d64: button 5 */
    SCENE_STEP_OPEN_CHOICE_3 = 32,       /* 020366d8: buttons 2, 3 and 4 */
    SCENE_STEP_OPEN_PAIR = 34,           /* 02036278: buttons 0 and 1 */
    SCENE_STEP_CLOSE_CHOICE_SECOND = 35, /* 02036af0: then onSecond */
    SCENE_STEP_REFRESH_TILES = 36,       /* 020373f0 ClearPendingBarText */
    SCENE_STEP_CLOSE_CHOICE_THIRD = 37,  /* 02036c98: then onThird */
    SCENE_STEP_CLOSE_CHOICE_FIRST = 38,  /* 02036948: then onFirst */
    SCENE_STEP_CLOSE_SINGLE = 39,        /* 02036e94: then onClose */
    SCENE_STEP_CONFIRM_THIRD = 40,       /* 02036bbc */
    SCENE_STEP_CONFIRM_SECOND = 41,      /* 02036a14 */
    SCENE_STEP_CONFIRM_FIRST = 42,       /* 0203686c */
    SCENE_STEP_CLOSE_PAIR_SECOND = 43,   /* 020364a8: then onSecond */
    SCENE_STEP_CLOSE_PAIR_FIRST = 44     /* 020363dc: then onFirst */
};
#define gSceneSteps target_020c1478      /* data_020c1478 */
/* gNoCallback, the empty callback; each source declares it with the type
 * it stores it as. */
#define gSceneNoCallback target_020bfc00
#ifdef __cplusplus
extern "C" {
#endif
extern SceneCallback gSceneSteps[];
#ifdef __cplusplus
}
#endif

/* ---- Controls ------------------------------------------------------------
 * The control classes the base is built of. They share a vtable, a position
 * at 0x14, flags at 0x20 and a receiver with callbacks at 0x58 (the same
 * classes as PlayWidget and PlayList in wwdiy/microgame_play.h). */

/* Control flag bit 7 (flags at 0x20): the prompt sets it on its buttons once
 * one is pressed and clears it when a window opens; probably locks input. */
#define SCENE_CONTROL_LOCKED 0x80

/* The 0xC8-byte widget (ConstructDisplayObjectB; its destructor frees
 * `motion` and `sound`). */
typedef struct SceneWidget {
    void *vtable;
    unsigned char pad4[0x20 - 0x4];
    unsigned char flags;           /* 0x20 SCENE_CONTROL_LOCKED */
    unsigned char pad21[0x24 - 0x21];
    unsigned char motion[8];       /* 0x24 its animation (DestructMotion) */
    unsigned char pad2C[0x58 - 0x2C];
    void *receiver;                /* 0x58 */
    SceneCallback step;            /* 0x5C called every frame while set */
    unsigned char pad64[0xA4 - 0x64];
    SceneCallback callbackA4;      /* 0xA4 DrawMessageBarText sets it; meaning unknown */
    unsigned char padAC[0xB4 - 0xAC];
    SceneCallback done;            /* 0xB4 called when its animation ends */
    unsigned char padBC[0xC0 - 0xBC];
    unsigned char sound[8];        /* 0xC0 a sound handle (DestructSoundPlayer) */
} SceneWidget;
SCENE_FIELD(SceneWidget, flags, 0x20);
SCENE_FIELD(SceneWidget, motion, 0x24);
SCENE_FIELD(SceneWidget, step, 0x5C);
SCENE_FIELD(SceneWidget, callbackA4, 0xA4);
SCENE_FIELD(SceneWidget, done, 0xB4);
SCENE_CHECK(sizeof(SceneWidget) == 0xC8);

/* The 0xD8-byte widget list (ConstructDisplayContainerB,
 * DestructDisplayContainer): it draws and updates the controls attached
 * to it (AddDisplayChild). Its virtual slot 9 releases them. */
typedef struct SceneList {
    void *vtable;
    unsigned char pad4[0xC - 0x4];
    int timer;                     /* 0x0C 20.12 ticks; the prompt counts its frames in it */
    unsigned char pad10[0x20 - 0x10];
    unsigned char flags;           /* 0x20 SCENE_CONTROL_LOCKED */
    unsigned char flag21 : 1;      /* 0x21 bit 0, set for the prompt list (meaning unknown) */
    unsigned char flags21 : 7;
    unsigned char pad22[0x58 - 0x22];
    void *receiver;                /* 0x58 the object the callbacks run on */
    SceneCallback step;            /* 0x5C called every frame while set */
    unsigned char pad64[0xB4 - 0x64];
    SceneCallback done;            /* 0xB4 */
    unsigned char padBC[0xC0 - 0xBC];
    unsigned char sound[8];        /* 0xC0 a sound handle (PlaySoundEffect, MenuList.sound) */
    unsigned char padC8[0xD8 - 0xC8];
} SceneList;
SCENE_FIELD(SceneList, timer, 0x0C);
SCENE_FIELD(SceneList, flags, 0x20);
SCENE_FIELD(SceneList, receiver, 0x58);
SCENE_FIELD(SceneList, step, 0x5C);
SCENE_FIELD(SceneList, sound, 0xC0);
SCENE_CHECK(sizeof(SceneList) == 0xD8);

/* The 0x170-byte sprite widget (ConstructSpriteB,
 * DestructSprite), PlayWidget in wwdiy/microgame_play.h. */
typedef struct SceneSprite {
    void *vtable;
    unsigned char pad4[0x14 - 0x4];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0x20 - 0x18];
    unsigned char flags;           /* 0x20 SCENE_CONTROL_LOCKED */
    unsigned char pad21[0x24 - 0x21];
    unsigned char motion[8];       /* 0x24 its keyframe animation (StartWidgetMotion) */
    unsigned char pad2C[0x5C - 0x2C];
    SceneCallback step;            /* 0x5C called every frame while set */
    unsigned char pad64[0x6C - 0x64];
    SceneCallback press;           /* 0x6C called with the sprite when it is touched */
    unsigned char pad74[0xBC - 0x74];
    unsigned char id;              /* 0xBC */
    unsigned char padBD[0xC8 - 0xBD];
    unsigned char image[0x164 - 0xC8]; /* 0xC8 the sprite image (GetSpriteTileNumber) */
    /* 0x164 OAM attribute 2: bits 10-11 the priority, 12-15 the palette. */
    unsigned short attributes;
    unsigned char pad166[0x16C - 0x166];
    /* 0x16C VRAM target flags (GRAPHICS_* of wwdiy/canvas.h): the engine
     * bits pick main or sub OBJ VRAM. */
    short target;
    unsigned char pad16E[0x170 - 0x16E];
} SceneSprite;
SCENE_FIELD(SceneSprite, y, 0x16);
SCENE_FIELD(SceneSprite, flags, 0x20);
SCENE_FIELD(SceneSprite, motion, 0x24);
SCENE_FIELD(SceneSprite, step, 0x5C);
SCENE_FIELD(SceneSprite, press, 0x6C);
SCENE_FIELD(SceneSprite, id, 0xBC);
SCENE_FIELD(SceneSprite, image, 0xC8);
SCENE_FIELD(SceneSprite, attributes, 0x164);
SCENE_FIELD(SceneSprite, target, 0x16C);
SCENE_CHECK(sizeof(SceneSprite) == 0x170);
#define SCENE_SPRITE_PRIORITY_MASK 0x0C00
#define SCENE_SPRITE_PRIORITY_SHIFT 10
/* OBJ character VRAM of the two engines, 0x80 bytes an OBJ tile. */
#define SCENE_MAIN_OBJ_VRAM 0x06400000
#define SCENE_SUB_OBJ_VRAM 0x06600000
#define SCENE_OBJ_TILE_BYTES 128

/* NitroSystem's text canvases (NNSG2dCharCanvas, NNSG2dTextCanvas): the
 * message bar keeps one of each. */
typedef struct SceneCharCanvas {
    unsigned char *characters;     /* 0x00 */
    int width;                     /* 0x04 in characters */
    int height;
    unsigned char colorBits;       /* 0x0C */
    unsigned char pad0D[3];
    unsigned int layout;           /* 0x10 */
    const void *methods;           /* 0x14 */
} SceneCharCanvas;
SCENE_CHECK(sizeof(SceneCharCanvas) == 0x18);
typedef struct SceneTextCanvas {
    SceneCharCanvas *canvas;
    const void *font;
    int horizontalSpacing;
    int verticalSpacing;
} SceneTextCanvas;
SCENE_CHECK(sizeof(SceneTextCanvas) == 0x10);

/* Two files loaded together: LoadCellBankFile stores its result
 * in `palette` and returns the file's heap block, LoadAnimationBankFile
 * likewise for `characters`; widgets take the pair in SetSpriteAnimParams
 * (PlaySpriteSet in wwdiy/microgame_play.h). */
typedef struct SceneSpriteSet {
    void *files[2];                /* +0x0 heap blocks, freed by DestroySceneWidgetResources */
    int cells;                   /* +0x8 */
    int animations;                /* +0xC */
} SceneSpriteSet;
SCENE_CHECK(sizeof(SceneSpriteSet) == 0x10);

/* ---- The prompt window ---------------------------------------------------
 * A window drawn into main BG1 (gBgLayers[1]) from a frame tilemap, which
 * opens and closes as a growing or shrinking shape (SetCircleWindow), with
 * a message and up to three buttons, all from SceneBase.promptButtons:
 *
 *   pair    buttons 0 and 1; ChoosePromptPairFirst (first) and
 *           _02035f44 (second) are their handlers
 *   choice  buttons 2 and 3, or 2, 3 and 4; pressing one runs
 *           SCENE_STEP_PRESS_*, then SCENE_STEP_CONFIRM_*, whose confirm
 *           callback can keep the window open
 *   single  button 5 or button 6; ChoosePromptSingle
 *   plain   no buttons
 *
 * Each closes by shrinking the window and then calls the callback of the
 * button chosen (onFirst, onSecond, onThird, or onClose for single). */
enum ScenePromptButton {
    PROMPT_PAIR_FIRST = 0,
    PROMPT_PAIR_SECOND = 1,
    PROMPT_CHOICE_FIRST = 2,
    PROMPT_CHOICE_SECOND = 3,
    PROMPT_CHOICE_THIRD = 4,       /* placed 20 pixels below the other two */
    PROMPT_SINGLE_A = 5,
    PROMPT_SINGLE_B = 6
};
#define PROMPT_BUTTONS 7
/* The buttons sit this many pixels above the bottom edge of the window
 * ((promptY + promptHeight) * 8 - 20); a three-button window puts the first
 * row twice as high. */
#define PROMPT_BUTTON_RISE 20
#define PROMPT_CHOICE_ROW 20
/* The prompt's text is mapped into BG1 with palette 13 (NNS_G2dMapScrToCharText),
 * on a 32-character-wide screen. */
#define PROMPT_TEXT_PALETTE 13
#define PROMPT_SCREEN_WIDTH 32
/* Sounds played on sounds[0] when a button is chosen, before closeSound. */
#define PROMPT_SOUND_PAIR_FIRST 8
#define PROMPT_SOUND_PAIR_SECOND 6
#define PROMPT_SOUND_CHOSEN 7

/* ---- The message bar -----------------------------------------------------
 * Rows 20-23 of the sub screen (InitializePromptTextLayers): BG2 shows
 * barImages[0], 27 x 3 tiles at (4, 21) (FillTilemapSequence, palette 13,
 * first tile 0x10), framed by the 32 x 4-tile barTilemap; BG1 shows
 * barImages[1] the same way from tile 0x70. */
#define BAR_COLUMNS 27
#define BAR_ROWS 3
#define BAR_TOP_ROW 20
#define BAR_ALTERNATE_ROWS 4       /* barTilemap row of the alternate frame */
#define BAR_PALETTE 13
/* VRAM target and offset of barImages[1]: sub engine, BG, BG1 (canvas.h). */
#define BAR_TEXT_TARGET (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1)
#define BAR_TEXT_VRAM 0xE00

/* ---- The help text -------------------------------------------------------
 * SceneBase.helpText (0x22E4, 0x54 bytes): a scrolling line of help text
 * on the sub screen, used by the shop (ov002), the MakerMatic (ov008) and
 * the maker screens ov012-ov015. InitHelpText (main) builds it
 * (the function name is a guess from before), RestartHelpText restarts
 * it, SetHelpText and SetHelpTextAndRestart set a new text and
 * SetupHelpTextLayer probably sets where it is drawn. Sources reach the
 * fields through SCENE_HELP_TEXT. */
/* Fields from the main binary's code at 0x02016fac-0x020176c4
 * (InitHelpText, SetupHelpTextLayer, ScrollHelpText,
 * FillHelpTextAhead, RestartHelpText, DrawNextHelpTextCharacter): the text is drawn a
 * character at a time into a 512-pixel-wide BG just ahead of the visible
 * part while the BG scrolls left, and starts again after 12 blank
 * columns. */
typedef struct SceneHelpText {
    unsigned int target;           /* +0x00 VRAM target flags of the BG (GRAPHICS_BG | BG number | engine) */
    const void *font;              /* +0x04 NNSG2dFont (GetTextMaxLineWidth) */
    SceneCharCanvas charCanvas;    /* +0x08 over the BG's characters, 64 tiles wide */
    SceneTextCanvas textCanvas;    /* +0x20 on charCanvas with `font` */
    int scroll;                    /* +0x30 BG x scroll, 20.12, wraps at 512 pixels */
    int penX;                      /* +0x34 x of the next character in the BG, 0-511 */
    int color;                     /* +0x38 text colour; control code 0x1A changes it */
    int speed;                     /* +0x3C added to `scroll` per step (AdvanceScroll) */
    const char *text;              /* +0x40 the text shown (GetMessageString) */
    const char *nextText;          /* +0x44 taken over by AdvanceScroll at the end of a pass */
    /* +0x48 byte index of the next character in `text`; negative: blank
     * 32-pixel columns still to draw after the end (-12 at the end) */
    int textIndex;
    int heightTiles;               /* +0x4C height of the text area */
    /* +0x50 set after the text is changed. Probably clear while nextText
     * waits: then, once `finished` is set, FillHelpTextAhead draws
     * nothing more and ScrollHelpText takes nextText and sets this again. */
    unsigned char changed;
    unsigned char finished;        /* +0x51 set when a pass of the text has ended */
    unsigned char pad52[0x54 - 0x52];
} SceneHelpText;
SCENE_FIELD(SceneHelpText, font, 0x04);
SCENE_FIELD(SceneHelpText, charCanvas, 0x08);
SCENE_FIELD(SceneHelpText, textCanvas, 0x20);
SCENE_FIELD(SceneHelpText, scroll, 0x30);
SCENE_FIELD(SceneHelpText, speed, 0x3C);
SCENE_FIELD(SceneHelpText, text, 0x40);
SCENE_FIELD(SceneHelpText, textIndex, 0x48);
SCENE_FIELD(SceneHelpText, heightTiles, 0x4C);
SCENE_FIELD(SceneHelpText, changed, 0x50);
SCENE_FIELD(SceneHelpText, finished, 0x51);
SCENE_CHECK(sizeof(SceneHelpText) == 0x54);
/* SceneHelpText: the BG width the scroll and penX wrap at, the width of a
 * blank column, and the blank columns after each pass. */
#define HELP_TEXT_WIDTH 512
#define HELP_TEXT_COLUMN 32
#define HELP_TEXT_END_COLUMNS 12

typedef struct SceneBase {
    void *vtable;                  /* 0x0000 set from the vtable table the derived class passes */
    unsigned char pad4[0x10 - 0x4];
    /* 0x0010 probably the scene manager: ov020 and ov019 pass it to
     * ReturnToPreviousScene (MicrogamePlay.manager, MicrogameEditor.sceneManager). */
    void *manager;
    unsigned char pad14[0x38 - 0x14];
    /* 0x0038 the scene's control: a second base class (a widget list, vtable
     * vtable_IMenuBase_020c19f8, ConstructDisplayContainer). `receiver` points here, and
     * the scene's widgets are attached to it. */
    SceneList control;
    SceneSpriteSet sprites;        /* 0x0110 the prompt buttons' sprites */
    unsigned char sounds[2][8];    /* 0x0120 sound handles; [0] plays the prompt sounds */
    /* 0x0130 the prompt window on main BG1, in tiles. */
    short promptX;
    short promptY;
    unsigned short promptWidth;
    unsigned short promptHeight;
    /* 0x0138 the area the prompt's text is mapped to, in tiles. */
    short textX;
    short textY;
    unsigned short textWidth;
    unsigned short textHeight;
    /* 0x0140 the tilemap the window's border and inside are copied from
     * (DrawTiledWindow, SetCircleWindow). */
    void *promptTiles;
    int promptMessage;             /* 0x0144 the message drawn into the window; 0 none */
    unsigned short textFirstTile;  /* 0x0148 the BG1 character the text starts at */
    unsigned char pad14A[2];
    int textTop;                   /* 0x014C the text is drawn at y textTop + 1 (DrawPromptWindowText) */
    /* 0x0150 a control shown while the window is open and hidden when a
     * button is chosen; null for none. */
    void *promptControl;
    void *receiver;                /* 0x0154 the object the callbacks run on: &control */
    SceneCallback onClose;         /* 0x0158 after a single-button window closes */
    SceneCallback onFirst;         /* 0x0160 after the window closes, first button chosen */
    SceneCallback onSecond;        /* 0x0168 second button */
    SceneCallback onThird;         /* 0x0170 third button */
    SceneCallback onOpen;          /* 0x0178 once the window is fully open */
    /* 0x0180 called with &promptList when the first button is chosen; in a
     * choice window a zero result keeps it open. */
    SceneCallback confirmFirst;
    SceneCallback confirmOther;    /* 0x0188 the same for the second and third buttons */
    int textBackground;            /* 0x0190 the colour the text area is cleared to */
    short openSound;               /* 0x0194 played when a window opens; 11 */
    short closeSound;              /* 0x0196 played when a button is chosen; 12 */
    /* 0x0198 nonzero (at construction): a prompt window darkens the main
     * screen around it (SetCircleWindow). */
    unsigned char darkenBehindPrompt;
    unsigned char pad199[3];
    /* 0x019C the prompt window's list: its `step` runs the opening and
     * closing (timer counts the frames), and the buttons are attached to it. */
    SceneList promptList;
    SceneSprite promptButtons[PROMPT_BUTTONS]; /* 0x0274 enum ScenePromptButton */
    /* 0x0C84 three widgets. [0]'s step is SCENE_STEP_BG_SCROLL_C4;
     * [2] animates the message bar (InitializePromptTextLayers). */
    SceneWidget widgets[3];
    /* 0x0EDC a panel (ConstructTutorialBalloon, ReleaseTutorialBalloon). */
    unsigned char panel[0x22E0 - 0xEDC];
    /* 0x22E0 20.12 ticks: UpdatePromptPaletteCycle adds the frame time
     * and shows colour (time / 4 ticks) % 3 of gPromptCycleColors. */
    int paletteCycleTime;
    /* 0x22E4 the sub screen's scrolling help text, a SceneHelpText; kept
     * as bytes because several sources address into it. */
    unsigned char helpText[0x2338 - 0x22E4];
    int unknown2338;
    /* 0x233C the message bar's two 27 x 3-tile canvases: [0] on sub BG2,
     * [1] on sub BG1 (barText). */
    CanvasSurface barImages[2];
    /* 0x238C the bar's frames, a 32-tile-wide tilemap (LoadScreenTilemap):
     * rows 0-3 the BG2 frame, 4-7 its alternate, 8-11 the BG1 frame. */
    unsigned char barTilemap[0x14];
    SceneCharCanvas barCanvas;     /* 0x23A0 on barImages[0] */
    SceneTextCanvas barTextCanvas; /* 0x23B8 */
    /* 0x23C8 the bar's text still to draw: ShowMessageBarText stores a
     * text here, DrawNextMessageGlyph draws one character a call and steps
     * it (null when done). */
    const char *barMessage;
    const char *barShownMessage;   /* 0x23CC the text shown, set with barMessage */
    /* 0x23D0 InitializePromptTextLayers' message: the bar shows the alternate
     * frame while it is shown and barAlternate is set. */
    const char *barDefaultMessage;
    const char *barPendingMessage; /* 0x23D4 shown by the next SCENE_STEP_UPDATE_BAR; null none */
    const char *barText;           /* 0x23D8 tagged text drawn into barImages[1]; null none */
    /* 0x23DC the pen of DrawNextMessageGlyph in pixels: ShowMessageBarText
     * resets it to (2, 1), a newline moves it to x 2 and 11 pixels down; (2, 2)
     * at construction. */
    int barPenX;
    int barPenY;                   /* 0x23E0 */
    /* 0x23E4 the bar text's colour: 2 after ShowMessageBarText, changed
     * by colour tags; 14 at construction. */
    unsigned char barColor;
    unsigned char barAlternate;    /* 0x23E5 1 at construction */
    unsigned char barTextAllowed;     /* 0x23E6 1 while timed bar texts may start (AnimatePromptText); 0 during a lesson's script */
    unsigned char pad23E7;
    /* 0x23E8 a message window (InitMessageWindow, ReleaseMessageWindow). */
    unsigned char messageWindow[0x24C0 - 0x23E8];
    int editorIdleTimer;               /* 0x24C0 frames without input in an editor (600: a hint) */
    unsigned char unknown24C4;
    unsigned char unknown24C5;
    unsigned char pad24C6[2];
} SceneBase;
SCENE_FIELD(SceneBase, manager, 0x0010);
SCENE_FIELD(SceneBase, control, 0x0038);
SCENE_FIELD(SceneBase, control.flags, 0x0058);
SCENE_FIELD(SceneBase, sprites, 0x0110);
SCENE_FIELD(SceneBase, sounds, 0x0120);
SCENE_FIELD(SceneBase, promptX, 0x0130);
SCENE_FIELD(SceneBase, promptHeight, 0x0136);
SCENE_FIELD(SceneBase, textX, 0x0138);
SCENE_FIELD(SceneBase, textHeight, 0x013E);
SCENE_FIELD(SceneBase, promptTiles, 0x0140);
SCENE_FIELD(SceneBase, promptMessage, 0x0144);
SCENE_FIELD(SceneBase, textFirstTile, 0x0148);
SCENE_FIELD(SceneBase, textTop, 0x014C);
SCENE_FIELD(SceneBase, promptControl, 0x0150);
SCENE_FIELD(SceneBase, receiver, 0x0154);
SCENE_FIELD(SceneBase, onClose, 0x0158);
SCENE_FIELD(SceneBase, onFirst, 0x0160);
SCENE_FIELD(SceneBase, onOpen, 0x0178);
SCENE_FIELD(SceneBase, confirmFirst, 0x0180);
SCENE_FIELD(SceneBase, confirmOther, 0x0188);
SCENE_FIELD(SceneBase, textBackground, 0x0190);
SCENE_FIELD(SceneBase, openSound, 0x0194);
SCENE_FIELD(SceneBase, darkenBehindPrompt, 0x0198);
SCENE_FIELD(SceneBase, promptList, 0x019C);
SCENE_FIELD(SceneBase, promptList.timer, 0x01A8);
SCENE_FIELD(SceneBase, promptList.step, 0x01F8);
SCENE_FIELD(SceneBase, promptButtons, 0x0274);
SCENE_FIELD(SceneBase, promptButtons[PROMPT_PAIR_SECOND].id, 0x04A0);
SCENE_FIELD(SceneBase, widgets, 0x0C84);
SCENE_FIELD(SceneBase, panel, 0x0EDC);
SCENE_FIELD(SceneBase, paletteCycleTime, 0x22E0);
SCENE_FIELD(SceneBase, helpText, 0x22E4);
SCENE_FIELD(SceneBase, barImages, 0x233C);
SCENE_FIELD(SceneBase, barTilemap, 0x238C);
SCENE_FIELD(SceneBase, barCanvas, 0x23A0);
SCENE_FIELD(SceneBase, barTextCanvas, 0x23B8);
SCENE_FIELD(SceneBase, barMessage, 0x23C8);
SCENE_FIELD(SceneBase, barText, 0x23D8);
SCENE_FIELD(SceneBase, barPenX, 0x23DC);
SCENE_FIELD(SceneBase, barColor, 0x23E4);
SCENE_FIELD(SceneBase, barAlternate, 0x23E5);
SCENE_FIELD(SceneBase, messageWindow, 0x23E8);
SCENE_FIELD(SceneBase, unknown24C5, 0x24C5);
SCENE_CHECK(sizeof(SceneBase) == 0x24C8);
#define SCENE_HELP_TEXT(scene) ((SceneHelpText *)(scene)->helpText)

#endif
