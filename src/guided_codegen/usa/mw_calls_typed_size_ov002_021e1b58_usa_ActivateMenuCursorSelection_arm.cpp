/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateMenuCursorSelection ov002_021e1b58_usa_ActivateMenuCursorSelection
#define HasPendingNotice target_021e7700
#define gNoCallback target_020bfc00
#define SetAnimationActive target_0200ee2c
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define ShowMenuNotificationAndSetPos target_021e1cac
#define StartMaskTransition target_020463c0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* Bits of the message window's byte at +0xCC (0x24B4 in the scene). */
struct MessageWindowFlags {
  u8 low : 2, selected : 1, focus : 1, other : 4;
};
extern "C" {
extern MemberCallbackRecord gNoCallback, gShopSteps[];
void SetAnimationActive(void *, int), SetControlVisibility(void *, int),
    PlaySoundEffect(void *, int), ShowMenuNotificationAndSetPos(ShopScene *, u8 *),
    StartMaskTransition(void *, int, int, int);
int HasPendingNotice(ShopScene *);
}

/* Press callback of widget3DC4 (SHOP_STEP_ACTIVATE_CURSOR), acting only
 * while the message window's `selected` bit is set: stops the widget's
 * step and list275C's animation, hides sprites17900[1], plays sound 25,
 * then shows the pending notification when HasPendingNotice, else
 * opens the text widget, which switches to the open home
 * (SHOP_STEP_FOUR_OPTION_SCREEN) when done. */
extern "C" void ActivateMenuCursorSelection(ShopScene *scene,
                                                               u8 *widget) {
  if (((MessageWindowFlags *)(scene->base.messageWindow + 0xcc))->selected) {
    *(MemberCallbackRecord *)(widget + 92) = gNoCallback; /* step */
    SetAnimationActive(&scene->list275C, 0);
    SetControlVisibility(&scene->sprites17900[1], 0);
    PlaySoundEffect(scene->base.sounds[0], 25);
    if (HasPendingNotice(scene))
      ShowMenuNotificationAndSetPos(scene, widget);
    else {
      StartMaskTransition(&scene->textWidget, 2, 16, -1);
      MemberCallbackRecord p = gShopSteps[SHOP_STEP_FOUR_OPTION_SCREEN];
      p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      *(MemberCallbackRecord *)&scene->textWidget.done = p;
    }
  }
}
