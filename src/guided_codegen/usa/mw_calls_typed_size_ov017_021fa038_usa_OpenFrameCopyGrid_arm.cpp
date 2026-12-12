/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenFrameCopyGrid ov017_021fa038_usa_OpenFrameCopyGrid
#define gGraphicsSelectorObject target_021a2ba4
#define gGraphicsMenuObject target_021a2c64
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define gGraphicsMenuAnimation target_021a2ba0
#define GetObjectSize target_02030fec
#define GetFreeObjectTileCount target_0203135c
#define CountObjectAnimations target_02031408
#define CountArtBlocks target_02031200
#define GetObjectArtFrameCount target_02031458
#define GetMessageString target_0200c3cc
#define PopulateObjectAnimationSelector target_021fd148
#define RenderResizedAnimationFrames target_021fdd2c
#define SetUpAnimationPlayer target_021ff4e0
#define DrawAnimationNameLabel target_021fe188
#define SetFrameEditorPanelCallback target_021ff044
#define UpdateAnimationCostDisplay target_021ff0c4
#define SetObjectCapacitySprite_021ff348 target_021ff348
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetModeIfChanged target_020176c4
#define ShowFrameCopyPrompt target_021fda78
#define ConfigureObjectFrameGrid target_021fecd4
#define UpdateFrameCopyOkButton target_021feef0
#define SetControlPositionAndRefresh target_0200ef44
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern u8 gMessageBank[];
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
extern int gGraphicsSelectorObject;                  /* object of the animation selector */
extern MemberCallbackRecord target_02205524[]; /* the object screen's callback table */
int GetObjectSize(u8 *, int), GetFreeObjectTileCount(u8 *);
int CountObjectAnimations(u8 *, int), CountArtBlocks(u8 *, int, int),
    GetObjectArtFrameCount(u8 *, int, int); /* frame count of an animation */
u8 *GetMessageString(u8 *, int);
void PopulateObjectAnimationSelector(GraphicsObjectMenu *, int, int),
    RenderResizedAnimationFrames(GraphicsObjectMenu *, int, int, int),
    SetUpAnimationPlayer(GraphicsObjectMenu *, int), DrawAnimationNameLabel(GraphicsObjectMenu *),
    SetFrameEditorPanelCallback(GraphicsObjectMenu *, int, int, int),
    UpdateAnimationCostDisplay(GraphicsObjectMenu *, int, int, int, int),
    SetObjectCapacitySprite_021ff348(GraphicsObjectMenu *, int),
    MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, int, int, int, int),
    SetModeIfChanged(void *, u8 *);
void ShowFrameCopyPrompt(GraphicsObjectMenu *), ConfigureObjectFrameGrid(GraphicsObjectMenu *),
    UpdateFrameCopyOkButton(GraphicsObjectMenu *),
    SetControlPositionAndRefresh(GraphicsWidgetList *, int, int);
}

/* Entries of the callback table. */
#define CALLBACK_CONFIRM_SOURCE 7  /* ConfirmFrameCopySize */
#define CALLBACK_BACK_TO_SOURCE 64 /* PositionGraphicsToolControls */
#define HELP_FRAME_COPY_GRID 0x110002

/* Opens the frame copy grid (table entries 54 and 67), where the
 * animation to copy is chosen among the selector object's: clears the
 * busy flag, fills the selector with the object's animations and draws
 * them, shows the copy prompt and the grid, and the cost of the copy.
 * When the chosen object has a single animation, the free tile count
 * includes that animation's tiles. When no animation was chosen yet it
 * also shows the object name and the frame panel. Slides the tile counter
 * to x 8 and the animation list to (30, 23), gives OK
 * ConfirmFrameCopySize and back PositionGraphicsToolControls, and sets
 * help message 0x110002. */
extern "C" void OpenFrameCopyGrid(GraphicsObjectMenu *menu) {
  menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
  int animation = menu->animation;
  bool first = animation == -1;
  PopulateObjectAnimationSelector(menu, gGraphicsSelectorObject, animation);
  u8 **game = &gSaveManagerHigh.game;
  int size = GetObjectSize(*game, gGraphicsSelectorObject);
  menu->selectorObject = gGraphicsSelectorObject;
  RenderResizedAnimationFrames(menu, size, 0, 0);
  SetUpAnimationPlayer(menu, size);
  ShowFrameCopyPrompt(menu);
  ConfigureObjectFrameGrid(menu);
  UpdateFrameCopyOkButton(menu);
  if (CountObjectAnimations(*game, gGraphicsMenuObject) == 1) {
    int remaining = GetFreeObjectTileCount(*game);
    SetObjectCapacitySprite_021ff348(menu, remaining + CountArtBlocks(*game, gGraphicsMenuObject,
                                                       gGraphicsMenuAnimation));
  }
  if (first) {
    int frames = GetObjectArtFrameCount(*game, gGraphicsSelectorObject, menu->animation);
    DrawAnimationNameLabel(menu);
    SetFrameEditorPanelCallback(menu, 20, 1, frames >= 1 ? 1 : 0);
    UpdateAnimationCostDisplay(menu, 20, 1, frames >= 1 ? 1 : 0, 1);
  }
  MoveWidgetToAbsolutePositionAlt(&menu->digitList, 8, 0, 8, 4);
  SetControlPositionAndRefresh(&menu->animationList, 30, 23);
  {
    MemberCallbackRecord cb = target_02205524[CALLBACK_CONFIRM_SOURCE];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->menuButtons[MENU_BUTTON_OK].pressCallback = cb;
  }
  {
    MemberCallbackRecord cb = target_02205524[CALLBACK_BACK_TO_SOURCE];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->menuButtons[MENU_BUTTON_BACK].pressCallback = cb;
  }
  SetModeIfChanged(menu->helpText, GetMessageString(gMessageBank, HELP_FRAME_COPY_GRID));
}
