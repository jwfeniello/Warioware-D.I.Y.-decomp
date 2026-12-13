/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowHomeControls ov002_021e7668_usa_ShowSceneSelectionControls
#define SetControlVisibility target_0200ea20
#define StartMaskTransition target_020463c0
#define ShowPendingNotice target_021e77a8
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManagerHigh[];
extern MemberCallbackRecord gShopSteps[];
void SetControlVisibility(void *, int), StartMaskTransition(MenuMask *, int, int, int),
    ShowPendingNotice(ShopScene *);
}

/* Shows the home view's controls (the start routine, 0x021df79c): marks
 * the save dirty, shows the home list and widget3DC4 with
 * UpdateMenuCursorSelection (SHOP_STEP_UPDATE_CURSOR_B) as its step, opens
 * the text widget (MASK_ENABLED cleared, StartMaskTransition(widget,
 * 1, 8, -1)) and shows the pending notice in the message window
 * (ShowPendingNotice). */
extern "C" void ShowHomeControls(ShopScene *scene) {
  gSaveManagerHigh[0xb08] = 1; /* SaveManager.dirty */
  SetControlVisibility(&scene->homeList, 1);
  MemberCallbackRecord p = gShopSteps[SHOP_STEP_UPDATE_CURSOR_B];
  p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->widget3DC4.step = p;
  SetControlVisibility(&scene->widget3DC4, 1);
  scene->textWidget.bits &= ~4;
  StartMaskTransition(&scene->textWidget, 1, 8, -1);
  ShowPendingNotice(scene);
}
