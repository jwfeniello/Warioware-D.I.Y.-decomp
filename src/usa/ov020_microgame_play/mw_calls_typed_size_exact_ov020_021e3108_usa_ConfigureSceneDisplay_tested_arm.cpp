/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPlayOpening ov020_021e3108_usa_ConfigureSceneDisplay
#define CopyTilemapCellRange target_02008fc8
#define GetPaletteIndexForTarget target_02007eb0
#define SetTilemapFormatAndSize target_02008ddc
#define FillTilemapRange target_02008e20
#define StartPlayIntro target_021e32a8
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */

#include "wwdiy/microgame_play.h"
extern "C" {
int GetPaletteIndexForTarget(int flags);
int SetTilemapFormatAndSize(BgLayer *, int, int);
void QueueCanvasToVram(CanvasSurface *, int, int), FillTilemapRange(BgLayer *, int),
    CopyTilemapCellRange(BgLayer *, int, void *, int, int), StartPlayIntro(MicrogamePlay *);
}

/* How the set intro sets up the screens: ScreenSettings.unknown14 and
 * the visible layers (BG0 and OBJ). */
#define SET_INTRO_SCREEN_MODE 2
#define SET_INTRO_LAYERS (SCREEN_LAYER_BG0 | SCREEN_LAYER_OBJ)

/* Starts the scene's opening (called by the scene's init, 021df314). In
 * the set modes (PLAY_MODE_SETS, PLAY_MODE_SETS_TO_BOSS) it runs the set
 * intro (PLAY_STEP_SET_INTRO) from time 0: both screens show BG0 and
 * sprites, the backdrops turn black, and the BG canvas is copied to both
 * screens and laid out over the two BG0s. Otherwise StartPlayIntro
 * starts the intro directly. */
extern "C" void StartPlayOpening(MicrogamePlay *play) {
  if (gPlayMode == PLAY_MODE_SETS || gPlayMode == PLAY_MODE_SETS_TO_BOSS) {
    play->time = 0;
    play->previousTime = 0;
    PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_SET_INTRO);
    gScreens[SCREEN_MAIN].unknown14 = SET_INTRO_SCREEN_MODE;
    gScreens[SCREEN_SUB].unknown14 = SET_INTRO_SCREEN_MODE;
    gScreens[SCREEN_MAIN].layers = SET_INTRO_LAYERS;
    gScreens[SCREEN_SUB].layers = SET_INTRO_LAYERS;
    {
      PaletteBuffer *palette = &gPalettes[GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)];
      palette->colors[PALETTE_BACKDROP] = 0;
    }
    {
      PaletteBuffer *palette = &gPalettes[GetPaletteIndexForTarget(GRAPHICS_SUB_ENGINE | GRAPHICS_BG)];
      palette->colors[PALETTE_BACKDROP] = 0;
    }
    SetTilemapFormatAndSize(gBgLayers, 2, 0);
    SetTilemapFormatAndSize(&gSubBg0, 2, 0);
    QueueCanvasToVram(&play->surfaces[2], GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG, 0);
    FillTilemapRange(gBgLayers, 0);
    FillTilemapRange(&gSubBg0, 0);
    CopyTilemapCellRange(gBgLayers, 0, play->bgResources[2], 1920, 1536);
    CopyTilemapCellRange(gBgLayers, 2176, play->bgResources[2], 0, 1920);
    CopyTilemapCellRange(&gSubBg0, 0, play->bgResources[2], 384, 1536);
    CopyTilemapCellRange(&gSubBg0, 3712, play->bgResources[2], 0, 384);
  } else {
    StartPlayIntro(play);
  }
}
