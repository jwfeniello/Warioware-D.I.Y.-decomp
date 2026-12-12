/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorBufferedTilemap ov019_021f825c_usa_context
#define LoadEditorPromptTilemap_021f7b18 ov019_021f7b18_usa_context
#define LoadEditorRegionTilemap_021f81ac ov019_021f81ac_usa_context
#define LoadScreenTilemap target_02009380
#define FillTilemapRange target_02008e20
#define LoadTwoResources target_0200136c
#define FillTilemapSequence target_02009770
#define DrawTileGraphicToLayers target_020169b0
#define LoadTileResourceAt target_02008fac
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_play.h"  /* gScreens (data_020c94f4) */

 LoadTwoResources();
 FillTilemapRange();
 LoadTileResourceAt();
 LoadScreenTilemap();
 FillTilemapSequence();
 DrawTileGraphicToLayers();
/* data_021a0ad0 (gBgLayers)/021a0b0c: main-screen tilemaps; data_021a0b20/021a0b5c:
 * sub-screen tilemaps. */
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_0220f298;
extern M2C_UNK target_0220f398;
extern M2C_UNK target_0220f3b8;
extern M2C_UNK target_0220f3c8;
extern s32 target_0220f170;

/* Loads tilemap buffer 8 onto the main screen, then draws tile graphic 0
 * onto the second layer when `drawGraphic` is set, else clears that layer. */
void LoadEditorBufferedTilemap(MicrogameEditor *editor, s32 drawGraphic) {
    LoadTileResourceAt(gBgLayers, 0, &editor->tilemaps[8]);
    if (drawGraphic != 0) {
        DrawTileGraphicToLayers(&editor->tileGraphics[0], 0, 0, 0, 1U, 0, 0);
    } else {
        FillTilemapRange(&target_021a0b0c, 0U);
    }
    gScreens[SCREEN_MAIN].unknown64 = 3;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

/* Loads sub-screen tilemap 0220f3b8 (`alternate` set) or 0220f3c8 and fills
 * two tile sequences on the second sub-screen layer. */
void LoadEditorPromptTilemap_021f7b18(MicrogameEditor *editor, s32 alternate) {
    LoadTwoResources(&target_0220f170);
    gScreens[SCREEN_SUB].unknown60 = 5;
    gScreens[SCREEN_SUB].bgScroll[3][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[3][1] = 0;
    gScreens[SCREEN_SUB].unknown64 = 1;
    *(s32 *)((u8 *)&gScreens[SCREEN_SUB] + 0x70) = 3;
    if (alternate != 0) {
        LoadScreenTilemap(&gSubBg0, (s32) &target_0220f3b8, 0, 0);
    } else {
        LoadScreenTilemap(&gSubBg0, (s32) &target_0220f3c8, 0, 0);
    }
    FillTilemapRange(&target_021a0b5c, 0U);
    FillTilemapSequence(&target_021a0b5c, 4U, 7, 1U, 0x18U, 0x10U);
    FillTilemapSequence(&target_021a0b5c, 4U, 0x14, 0xD181U, 0x1AU, 3U);
}

/* Loads the two halves of main-screen tilemap 0220f298/0220f398, then draws
 * tile graphic 0 onto the second layer when `drawGraphic` is set, else
 * clears that layer. */
void LoadEditorRegionTilemap_021f81ac(MicrogameEditor *editor, s32 drawGraphic) {
    LoadTwoResources(&target_0220f170);
    LoadScreenTilemap(gBgLayers, (s32) &target_0220f298, 0, 0);
    LoadScreenTilemap(gBgLayers, (s32) &target_0220f398, 0x800, 0);
    if (drawGraphic != 0) {
        DrawTileGraphicToLayers(&editor->tileGraphics[0], 0, 0, 0, 1U, 0, 0);
    } else {
        FillTilemapRange(&target_021a0b0c, 0U);
    }
    gScreens[SCREEN_MAIN].unknown64 = 3;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

