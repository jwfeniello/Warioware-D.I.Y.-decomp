/* The comic player of ov028, class CMPlay (its RTTI name "6CMPlay"; its
 * files are in Menu/MPlay, MPlay*.N*). It shows the comic (a kind 2
 * creation, SAVE_KIND_COMIC of wwdiy/save.h) that the save manager holds in
 * writeRecord: a title page with the comic's title and subtitle, then its
 * four panels one at a time, each drawn scaled into the canvas on main BG3
 * and BG0. Touching the screen or pressing A shows the next panel; after
 * the last one a closing jingle plays and the replay and back buttons are
 * enabled. Field notes: the ov028 section of the menu notes
 * (docs/game_menus.md).
 *
 * ComicPlayer derives from SceneBase (wwdiy/scene.h); its own members
 * start at 0x24C8. The members come from the constructor
 * (SceneConstructor_021de508) and the destructors; only the fields that
 * matched code uses are named, and the gaps are padding named after their
 * start offset. COMIC_FIELD checks each named field's offset when a source
 * includes this header. C and C++ compatible. */
#ifndef WWDIY_COMIC_PLAYER_H
#define WWDIY_COMIC_PLAYER_H
#include "wwdiy/menu_ui.h"

#define COMIC_FIELD(type, field, offset) \
    typedef char SCENE_CAT(comic_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define COMIC_CHECK(condition) \
    typedef char SCENE_CAT(comic_check_, __LINE__)[(condition) ? 1 : -1]

/* ---- Step callbacks ------------------------------------------------------
 * gComicSteps (data_ov028_021dfa68, 8 entries): the scene's member
 * functions that buttons, the fade and the sprites call; a stored copy has
 * the adjustment lowered by SCENE_CALLBACK_ADJUST (SceneCallback in
 * wwdiy/scene.h). The press handlers of the layout tables
 * (__sinit_ov028_021df9dc) are entries 0-2. */
enum ComicStep {
    COMIC_STEP_PRESS_BACK = 0,      /* 021df354 InitSceneWithArgs_021df354 */
    COMIC_STEP_PRESS_REPLAY = 1,    /* 021df380 SelectWidgetAndEnable */
    COMIC_STEP_NEXT_PANEL = 2,      /* 021df270 UpdateProfileSceneControls */
    COMIC_STEP_SCROLL = 3,          /* 021df478 SetBgScrollFromControlY */
    COMIC_STEP_END = 4,             /* 021df500 MarkField10Dirty_021df500: SetSceneDirtyFlag */
    COMIC_STEP_SHOW_BUTTONS = 5,    /* 021df4b4 ShowControlsAndCloseDialogs (also 7) */
    COMIC_STEP_KEY_NEXT = 6         /* 021df240 HandleTouchIfEnabled */
};
#define COMIC_STEPS 8
#define gComicSteps target_021dfa68      /* data_ov028_021dfa68 */
#ifdef __cplusplus
extern "C" {
#endif
extern SceneCallback gComicSteps[];
#ifdef __cplusplus
}
#endif

/* The pages: 0 is the title page, 1-4 the panels; `page` reaching
 * COMIC_PAGES ends the comic. */
#define COMIC_PANELS 4
#define COMIC_PAGES 5

/* The jingles, by ComicPlayer.jingle (0-3, chosen at random when the
 * screen opens): gComicStartJingles when a reading starts,
 * gComicEndJingles after the last panel. */
#define COMIC_JINGLES 4
#define gComicStartJingles target_021df94c   /* data_ov028_021df94c: 0x205, 0x207, 0x209, 0x20B */
#define gComicEndJingles target_021df954     /* data_ov028_021df954: 0x206, 0x208, 0x20A, 0x20C */

/* The comic's data (a CreationHeader of wwdiy/save.h and what follows);
 * the offsets this screen reads: */
#define COMIC_TITLE 0x1C               /* text, cut at COMIC_TITLE_END */
#define COMIC_TITLE_END 0x34
#define COMIC_SUBTITLE 0x48            /* text, cut at COMIC_SUBTITLE_END */
#define COMIC_SUBTITLE_END 0x5A
#define COMIC_PALETTE_PRIMARY 0xA8     /* palette rows of the colours: 32 colours from */
#define COMIC_PALETTE_SECONDARY 0xA9   /* row * 32 of `palette` */

/* Main BG3 is gMainBg3 of wwdiy/scene.h. */

/* The 0xDC-byte text control of the title and subtitle (built by
 * ConstructSceneBase_021de4e0, 0x021de4e0 of this overlay; destroyed by
 * DestructControlWithVirtualCleanup); BuildTextGlyphs fills it. */
typedef struct ComicText {
    unsigned char pad0[0x14];
    short x;                       /* 0x14 */
    short y;                       /* 0x16 */
    unsigned char pad18[0xDC - 0x18];
} ComicText;
COMIC_FIELD(ComicText, x, 0x14);
COMIC_CHECK(sizeof(ComicText) == 0xDC);

/* The screen fade is SceneFade (wwdiy/menu_ui.h). */

/* The fade (ShowControlWithParams on ComicPlayer.fade): mode 1 fades in,
 * mode 2 out; the third argument is the colour. */
#define COMIC_FADE_IN 1
#define COMIC_FADE_OUT 2
#define COMIC_FADE_COLOR 16

typedef struct ComicPlayer {
    SceneBase base;                          /* 0x0000 */
    SceneSpriteSet sprites;                  /* 0x24C8 MPlay.NCER and its animations */
    /* 0x24D8 the panel image: DrawRecordSlotPreview clears it and draws
     * the panel into it scaled (DrawScaledTileMask). */
    CanvasSurface canvas;
    /* 0x2500 the canvas frame (ConstructSceneControlBase, ReleaseTileBuffer),
     * drawn on main BG0 by DrawTiledWindow. */
    unsigned char frameTilemap[0x14];
    /* 0x2514 a palette file (ConstructPaletteResource, FreeDynamicBuffer);
     * `colors` holds the rows the comic's colours come from. */
    struct {
        int unknown0;
        unsigned char *colors;               /* 0x2518 */
        int unknown8;
    } palette;
    SceneList titleList;                     /* 0x2520 hidden from the first panel on */
    MenuSprite titleSprite;                  /* 0x25F8 */
    /* 0x2768 the buttons (entries counted at +0xCC, buttonCount; they are
     * activated after the last panel). */
    SceneList buttonList;
    MenuSprite buttons[2];                   /* 0x2840 [0] back, [1] replay (layout table 021dfb20) */
    SceneWidget widget2B20;                  /* 0x2B20 hidden from the first panel on */
    MenuSprite pageNumber;                   /* 0x2BE8 entry animation = panel - 1 */
    /* 0x2D58 shown while a transfer runs: animation 17 minus a count of
     * the transfer (UpdateTransferCountDisplay). */
    MenuSprite transferCount;
    /* 0x2EC8 SetAnimationActive 1 after each page shown, 0 when the
     * comic is replayed; meaning unclear. */
    SceneList list2EC8;
    ComicText titleText;                     /* 0x2FA0 the comic's title */
    ComicText subtitleText;                  /* 0x307C the comic's subtitle */
    SceneFade fade;                          /* 0x3158 */
    /* 0x3234 a preview descriptor (InitWidgetArray, InitPreviewDescriptor)
     * that puts the canvas on main BG3; its first word is the canvas. */
    struct {
        CanvasSurface *canvas;
        unsigned char pad4[0xC - 0x4];
    } preview;
    int page;                                /* 0x3240 0 the title page, 1-4 a panel */
    unsigned char *comic;                    /* 0x3244 gSaveManagerHigh.writeRecord at setup */
    void *font24File;                        /* 0x3248 Common/OrderFont24.NFTR */
    unsigned char font24[8];                 /* 0x324C its NitroSystem font */
    void *font16File;                        /* 0x3254 Common/OrderFont16.NFTR */
    unsigned char font16[4];                 /* 0x3258 its font (the title and subtitle; probably
                                              *        NNSG2dFont, 4 bytes as far as known) */
    int unknown325C;
    int jingle;                              /* 0x3260 0-3, random & 3 at setup */
    unsigned char sound[8];                  /* 0x3264 the jingles play on it */
    void *resourceVtable;                    /* 0x326C third vtable (ConstructResourceHandle) */
} ComicPlayer;
COMIC_FIELD(ComicPlayer, sprites, 0x24C8);
COMIC_FIELD(ComicPlayer, canvas, 0x24D8);
COMIC_FIELD(ComicPlayer, frameTilemap, 0x2500);
COMIC_FIELD(ComicPlayer, palette, 0x2514);
COMIC_FIELD(ComicPlayer, palette.colors, 0x2518);
COMIC_FIELD(ComicPlayer, titleList, 0x2520);
COMIC_FIELD(ComicPlayer, titleSprite, 0x25F8);
COMIC_FIELD(ComicPlayer, buttonList, 0x2768);
COMIC_FIELD(ComicPlayer, buttons, 0x2840);
COMIC_FIELD(ComicPlayer, widget2B20, 0x2B20);
COMIC_FIELD(ComicPlayer, pageNumber, 0x2BE8);
COMIC_FIELD(ComicPlayer, transferCount, 0x2D58);
COMIC_FIELD(ComicPlayer, list2EC8, 0x2EC8);
COMIC_FIELD(ComicPlayer, titleText, 0x2FA0);
COMIC_FIELD(ComicPlayer, subtitleText, 0x307C);
COMIC_FIELD(ComicPlayer, fade, 0x3158);
COMIC_FIELD(ComicPlayer, preview, 0x3234);
COMIC_FIELD(ComicPlayer, page, 0x3240);
COMIC_FIELD(ComicPlayer, comic, 0x3244);
COMIC_FIELD(ComicPlayer, font24File, 0x3248);
COMIC_FIELD(ComicPlayer, font16File, 0x3254);
COMIC_FIELD(ComicPlayer, font16, 0x3258);
COMIC_FIELD(ComicPlayer, jingle, 0x3260);
COMIC_FIELD(ComicPlayer, sound, 0x3264);
COMIC_FIELD(ComicPlayer, resourceVtable, 0x326C);
/* The number of entries of buttonList (SetAllListWidgetsEnabled). */
#define COMIC_BUTTON_COUNT 0xCC        /* offset in a SceneList */

#endif
