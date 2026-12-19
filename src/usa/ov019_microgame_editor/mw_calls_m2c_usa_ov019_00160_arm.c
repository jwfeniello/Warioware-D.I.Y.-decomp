/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorListTilemap_021f7bf8 ov019_021f7bf8_usa_m2c
#define LoadEditorModePanelTilemapC ov019_021f7f14_usa_m2c
#define LoadEditorPanelBackground ov019_021f7abc_usa_m2c
#define LoadEditorPanelTilemaps_021f7a04 ov019_021f7a04_usa_m2c
#define LoadEditorTimelineTilemapA_021f82e4 ov019_021f82e4_usa_m2c
#define LoadEditorTimelineTilemapB_021f8378 ov019_021f8378_usa_m2c
#define LoadEditorFrameTilemap ov019_021f80b0_usa_m2c
#define LoadEditorModePanelTilemapB ov019_021f7e8c_usa_m2c
#define LoadEditorOptionTilemap_021f80f8 ov019_021f80f8_usa_m2c
#define LoadEditorCursorTilemap_021f7950 ov019_021f7950_usa_m2c
#define LoadEditorModePanelTilemapA ov019_021f7d38_usa_m2c
#define LoadEditorPanelTilemap_021f7c94 ov019_021f7c94_usa_m2c
#define LoadScreenTilemap target_02009380
#define FillTilemapRange target_02008e20
#define SetRomDirectory target_0200136c
#define gMicrogameEditorFolder target_0220f170
#define FillTilemapSequence target_02009770
#define gSubBg3 target_021a0b5c
#define str_GTCEPrev1_NSCR target_0220f388
#define str_GTCEFill_NSCR target_0220f398
#define CopyWholeTilemap target_02008fac
#define CopyTilemapRectangle target_0200906c
#define MapTileLayerToBg target_020169b0
#define str_GTCEPrev2_NSCR target_0220f3a8
#define str_GTCERollT0_NSCR target_0220f3d8
#define str_GTCERollB0_NSCR target_0220f3e8
#define str_GTCE3_NSCR target_0220f3f8
#define str_GTCESel2_NSCR target_0220f404
#define str_GTCESel3_NSCR target_0220f414
#define str_GTCEParam0_NSCR target_0220f454
#define str_GTCEParam1_NSCR target_0220f464
#define str_GTCERollB2_NSCR target_0220f474
#define str_GTCERollB1_NSCR target_0220f484
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_play.h"  /* gScreens (data_020c94f4) */

s32 SetRomDirectory();
s32 FillTilemapRange();
s32 CopyWholeTilemap();
s32 CopyTilemapRectangle();
s32 LoadScreenTilemap();
s32 FillTilemapSequence();
s32 MapTileLayerToBg();
/* The loaders below set gScreens (data_020c94f4, the settings of both
 * screens; words 0x70 and 0x198 have no field name yet) and the BG
 * scrolls. data_021a0ad0 (gBgLayers)/021a0b0c are the main-screen
 * tilemaps, data_021a0b20/021a0b5c the sub-screen ones. Menu/GTC names
 * the editor's tile graphics. The arguments of FillTilemapSequence are
 * probably (map, x, y, first tile, width, height). */
extern u8 gSubBg3[];
extern u8 gMicrogameEditorFolder[];  /* Menu/GTC */
extern u8 str_GTCEPrev1_NSCR[];  /* GTCEPrev1.NSCR */
extern u8 str_GTCEFill_NSCR[];  /* GTCEFill.NSCR */
extern u8 str_GTCEPrev2_NSCR[];  /* GTCEPrev2.NSCR */
extern u8 str_GTCERollT0_NSCR[];  /* GTCERollT0.NSCR */
extern u8 str_GTCERollB0_NSCR[];  /* GTCERollB0.NSCR */
extern u8 str_GTCE3_NSCR[];  /* GTCE3.NSCR */
extern u8 str_GTCESel2_NSCR[];  /* GTCESel2.NSCR */
extern u8 str_GTCESel3_NSCR[];  /* GTCESel3.NSCR */
extern u8 str_GTCEParam0_NSCR[];  /* GTCEParam0.NSCR */
extern u8 str_GTCEParam1_NSCR[];  /* GTCEParam1.NSCR */
extern u8 str_GTCERollB2_NSCR[];  /* GTCERollB2.NSCR */
extern u8 str_GTCERollB1_NSCR[];  /* GTCERollB1.NSCR */

