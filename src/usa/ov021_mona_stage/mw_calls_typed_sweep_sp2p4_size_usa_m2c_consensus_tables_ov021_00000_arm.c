/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_UpdateCommand ov021_021e9708_usa_m2c_consensus_tables_sweep_sp2p4_array5_s
#define MonaStage_UpdateResult ov021_021e98c8_usa_m2c_consensus_tables_sweep_sp2p4_array5_s
#define LoadPaletteFromMemory target_02007bac
#define LoadSceneBackgroundCharData target_02008a28
#define LoadTileResourceAt target_02008fac
#define gScreens target_020c94f4
#define GetPaletteIndexForTarget target_02007eb0
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern MonaStageTables gMonaTables;
extern int gMonaZoomTopChars[], gMonaZoomBottomChars[];
extern u8 gMonaZoomPalette[];
int GetPaletteIndexForTarget(int);
unsigned int LoadPaletteFromMemory(PaletteBuffer *, void *, int, int, unsigned int);
void LoadSceneBackgroundCharData(int, int, int, int);
void LoadTileResourceAt(BgLayer *, int, Tilemap *);

/* Hook updateCommand: the zoom into the microgame. From tick 1 a hole
 * grows out of the dark end of the corridor, one picture a tick, until the
 * microgame fills the bottom screen; from tick 6 its green rises on the
 * top screen too, and stays just below the sign. */
void MonaStage_UpdateCommand(MonaStage *stage, int time) {
    int tick;
    int bottom;
    int top;

    if ((time >= 0) && (time <= PLAY_COMMAND_TICKS * PLAY_TICK)) {
        tick = STAGE_TICKS(time);
        bottom = tick - 1;
        if (bottom < 0) {
            bottom = 0;
        }
        top = tick - 6;
        if (top >= 4) {
            top = 3;
        }
        if (bottom >= 6) {
            gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG2;
        } else {
            LoadPaletteFromMemory(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaZoomPalette, 0, 0, STAGE_PALETTE_BYTES);
            LoadSceneBackgroundCharData(STAGE_BOTTOM_BG | 2, gMonaZoomBottomChars[bottom], 0, 1);
            LoadTileResourceAt(&gMainBg2, 0, &stage->zoomBottom[bottom]);
        }
        if (top >= 0) {
            LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), gMonaZoomPalette, 0, 0, STAGE_PALETTE_BYTES);
            LoadSceneBackgroundCharData(STAGE_TOP_BG | 2, gMonaZoomTopChars[top], 0, 1);
            LoadTileResourceAt(&gSubBg2, 0, &stage->zoomTop[top]);
        }
    }
}

/* Hook updateResult: the zoom of updateCommand backwards, over 10 ticks;
 * the top screen ends on the plain corridor ceiling. */
void MonaStage_UpdateResult(MonaStage *stage, int time) {
    int tick;
    int bottom;
    int top;

    tick = PLAY_RESULT_TICKS - STAGE_TICKS(time);
    bottom = tick - 1;
    if (bottom < 0) {
        bottom = 0;
    }
    top = tick - 6;
    if (top >= 4) {
        top = 3;
    }
    if (bottom >= 6) {
        gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG2;
    } else {
        gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG2;
        LoadPaletteFromMemory(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaZoomPalette, 0, 0, STAGE_PALETTE_BYTES);
        LoadSceneBackgroundCharData(STAGE_BOTTOM_BG | 2, gMonaZoomBottomChars[bottom], 0, 1);
        LoadTileResourceAt(&gMainBg2, 0, &stage->zoomBottom[bottom]);
    }
    if (top >= 0) {
        LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), gMonaZoomPalette, 0, 0, STAGE_PALETTE_BYTES);
        LoadSceneBackgroundCharData(STAGE_TOP_BG | 2, gMonaZoomTopChars[top], 0, 1);
        LoadTileResourceAt(&gSubBg2, 0, &stage->zoomTop[top]);
        return;
    }
    LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), (void *)gMonaTables.walkTopPalettes[5], 0, 0, STAGE_PALETTE_BYTES);
    LoadSceneBackgroundCharData(STAGE_TOP_BG | 2, gMonaTables.walkTopChars[5], 0, 1);
    LoadTileResourceAt(&gSubBg2, 0, &stage->walkTop[5]);
}
