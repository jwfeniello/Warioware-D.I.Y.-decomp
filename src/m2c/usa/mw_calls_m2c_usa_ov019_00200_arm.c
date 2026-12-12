/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreEditorBackgroundLayers ov019_021f840c_usa_m2c
#define LoadEditorMenuRowsTilemap ov019_021f84ec_usa_m2c
#define LoadEditorRegionModeTilemap ov019_021f8464_usa_m2c
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_play.h"  /* gScreens (data_020c94f4) */

 LoadTwoResources();
 FillTilemapRange();
 LoadScreenTilemap();
 FillTilemapSequence();
/* gScreens (data_020c94f4): word 0x70 of the main screen has no field name
 * yet. data_021a0ad0 (gBgLayers)/021a0b0c: the main-screen tilemaps. */
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_0220f170;
extern M2C_UNK target_0220f494;
extern M2C_UNK target_0220f4a4;
extern M2C_UNK target_0220f4b4;

/* Loads the main-screen tilemap 0220f494 and clears the second layer. */
void RestoreEditorBackgroundLayers(void) {
    LoadTwoResources(&target_0220f170);
    LoadScreenTilemap(gBgLayers, &target_0220f494, 0, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    gScreens[SCREEN_MAIN].unknown64 = 3;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

/* Loads the main-screen tilemap 0220f4b4 and fills a 28 x 20 tile sequence. */
void LoadEditorMenuRowsTilemap(void) {
    LoadTwoResources(&target_0220f170);
    LoadScreenTilemap(gBgLayers, &target_0220f4b4, 0, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    FillTilemapSequence(&target_021a0b0c, 2, 4, 0xA001, 0x1C, 0x14);
    gScreens[SCREEN_MAIN].unknown64 = 2;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 1;
}

/* Loads the main-screen tilemap 0220f4a4 and fills a 28 x 20 tile sequence
 * (palette 11). */
void LoadEditorRegionModeTilemap(void) {
    LoadTwoResources(&target_0220f170);
    LoadScreenTilemap(gBgLayers, &target_0220f4a4, 0, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    FillTilemapSequence(&target_021a0b0c, 2, 4, 0xB001, 0x1C, 0x14);
    gScreens[SCREEN_MAIN].unknown64 = 3;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

