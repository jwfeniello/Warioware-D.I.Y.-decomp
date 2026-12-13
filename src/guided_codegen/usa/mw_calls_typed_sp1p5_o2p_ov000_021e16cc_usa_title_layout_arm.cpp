/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutTitleScreen ov000_021e16cc_usa_title_layout
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define QueueCanvasToVram target_01ff87cc
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define LoadTitlePalette target_021e1d7c
#define gSubBg1 target_021a0b34
#define gPalettes target_021a0a6c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFile_02007a6c target_02007a6c
#define CopyTilemapRectangle target_0200906c
#define SetTitleBrightnessDark target_021e1208
#define ScrollIntroBackgroundRows target_021e1948
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

/* data_ov000_021e2f9c: the palette files. */
extern M2C_UNK *target_021e2f9c[];
extern "C" s32 GetSpriteShapeSizeIndex(s32);
extern "C" u32 LoadPaletteFile_02007a6c(void *, M2C_UNK *, s32, s32, u32);
extern "C" void QueueCanvasToVram(void *, s32, s32);
extern "C" void SetSceneLayerParams(void *, s16, s32);
extern "C" void FillTilemapRange(void *, u16);
extern "C" void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetTitleBrightnessDark(void *, s32, s32);
extern "C" void ScrollIntroBackgroundRows(void *);
extern "C" void LoadTitlePalette(void *, s32, s32);

/* A sprite's virtual slot 4 (meaning unknown; LayoutTitleScreen passes
 * 0x78000, 120 in 20.12). */
struct TitleSprite { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void position(int); };
/* images[TITLE_IMAGE_MAIN_BG1] (0x28A8), reached as 0xE8 + 0x27C0 as the
 * retail code adds it; &title->images[24] compiles to 0xA8 + 0x2800. */
struct TitleBlock { u8 pad[0x27C0]; u8 item; };
#define MAIN_BG1_IMAGE(title) (&((TitleBlock *)((u8 *)(title) + 0xE8))->item)

/* Words of ScreenSettings that wwdiy/scene.h pads, by byte offset. */
#define SCREEN_WORD(screen, offset) (*(s32 *)((u8 *)&gScreens[screen] + (offset)))

/* The title's palettes, images and tilemaps. */
#define TITLE_PALETTE_MAIN 19
#define TITLE_PALETTE_SUB 18
#define TITLE_IMAGE_MAIN_BG1 24
#define TITLE_IMAGE_SUB_BG1 23
#define TITLE_TILEMAP_SUB_BG1 30
#define WHITE 0x7FFF

/* Sets up the title (sequence step TITLE_STEP_TITLE): resets the BG0 and
 * BG1 scroll of both screens, shows BG1 and OBJ on the main screen and BG0,
 * BG1 and OBJ on the sub screen, clears both BG1 layers, loads the title's
 * palettes and images, fills sub BG1 from tilemap 30, makes both
 * backdrops white, hides the actors but the title ones (27-32), places
 * 30 and 31, clears the scroll values, raises the background to its start
 * and sets the fade level to 0. */
extern "C" void LayoutTitleScreen(TitleScreen *title) {
    s32 i;

    gScreens[SCREEN_MAIN].bgScroll[0][1] = 0;
    gScreens[SCREEN_SUB].bgScroll[0][1] = 0;
    gScreens[SCREEN_MAIN].bgScroll[1][1] = 0;
    gScreens[SCREEN_SUB].bgScroll[1][1] = 0;
    gScreens[SCREEN_MAIN].bgScroll[0][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[0][0] = 0;
    gScreens[SCREEN_MAIN].bgScroll[1][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[1][0] = 0;
    gScreens[SCREEN_MAIN].layers = 0x12;   /* BG1, OBJ */
    gScreens[SCREEN_SUB].layers = 0x13;    /* BG0, BG1, OBJ */
    SCREEN_WORD(SCREEN_MAIN, 0x68) = 0;
    gScreens[SCREEN_SUB].unknown14 = 1;
    SCREEN_WORD(SCREEN_SUB, 0x24) = 1;
    SetSceneLayerParams(&gSubBg0, 3, 0);
    FillTilemapRange(&gSubBg0, 0U);
    SetSceneLayerParams(&gSubBg1, 3, 0);
    FillTilemapRange(&gSubBg1, 0U);
    LoadTitlePalette(title, GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, TITLE_PALETTE_MAIN);
    QueueCanvasToVram(MAIN_BG1_IMAGE(title), GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
    LoadTitlePalette(title, GRAPHICS_SUB_ENGINE | GRAPHICS_BG, TITLE_PALETTE_SUB);
    LoadPaletteFile_02007a6c(&gPalettes[GetSpriteShapeSizeIndex(GRAPHICS_SUB_ENGINE | GRAPHICS_BG)],
                             target_021e2f9c[TITLE_PALETTE_MAIN], 0, 0, 0x40U);
    QueueCanvasToVram(&title->images[TITLE_IMAGE_SUB_BG1], GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, 0);
    CopyTilemapRectangle(&gSubBg1, 0, 0, 0x20U, 0x18U, &title->tilemaps[TITLE_TILEMAP_SUB_BG1], 0, 0x18);
    i = 0;
    gPalettes[PALETTE_MAIN_BG].colors[PALETTE_BACKDROP] = WHITE;
    gPalettes[PALETTE_SUB_BG].colors[PALETTE_BACKDROP] = WHITE;
    gScreens[SCREEN_SUB].bgScroll[1][1] = 6;
    do {
        SetControlVisibility(&title->actors[i], 0);
        i += 1;
    } while (i < TITLE_ACTORS);
    SetControlVisibility(&title->actors[27], 1);
    SetControlVisibility(&title->actors[28], 1);
    SetControlVisibility(&title->actors[29], 1);
    title->actors[30].y = 0x64;
    SetControlVisibility(&title->actors[30], 1);
    title->actors[31].y = 0x84;
    SetControlVisibility(&title->actors[31], 1);
    SetControlVisibility(&title->actors[32], 1);
    ((TitleSprite *)&title->actors[28])->position(0x78000);
    title->actors[29].attributes = (u16) (title->actors[29].attributes & ~SCENE_SPRITE_PRIORITY_MASK);
    title->rowScroll = 0;
    title->unknown9824 = 0;
    title->unknown9828 = 0;
    title->unknown982C = 0;
    title->unknown982D = 0;
    ScrollIntroBackgroundRows(title);
    SetTitleBrightnessDark(title, 0x13, 0);
    title->unknown983A = 0;
    title->unknown983B = 0;
    title->sequence.next = TITLE_STEP_TITLE;
}
