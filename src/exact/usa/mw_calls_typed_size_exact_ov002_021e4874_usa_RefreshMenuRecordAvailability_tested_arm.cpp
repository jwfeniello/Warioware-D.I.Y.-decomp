/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForItemLoad ov002_021e4874_usa_RefreshMenuRecordAvailability
#define gSaveManager target_021a2d24
#define UpdateSaveLoad target_0202c054
#define SetAnimationActive target_0200ee2c
#define gNoCallback target_020bfc00
#define IsValidArchiveHeader target_0202da58
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* A callback of the scene's control, as a C++ pointer to member. */
struct ShopSceneControl { int vtable; };
typedef void (ShopSceneControl::*ControlCallback)();

extern "C" {
extern ControlCallback gNoCallback;
extern u8 gSaveManager[];
int IsValidArchiveHeader(u8 *);
u8 UpdateSaveLoad(u8 *, u8 *);
void SetAnimationActive(MenuSprite *, int);
}

/* Step run every frame while the chosen item loads into work buffer 0
 * (steps 53, 77 and 181): SHOP_FLAG_ITEM_READY follows UpdateSaveLoad;
 * once it reports the load done, sets SHOP_FLAG_10, stops the step, and
 * enables secondaryActionButtons[3] when the buffer holds a valid creation
 * (else stops its animation and locks it). */
extern "C" void WaitForItemLoad(ShopScene *scene, ShopControl *control) {
  u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
  ((ShopFlagBits *)&scene->flags)->itemReady = UpdateSaveLoad(gSaveManager, data);
  if (!((ShopFlagBits *)&scene->flags)->itemReady)
    return;
  ((ShopFlagBits *)&scene->flags)->bit4 = 1;
  *(ControlCallback *)&control->step = gNoCallback;
  if (!data || !IsValidArchiveHeader(data)) {
    SetAnimationActive(&scene->secondaryActionButtons[3], 0);
    scene->secondaryActionButtons[3].flags |= SCENE_CONTROL_LOCKED;
  } else {
    SetAnimationActive(&scene->secondaryActionButtons[3], 1);
    scene->secondaryActionButtons[3].flags &= ~SCENE_CONTROL_LOCKED;
  }
}
