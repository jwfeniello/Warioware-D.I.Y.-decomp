/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSlotWidgetSlide ov002_021e59cc_usa_AnimateMenuSlotTransition
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define QueueCanvasToVram target_01ff87cc
#define ShowBoothOptionLogo target_021e7200
#define gScreens target_020c94f4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopBooth, gShopOption;
extern MemberCallbackRecord gShopSteps[];
void UpdateAnimationTimer(u8 *), StartWidgetMotionDefault(u8 *, int, int, int, int, int),
    QueueCanvasToVram(CanvasSurface *, int, int), ShowBoothOptionLogo(ShopScene *, int, int);
}

/* Starts the slot widget's slide (FocusSelectedMenuSlot, SelectMenuCategory
 * and SelectSingleMenuOption call it): clears the sub screen's words 0xE4
 * and 0x114 and BG1's y scroll and sets word 0xEC to 255, restarts the
 * widget's motion from its x over 8 frames to -255, and sets its step to
 * SetBgScrollFromControlX (SHOP_STEP_BG_SCROLL_FROM_X). The done callback
 * is InitMenuSlotDisplay when `show` is set, else CallClearBgFlagAndCallbacks;
 * when it is clear the logo image is also uploaded to sub BG1 (VRAM target
 * 0x25) and the booth option's panel tiles are loaded. */
extern "C" void StartSlotWidgetSlide(ShopScene *scene, int show) {
  SHOP_SCREEN_WORD(0x20C) = 0;
  SHOP_SCREEN_WORD(0x214) = 255;
  gScreens[SCREEN_SUB].bgScroll[1][1] = 0;
  SHOP_SCREEN_WORD(0x23C) = 0;
  u8 *motion = scene->slotWidget.motion;
  short initial = *(short *)(motion + 20); /* the motion's x */
  UpdateAnimationTimer(motion);
  StartWidgetMotionDefault(motion, 0, -1, initial, 0, 1);
  StartWidgetMotionDefault(motion, 8, -1, -255, 0, 0);
  MemberCallbackRecord step, shown, hidden, done;
  step = gShopSteps[SHOP_STEP_BG_SCROLL_FROM_X];
  step.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->slotWidget.step = step;
  if (show) {
    shown = gShopSteps[SHOP_STEP_INIT_SLOT_DISPLAY];
    shown.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    done = shown;
  } else {
    hidden = gShopSteps[SHOP_STEP_CLEAR_BG_FLAG];
    hidden.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    done = hidden;
  }
  *(MemberCallbackRecord *)&scene->slotWidget.done = done;
  if (!show) {
    QueueCanvasToVram(&scene->logoImage, 37, 0);
    ShowBoothOptionLogo(scene, gShopBooth, gShopOption);
  }
}
