#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern u8 gMessageBank[];
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
extern int gGraphicsSelectorObject;                  /* object of the animation selector */
extern MemberCallbackRecord target_02205524[]; /* the object screen's callback table */
int GetObjectSize(u8 *, int), GetFreeObjectTileCount(u8 *);
int CountObjectArts(u8 *, int), CountArtBlocks(u8 *, int, int),
    GetObjectArtFrameCount(u8 *, int, int); /* frame count of an animation */
u8 *GetMessageString(u8 *, int);
void PopulateObjectAnimationSelector(GraphicsObjectMenu *, int, int),
    RenderResizedAnimationFrames(GraphicsObjectMenu *, int, int, int),
    SetUpAnimationPlayer(GraphicsObjectMenu *, int), DrawAnimationNameLabel(GraphicsObjectMenu *),
    SetFrameEditorPanelCallback(GraphicsObjectMenu *, int, int, int),
    UpdateAnimationCostDisplay(GraphicsObjectMenu *, int, int, int, int),
    SetObjectCapacitySprite_021ff348(GraphicsObjectMenu *, int),
    MoveDisplayObjectTo(GraphicsWidgetList *, int, int, int, int),
    SetHelpText(void *, u8 *);
void ShowFrameCopyPrompt(GraphicsObjectMenu *), ConfigureObjectFrameGrid(GraphicsObjectMenu *),
    UpdateFrameCopyOkButton(GraphicsObjectMenu *),
    PlaceDisplayObject(GraphicsWidgetList *, int, int);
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
  if (CountObjectArts(*game, gGraphicsMenuObject) == 1) {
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
  MoveDisplayObjectTo(&menu->digitList, 8, 0, 8, 4);
  PlaceDisplayObject(&menu->animationList, 30, 23);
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
  SetHelpText(menu->helpText, GetMessageString(gMessageBank, HELP_FRAME_COPY_GRID));
}
