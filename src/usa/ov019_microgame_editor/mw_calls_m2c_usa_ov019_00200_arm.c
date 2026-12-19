/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreEditorBackgroundLayers ov019_021f840c_usa_m2c
#define LoadEditorMenuRowsTilemap ov019_021f84ec_usa_m2c
#define LoadEditorRegionModeTilemap ov019_021f8464_usa_m2c
#define SetRomDirectory target_0200136c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_play.h"  /* gScreens (data_020c94f4) */

s32 SetRomDirectory();
s32 FillTilemapRange();
s32 LoadScreenTilemap();
s32 FillTilemapSequence();
/* gScreens (data_020c94f4): word 0x70 of the main screen has no field name
 * yet. data_021a0ad0 (gBgLayers)/021a0b0c: the main-screen tilemaps. */
extern u8 target_0220f170[];  /* Menu/GTC */
extern u8 target_0220f494[];  /* GTCEParam3.NSCR */
extern u8 target_0220f4a4[];  /* GTCEParam2.NSCR */
extern u8 target_0220f4b4[];  /* GTCE4.NSCR */

/* Loads the main-screen tilemap GTCEParam3.NSCR and clears the second layer. */
void RestoreEditorBackgroundLayers(void) {
    SetRomDirectory(target_0220f170);
    LoadScreenTilemap(gBgLayers, target_0220f494, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    gScreens[SCREEN_MAIN].unknown64 = 3;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

/* Loads the main-screen tilemap GTCE4.NSCR and fills a 28 x 20 tile sequence. */
void LoadEditorMenuRowsTilemap(void) {
    SetRomDirectory(target_0220f170);
    LoadScreenTilemap(gBgLayers, target_0220f4b4, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapSequence(&gMainBg3, 2, 4, 0xA001, 0x1C, 0x14);
    gScreens[SCREEN_MAIN].unknown64 = 2;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 1;
}

/* Loads the main-screen tilemap GTCEParam2.NSCR and fills a 28 x 20 tile sequence
 * (palette 11). */
void LoadEditorRegionModeTilemap(void) {
    SetRomDirectory(target_0220f170);
    LoadScreenTilemap(gBgLayers, target_0220f4a4, 0, 0);
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapSequence(&gMainBg3, 2, 4, 0xB001, 0x1C, 0x14);
    gScreens[SCREEN_MAIN].unknown64 = 3;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

