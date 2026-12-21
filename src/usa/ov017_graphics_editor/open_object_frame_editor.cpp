typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern u8 gMessageBank[];
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
extern int gScreens[]; /* main screen settings (ScreenSettings in wwdiy/microgame_play.h) */
int GetObjectFrameTileCount(u8 *, int), GetObjectSize(u8 *, int),
    GetFreeObjectTileCount(u8 *);
u8 *GetMessageString(u8 *, int);
void PopulateObjectAnimationSelector(GraphicsObjectMenu *, int, int),
    RenderResizedAnimationFrames(GraphicsObjectMenu *, int, int, int),
    SetUpAnimationPlayer(GraphicsObjectMenu *, int), DrawAnimationNameLabel(GraphicsObjectMenu *),
    SetFrameEditorAnimation(GraphicsObjectMenu *, int, int),
    SetFrameEditorPanelCallback(GraphicsObjectMenu *, int, int, int),
    UpdateAnimationCostDisplay(GraphicsObjectMenu *, int, int, int, int),
    SetObjectCapacitySprite_021ff348(GraphicsObjectMenu *, int),
    SlideObjectNameLabel(GraphicsObjectMenu *, int), JumpObjectMotionToForwardEnd(void *),
    MoveDisplayObjectTo(GraphicsWidgetList *, int, int, int, int),
    SetHelpText(void *, u8 *), StartDisplayFade(void *, int, int, int, int);
}

/* Word 3 (0x0C) of the screen settings: probably a fade in progress. */
#define SCREEN_BUSY 3
#define HELP_OBJECT_SCREEN 0x110000

/* Opens the object screen for the chosen object: clears the busy flag,
 * stores the object's frame cost, fills the animation selector with its
 * animations and the chosen one, draws their frames at the object's
 * size, shows the object name, the frame panel and the free tile count,
 * closes controlC84, slides the tile counter back to x 0 and sets help
 * message 0x110000. While the screen settings are busy it also starts the
 * fade control in mode 1 (probably a fade in). */
extern "C" void OpenObjectFrameEditor(GraphicsObjectMenu *menu) {
  u8 **game = &gSaveManagerHigh.game;
  menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
  menu->frameCost = GetObjectFrameTileCount(*game, gGraphicsMenuObject);
  PopulateObjectAnimationSelector(menu, gGraphicsMenuObject, gGraphicsMenuAnimation);
  int size = GetObjectSize(*game, gGraphicsMenuObject);
  menu->selectorObject = gGraphicsMenuObject;
  RenderResizedAnimationFrames(menu, size, 0, 0);
  SetUpAnimationPlayer(menu, size);
  DrawAnimationNameLabel(menu);
  SetFrameEditorAnimation(menu, 1, 0);
  SetFrameEditorPanelCallback(menu, 0, 1, 1);
  UpdateAnimationCostDisplay(menu, 0, 1, 1, 0);
  SetObjectCapacitySprite_021ff348(menu, GetFreeObjectTileCount(*game));
  SlideObjectNameLabel(menu, 0);
  JumpObjectMotionToForwardEnd(menu->controlC84);
  MoveDisplayObjectTo(&menu->digitList, 0, 0, 8, 4);
  SetHelpText(menu->helpText, GetMessageString(gMessageBank, HELP_OBJECT_SCREEN));
  if (gScreens[SCREEN_BUSY])
    StartDisplayFade(menu->fadeControl, 1, 16, 1, 1);
}
