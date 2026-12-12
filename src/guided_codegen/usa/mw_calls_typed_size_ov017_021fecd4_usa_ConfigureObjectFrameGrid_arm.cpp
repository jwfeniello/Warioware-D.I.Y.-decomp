/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureObjectFrameGrid ov017_021fecd4_usa_ConfigureObjectFrameGrid
#define gGraphicsSelectorObject target_021a2ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define ResetAnimationIfActive target_0200e460
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define GetObjectSize target_02030fec
#define GetObjectArtFrameCount target_02031458
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsSelectorObject; /* object copied from */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
/* The size of an object and the frame count of animation (object, animation). */
u8 GetObjectSize(u8 *, int);
int GetObjectArtFrameCount(u8 *, int, int);
void SetSpriteAnimationIndex(u8 *, short), SetEntryAnimation(GraphicsWidget *, int, int),
    SetControlVisibility(GraphicsWidget *, int), ResetAnimationIfActive(GraphicsWidget *);
}

#define CALLBACK_SELECT_COPY_SOURCE 100 /* SelectFrameCopySource */
#define ICON_ANIMATION 165              /* + animation */
#define ICON_EMPTY 86                   /* + object size */

/* Sets up the frame copy grid for the source object (021a2ba4): an
 * animation with frames gets its icon, palette 0, SelectFrameCopySource as
 * its button's press handler and one frame tile per frame (animation 0,
 * 8 for the missing ones); an empty animation gets the empty icon, palette
 * 2 (probably greyed), no handler and no frame tiles. Shows OK and back,
 * turns every other menu button off and restarts OK and back. */
extern "C" void ConfigureObjectFrameGrid(GraphicsObjectMenu *menu) {
  int size;
  int i;
  u8 **owner;
  owner = &gSaveManagerHigh.game;
  size = GetObjectSize(*owner, gGraphicsSelectorObject);
  for (i = 0; i < 4; i++) {
    int frames = GetObjectArtFrameCount(*owner, gGraphicsSelectorObject, i);
    GraphicsWidget *icon = menu->animationWidgets + (i + ANIMATION_ICONS);
    GraphicsWidget *button = menu->animationWidgets + (i + ANIMATION_BUTTONS);
    GraphicsWidget *grid = menu->animationWidgets + ANIMATION_FRAME_TILES + i * 4;
    if (frames) {
      SetSpriteAnimationIndex(icon->image, i + ICON_ANIMATION);
      button->imagePalette = 0;
      MemberCallbackRecord cb = target_02205524[CALLBACK_SELECT_COPY_SOURCE];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)&button->pressCallback = cb;
      for (int j = 0; j < 4; j++)
        SetEntryAnimation(grid + j, 0, j < frames ? 0 : 8);
    } else {
      SetSpriteAnimationIndex(icon->image, size + ICON_EMPTY);
      button->imagePalette = 2;
      *(MemberCallbackRecord *)&button->pressCallback = gNoCallback;
      for (int j = 0; j < 4; j++)
        SetEntryAnimation(grid + j, 0, 8);
    }
  }
  SetControlVisibility(&menu->menuButtons[MENU_BUTTON_OK], 1);
  SetControlVisibility(&menu->menuButtons[MENU_BUTTON_BACK], 1);
  menu->menuButtons[MENU_BUTTON_EXIT].active = 0;
  menu->menuButtons[MENU_BUTTON_EDIT].active = 0;
  menu->menuButtons[MENU_BUTTON_CREATE].active = 0;
  menu->menuButtons[MENU_BUTTON_COPY].active = 0;
  menu->menuButtons[MENU_BUTTON_DELETE].active = 0;
  menu->menuButtons[MENU_BUTTON_RENAME].active = 0;
  menu->menuButtons[MENU_BUTTON_COPY_FROM_OBJECT].active = 0;
  menu->menuButtons[MENU_BUTTON_OK].active = 1;
  menu->menuButtons[MENU_BUTTON_CANCEL].active = 0;
  menu->menuButtons[MENU_BUTTON_BACK].active = 1;
  ResetAnimationIfActive(&menu->menuButtons[MENU_BUTTON_OK]);
  ResetAnimationIfActive(&menu->menuButtons[MENU_BUTTON_BACK]);
}
