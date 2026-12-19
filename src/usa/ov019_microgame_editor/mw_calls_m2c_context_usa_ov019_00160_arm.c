/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorBufferedTilemap ov019_021f825c_usa_context
#define LoadEditorPromptTilemap_021f7b18 ov019_021f7b18_usa_context
#define LoadEditorRegionTilemap_021f81ac ov019_021f81ac_usa_context
#define LoadScreenTilemap target_02009380
#define FillTilemapRange target_02008e20
#define gSubBg3 target_021a0b5c
#define SetRomDirectory target_0200136c
#define FillTilemapSequence target_02009770
#define MapTileLayerToBg target_020169b0
#define gMicrogameEditorFolder target_0220f170
#define CopyWholeTilemap target_02008fac
#define str_GTCEPlace1_NSCR target_0220f298
#define str_GTCEFill_NSCR target_0220f398
#define str_GTCEExpl0_NSCR target_0220f3b8
#define str_GTCEExpl1_NSCR target_0220f3c8
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_play.h"  /* gScreens (data_020c94f4) */

s32 SetRomDirectory();
s32 FillTilemapRange();
s32 CopyWholeTilemap();
s32 LoadScreenTilemap();
s32 FillTilemapSequence();
s32 MapTileLayerToBg();
/* data_021a0ad0 (gBgLayers)/021a0b0c: main-screen tilemaps; data_021a0b20/021a0b5c:
 * sub-screen tilemaps. */
extern u8 gSubBg3[];
extern u8 str_GTCEPlace1_NSCR[];  /* GTCEPlace1.NSCR */
extern u8 str_GTCEFill_NSCR[];  /* GTCEFill.NSCR */
extern u8 str_GTCEExpl0_NSCR[];  /* GTCEExpl0.NSCR */
extern u8 str_GTCEExpl1_NSCR[];  /* GTCEExpl1.NSCR */
extern s32 gMicrogameEditorFolder;

/* Loads tilemap buffer 8 onto the main screen, then draws tile graphic 0
 * onto the second layer when `drawGraphic` is set, else clears that layer. */
void LoadEditorBufferedTilemap(MicrogameEditor *editor, s32 drawGraphic) {
    CopyWholeTilemap(gBgLayers, 0, &editor->tilemaps[8]);
    if (drawGraphic != 0) {
        MapTileLayerToBg(&editor->tileGraphics[0], 0, 0, 0, 1U, 0, 0);
    } else {
        FillTilemapRange(&gMainBg3, 0U);
    }
    gScreens[SCREEN_MAIN].unknown64 = 3;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

/* Loads sub-screen tilemap GTCEExpl0.NSCR (`alternate` set) or GTCEExpl1.NSCR and fills
 * two tile sequences on the second sub-screen layer. */
void LoadEditorPromptTilemap_021f7b18(MicrogameEditor *editor, s32 alternate) {
    SetRomDirectory(&gMicrogameEditorFolder);
    gScreens[SCREEN_SUB].unknown60 = 5;
    gScreens[SCREEN_SUB].bgScroll[3][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[3][1] = 0;
    gScreens[SCREEN_SUB].unknown64 = 1;
    *(s32 *)((u8 *)&gScreens[SCREEN_SUB] + 0x70) = 3;
    if (alternate != 0) {
        LoadScreenTilemap(&gSubBg0, (s32) str_GTCEExpl0_NSCR, 0, 0);
    } else {
        LoadScreenTilemap(&gSubBg0, (s32) str_GTCEExpl1_NSCR, 0, 0);
    }
    FillTilemapRange(gSubBg3, 0U);
    FillTilemapSequence(gSubBg3, 4U, 7, 1U, 0x18U, 0x10U);
    FillTilemapSequence(gSubBg3, 4U, 0x14, 0xD181U, 0x1AU, 3U);
}

/* Loads the two halves of main-screen tilemap GTCEPlace1.NSCR/GTCEFill.NSCR, then draws
 * tile graphic 0 onto the second layer when `drawGraphic` is set, else
 * clears that layer. */
void LoadEditorRegionTilemap_021f81ac(MicrogameEditor *editor, s32 drawGraphic) {
    SetRomDirectory(&gMicrogameEditorFolder);
    LoadScreenTilemap(gBgLayers, (s32) str_GTCEPlace1_NSCR, 0, 0);
    LoadScreenTilemap(gBgLayers, (s32) str_GTCEFill_NSCR, 0x800, 0);
    if (drawGraphic != 0) {
        MapTileLayerToBg(&editor->tileGraphics[0], 0, 0, 0, 1U, 0, 0);
    } else {
        FillTilemapRange(&gMainBg3, 0U);
    }
    gScreens[SCREEN_MAIN].unknown64 = 3;
    *(s32 *)((u8 *)&gScreens[SCREEN_MAIN] + 0x70) = 2;
}

