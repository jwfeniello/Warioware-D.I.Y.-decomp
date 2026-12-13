/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectHomeOption ov002_021e7ba8_usa_SelectFourOptionMenuEntry
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gNoCallback target_020bfc00
#define SetMenuPanelControlsVisibility target_021e751c
#define ResetMenuOptionState target_021e6690
#define SetMenuMessageTextIfReady target_021eb284
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
#define PushControlAnimationKeyframe target_0200d840
#define SetExitButtonEnabled target_021e9b38
#define SetAnimationActive target_0200ee2c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern MemberCallbackRecord gNoCallback;
extern int gShopBooth, gShopEntryMode;
void SetMenuPanelControlsVisibility(ShopScene *), SetEntryAnimation(MenuSprite *, int, int),
    ResetMenuOptionState(ShopScene *, MenuSprite *), SetMenuMessageTextIfReady(ShopScene *, int),
    SetControlVisibility(void *, int), MoveControlToControl(MenuSprite *, MenuSprite *),
    MoveSpriteToObjectPos(MenuSprite *, MenuSprite *, int, int), PushControlAnimationKeyframe(u8 *, int);
}
extern "C" void SetExitButtonEnabled(ShopScene *, int, MemberCallbackRecord),
    SetAnimationActive(MenuSprite *, int);

/* Selects option `choice` of the home view, one per booth (homeSprites[5]-[8]):
 * sets gShopBooth to it, shows its description (message 0x50000 + booth,
 * only in entry mode 0) and moves the marker (homeSprites[4]) onto it, at
 * once when `immediate` is set, otherwise sliding over 8 frames. A choice
 * outside 0-3 hides the marker and stops actionButtons[1]. With
 * `immediate` it first shows the home list and the paired sprites. */
extern "C" void SelectHomeOption(ShopScene *scene, int choice, int immediate) {
  if (immediate) {
    SetMenuPanelControlsVisibility(scene);
    SetControlVisibility(&scene->homeList, 1);
    SetExitButtonEnabled(scene, 1, gNoCallback);
  }
  for (int i = 0; i < SHOP_BOOTHS; i++) {
    MenuSprite *option = &scene->homeSprites[SHOP_HOME_OPTIONS + i];
    SetEntryAnimation(option, 0, 0);
    ResetMenuOptionState(scene, option);
  }
  gShopBooth = choice;
  if (choice >= 0 && choice < SHOP_BOOTHS) {
    if (!gShopEntryMode) {
      SetMenuMessageTextIfReady(scene, choice + SHOP_MSG_HOME_OPTION);
    }
    SetControlVisibility(&scene->homeSprites[SHOP_HOME_MARKER], 1);
    if (immediate) {
      MoveControlToControl(&scene->homeSprites[SHOP_HOME_MARKER], &scene->homeSprites[gShopBooth]);
    } else {
      MoveSpriteToObjectPos(&scene->homeSprites[SHOP_HOME_MARKER], &scene->homeSprites[gShopBooth], 8, 4);
    }
    SetEntryAnimation(&scene->homeSprites[SHOP_HOME_OPTIONS + gShopBooth], 0, 1);
    /* Through a pointer to the array: scene->homeSprites[...].motion
     * compiles differently (adds 0x24 to the base before the multiply). */
    MenuSprite *sprites = scene->homeSprites;
    PushControlAnimationKeyframe(sprites[SHOP_HOME_OPTIONS + gShopBooth].motion, 4);
  } else {
    SetControlVisibility(&scene->homeSprites[SHOP_HOME_MARKER], 0);
    SetAnimationActive(&scene->actionButtons[1], 0);
  }
}