/* Loads the sub-screen tilemap GTCERollT0.NSCR and fills the second sub-screen
 * layer with a 28 x 18 tile sequence. */
void LoadEditorListTilemap_021f7bf8(void) {
    SetRomDirectory(gMicrogameEditorFolder);
    LoadScreenTilemap(&gSubBg0, str_GTCERollT0_NSCR, 0, 0);
    FillTilemapRange(gSubBg3, 0);
    FillTilemapSequence(gSubBg3, 2, 6, 0xA001, 0x1C, 0x12);
    gScreens[SCREEN_SUB].unknown64 = 2;
    *(s32 *)((u8 *)&gScreens[SCREEN_SUB] + 0x70) = 3;
    gScreens[SCREEN_SUB].bgScroll[0][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[0][1] = 0;
    gScreens[SCREEN_SUB].bgScroll[3][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[3][1] = 0;
}

/* Loads the main-screen tilemap GTCESel3.NSCR and fills a 28 x 20 tile sequence
 * (palette 11). */
void LoadEditorModePanelTilemapC(void) {
    SetRomDirectory(gMicrogameEditorFolder);
    LoadScreenTilemap(gBgLayers, str_GTCESel3_NSCR, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapSequence(&gMainBg3, 2, 4, 0xB001, 0x1C, 0x14);
    gScreens[SCREEN_MAIN].unknown64 = 2;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 1;
}

/* Loads the sub-screen tilemap GTCEPrev2.NSCR with no scroll and clears the second
 * sub-screen layer. */
void LoadEditorPanelBackground(void) {
    SetRomDirectory(gMicrogameEditorFolder);
    gScreens[SCREEN_SUB].bgScroll[3][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[3][1] = 0;
    gScreens[SCREEN_SUB].unknown64 = 3;
    *(s32 *)((u8 *)&gScreens[SCREEN_SUB] + 0x70) = 3;
    LoadScreenTilemap(&gSubBg0, str_GTCEPrev2_NSCR, 0, 0);
    FillTilemapRange(gSubBg3, 0);
}

/* Loads the two halves of the sub-screen tilemap (GTCEPrev1.NSCR, GTCEFill.NSCR),
 * scrolled up 24 pixels, and copies a 24 x 16 tile block of tilemap
 * buffer 2 into it at (4, 4). */
void LoadEditorPanelTilemaps_021f7a04(MicrogameEditor *editor) {
    SetRomDirectory(gMicrogameEditorFolder);
    gScreens[SCREEN_SUB].unknown60 = 1;
    gScreens[SCREEN_SUB].bgScroll[3][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[3][1] = -0x18;
    gScreens[SCREEN_SUB].unknown64 = 2;
    *(s32 *)((u8 *)&gScreens[SCREEN_SUB] + 0x70) = 3;
    LoadScreenTilemap(&gSubBg0, str_GTCEPrev1_NSCR, 0, 0);
    LoadScreenTilemap(&gSubBg0, str_GTCEFill_NSCR, 0x800, 0);
    CopyTilemapRectangle(gSubBg3, 4, 4, 0x18, 0x10, &editor->tilemaps[2], 0, 0);
}

/* Loads the main-screen tilemap GTCERollB2.NSCR and fills a 28 x 17 tile sequence. */
void LoadEditorTimelineTilemapA_021f82e4(void) {
    SetRomDirectory(gMicrogameEditorFolder);
    FillTilemapRange(gBgLayers, 0);
    LoadScreenTilemap(gBgLayers, str_GTCERollB2_NSCR, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapSequence(&gMainBg3, 2, 4, 0xA001, 0x1C, 0x11);
    gScreens[SCREEN_MAIN].unknown64 = 1;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

/* Loads the main-screen tilemap GTCERollB1.NSCR and fills a 28 x 17 tile sequence. */
void LoadEditorTimelineTilemapB_021f8378(void) {
    SetRomDirectory(gMicrogameEditorFolder);
    FillTilemapRange(gBgLayers, 0);
    LoadScreenTilemap(gBgLayers, str_GTCERollB1_NSCR, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapSequence(&gMainBg3, 2, 4, 0xA001, 0x1C, 0x11);
    gScreens[SCREEN_MAIN].unknown64 = 1;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

/* Loads tilemap buffer 4 onto the main screen and clears the second layer. */
void LoadEditorFrameTilemap(MicrogameEditor *editor) {
    CopyWholeTilemap(gBgLayers, 0, &editor->tilemaps[4]);
    FillTilemapRange(&gMainBg3, 0);
    gScreens[SCREEN_MAIN].unknown64 = 3;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

/* Loads the main-screen tilemap GTCESel2.NSCR and fills a 28 x 20 tile sequence
 * (palette 11). */
void LoadEditorModePanelTilemapB(void) {
    SetRomDirectory(gMicrogameEditorFolder);
    LoadScreenTilemap(gBgLayers, str_GTCESel2_NSCR, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapSequence(&gMainBg3, 2, 4, 0xB001, 0x1C, 0x14);
    gScreens[SCREEN_MAIN].unknown64 = 2;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 1;
}

/* Loads main-screen tilemap GTCEParam0.NSCR when `option` is set, otherwise
 * GTCEParam1.NSCR, and fills a 28 x 20 tile sequence (palette 11). */
void LoadEditorOptionTilemap_021f80f8(MicrogameEditor *editor) {
    SetRomDirectory(gMicrogameEditorFolder);
    if (editor->option != 0) {
        LoadScreenTilemap(gBgLayers, str_GTCEParam0_NSCR, 0, 0);
    } else {
        LoadScreenTilemap(gBgLayers, str_GTCEParam1_NSCR, 0, 0);
    }
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapSequence(&gMainBg3, 2, 4, 0xB001, 0x1C, 0x14);
    gScreens[SCREEN_MAIN].unknown64 = 3;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

/* Loads the two halves of the sub-screen tilemap (GTCEPrev1.NSCR, GTCEFill.NSCR),
 * scrolled up 24 pixels, and draws tile graphic 1 with `graphic` onto it. */
void LoadEditorCursorTilemap_021f7950(MicrogameEditor *editor, s32 graphic) {
    SetRomDirectory(gMicrogameEditorFolder);
    gScreens[SCREEN_SUB].bgScroll[3][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[3][1] = -0x18;
    gScreens[SCREEN_SUB].unknown64 = 2;
    *(s32 *)((u8 *)&gScreens[SCREEN_SUB] + 0x70) = 3;
    LoadScreenTilemap(&gSubBg0, str_GTCEPrev1_NSCR, 0, 0);
    LoadScreenTilemap(&gSubBg0, str_GTCEFill_NSCR, 0x800, 0);
    FillTilemapRange(gSubBg3, 0);
    MapTileLayerToBg(&editor->tileGraphics[1], 0, 0, graphic, 1, 0, 0);
}

/* Loads the main-screen tilemap GTCE3.NSCR and fills a 28 x 20 tile sequence. */
void LoadEditorModePanelTilemapA(void) {
    SetRomDirectory(gMicrogameEditorFolder);
    LoadScreenTilemap(gBgLayers, str_GTCE3_NSCR, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapSequence(&gMainBg3, 2, 4, 0xA001, 0x1C, 0x14);
    gScreens[SCREEN_MAIN].unknown64 = 2;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 1;
}

/* Loads the main-screen tilemap GTCERollB0.NSCR, fills a 28 x 21 tile sequence and
 * scrolls the main layers to (16, -192) and (0, -192). */
void LoadEditorPanelTilemap_021f7c94(void) {
    SetRomDirectory(gMicrogameEditorFolder);
    LoadScreenTilemap(gBgLayers, str_GTCERollB0_NSCR, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapSequence(&gMainBg3, 2, 0, 0xA001, 0x1C, 0x15);
    gScreens[SCREEN_MAIN].unknown64 = 2;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 3;
    gScreens[SCREEN_MAIN].bgScroll[0][0] = 0x10;
    gScreens[SCREEN_MAIN].bgScroll[0][1] = -0xC0;
    gScreens[SCREEN_MAIN].bgScroll[3][0] = 0;
    gScreens[SCREEN_MAIN].bgScroll[3][1] = -0xC0;
}

