/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenObjectFrameEditor ov017_021f8a0c_usa_OpenObjectFrameEditor
#define gGraphicsMenuObject target_021a2c64
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define gGraphicsMenuAnimation target_021a2ba0
#define gScreens target_020c94f4
#define GetObjectFrameTileCount target_0203127c
#define GetObjectSize target_02030fec
#define GetFreeObjectTileCount target_0203135c
#define GetMessageString target_0200c3cc
#define PopulateObjectAnimationSelector target_021fd148
#define RenderResizedAnimationFrames target_021fdd2c
#define SetUpAnimationPlayer target_021ff4e0
#define DrawAnimationNameLabel target_021fe188
#define SetFrameEditorAnimation target_021fefd0
#define SetFrameEditorPanelCallback target_021ff044
#define UpdateAnimationCostDisplay target_021ff0c4
#define SetObjectCapacitySprite_021ff348 target_021ff348
#define SetObjectNameLabelsActive target_021fefa4
#define CloseControlIfOpen target_0200e4a4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetModeIfChanged target_020176c4
#define ShowControlWithParams target_02012198
/* NAMES END */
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
    SetObjectNameLabelsActive(GraphicsObjectMenu *, int), CloseControlIfOpen(void *),
    MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, int, int, int, int),
    SetModeIfChanged(void *, u8 *), ShowControlWithParams(void *, int, int, int, int);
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
  SetObjectNameLabelsActive(menu, 0);
  CloseControlIfOpen(menu->controlC84);
  MoveWidgetToAbsolutePositionAlt(&menu->digitList, 0, 0, 8, 4);
  SetModeIfChanged(menu->helpText, GetMessageString(gMessageBank, HELP_OBJECT_SCREEN));
  if (gScreens[SCREEN_BUSY])
    ShowControlWithParams(menu->fadeControl, 1, 16, 1, 1);
}
