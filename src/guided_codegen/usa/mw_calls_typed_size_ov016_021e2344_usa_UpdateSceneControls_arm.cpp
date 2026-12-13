/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PrepareShippedMessage ov016_021e2344_usa_UpdateSceneControls
#define GetSpriteShapeSizeIndex target_02007eb0
#define SetControlVisibility target_0200ea20
#define gPalettes target_021a0a6c
#define ReloadBackgroundPalettes target_02009b8c
#define ShowControlWithParams target_02012198
#define SetSceneControlsVisibility_021e2e78 target_021e2e78
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/ship_screen.h"
extern "C" {
extern SceneCallback gShipCallbacks[];
int GetSpriteShapeSizeIndex(int);
void ReloadBackgroundPalettes(BgLayer *);
void SetControlVisibility(ShipList *, int);
void ShowControlWithParams(SceneFade *, int, int, int, int);
void SetSceneControlsVisibility_021e2e78(ShipScreen *);
}

/* The colours of gPalettes[index], computed in bytes: indexing the array
 * makes the build relocate gPalettes + 4 instead of loading `colors` from
 * the element's address. */
#define PALETTE_COLORS(index)   (*(unsigned short **)(((index) * (int)sizeof(PaletteBuffer) + (unsigned char *)gPalettes) + 4))

/* SHIP_CB_FINALE_END, the fade's `done` after the truck left: blacks out
 * the backdrop of both screens' BG palettes, shows only OBJ on the sub
 * screen and OBJ and BG1 (the prompt) on the main one, hides the conveyor
 * and the truck, and fades in to the shipped message (SHIP_CB_SHOW_MESSAGE). */
extern "C" void PrepareShippedMessage(ShipScreen *ship) {
  int subBg = GetSpriteShapeSizeIndex(GRAPHICS_SUB_ENGINE | GRAPHICS_BG);
  PALETTE_COLORS(subBg)[PALETTE_BACKDROP] = 0;
  int mainBg = GetSpriteShapeSizeIndex(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG);
  PALETTE_COLORS(mainBg)[PALETTE_BACKDROP] = 0;
  ReloadBackgroundPalettes(gBgLayers);
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_OBJ;
  gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_OBJ | 2;
  SetSceneControlsVisibility_021e2e78(ship);
  SetControlVisibility(&ship->conveyorList, 0);
  SetControlVisibility(&ship->truckList, 0);
  ShowControlWithParams(&ship->fade, SCENE_FADE_IN, SHIP_FADE_FRAMES, 1, 1);
  SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_SHOW_MESSAGE);
}
