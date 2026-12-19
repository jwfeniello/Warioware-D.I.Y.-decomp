/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorTabBackground ov019_021f77f8_usa_recovered_types
#define gBgLayers target_021a0ad0
#define LoadScreenTilemap target_02009380
#define gScreens target_020c94f4
#define str_GTCE0_NSCR target_0220f198
#define str_GTCE1_NSCR target_0220f370
#define ConstructTilemap target_02008c18
#define FillTilemapRange target_02008e20
#define gMicrogameEditorFolder target_0220f170
#define str_GTCE2_NSCR target_0220f37c
#define SetRomDirectory target_0200136c
#define DestructTilemap target_02008c44
#define CopyTilemapRectangle target_0200906c
#define MapTileLayerToBg target_020169b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern u8 gScreens[];   /* background layer settings */
extern u8 gBgLayers[];   /* probably a main-screen tile layer */
extern u8 target_021a0b0c[];   /* another tile layer */
extern char gMicrogameEditorFolder[]; /* "Menu/GTC" */
extern char str_GTCE0_NSCR[]; /* "GTCE0.NSCR" */
extern char str_GTCE1_NSCR[]; /* "GTCE1.NSCR" */
extern char str_GTCE2_NSCR[]; /* "GTCE2.NSCR" */
extern s32 SetRomDirectory();
extern s32 ConstructTilemap();
extern s32 DestructTilemap();
extern s32 FillTilemapRange();
extern s32 CopyTilemapRectangle();
extern s32 LoadScreenTilemap();
extern s32 MapTileLayerToBg();

/* Words of the layer settings set in the first tab, probably layer
 * priorities. */
#define LAYER_SETTING_64 (*(s32 *)(gScreens + 0x64))
#define LAYER_SETTING_70 (*(s32 *)(gScreens + 0x70))

/* Loads the background of the current tab from Menu/GTC: GTCE0.NSCR when
 * `firstScreen` is set, else GTCE1.NSCR, onto the main tile layer, and
 * clears the second layer. Tab 0 also draws tileGraphics[0] and sets
 * layer settings 0x64 and 0x70 to 2 and 3; tab 1 copies a 24 x 16 tile
 * area of GTCE2.NSCR (a temporary tilemap) to (4, 4). */
void LoadEditorTabBackground(MicrogameEditor *editor, u8 firstScreen) {
    /* A tilemap buffer like MicrogameEditor.tilemaps (ConstructTilemap). */
    struct { void *methods; void *data; u16 dimensions[4]; u8 flags; } tilemap;

    SetRomDirectory(gMicrogameEditorFolder);
    switch (editor->tab) {
    case 0:
        if (firstScreen != 0) {
            LoadScreenTilemap(gBgLayers, str_GTCE0_NSCR, 0, 0);
        } else {
            LoadScreenTilemap(gBgLayers, str_GTCE1_NSCR, 0, 0);
        }
        FillTilemapRange(target_021a0b0c, 0);
        MapTileLayerToBg(editor->tileGraphics[0], 0, 0, 1, 1, 0, 0);
        LAYER_SETTING_64 = 2;
        LAYER_SETTING_70 = 3;
        return;
    case 1:
        if (firstScreen != 0) {
            LoadScreenTilemap(gBgLayers, str_GTCE0_NSCR, 0, 0);
        } else {
            LoadScreenTilemap(gBgLayers, str_GTCE1_NSCR, 0, 0);
        }
        ConstructTilemap(&tilemap);
        LoadScreenTilemap(&tilemap, str_GTCE2_NSCR, 0, 0);
        CopyTilemapRectangle(gBgLayers, 4, 4, 24, 16, &tilemap, 4, 4);
        FillTilemapRange(target_021a0b0c, 0);
        DestructTilemap(&tilemap);
        return;
    }
}
