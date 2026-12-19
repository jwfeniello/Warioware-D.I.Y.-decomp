/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveShop ov002_021e4fa0_usa_m2c
#define CallClearBgFlagAndCallbacks ov002_021e5434_usa_m2c
#define OpenShopRecordMusic ov002_021e4e80_usa_m2c
#define ReplaceSceneMode target_02002288
#define ReturnToPreviousScene target_020022b0
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define ClearBgFlagAndCallbacks target_021e5390
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
/* NAMES END */
typedef int s32;
#include "wwdiy/shop.h"

/* Declared without prototypes, as the matched code was compiled. */
s32 ReplaceSceneMode();
s32 ReturnToPreviousScene();
s32 CloseSceneFileAndWaitDevice();
s32 ClearBgFlagAndCallbacks();
extern s32 gSaveManager;
extern s32 gSaveWorkBuffer;

/* Step: waits for the save file to close, then marks the scene manager's
 * scene as finished (ReturnToPreviousScene), probably leaving the shop. */
void LeaveShop(ShopScene *scene) {
    CloseSceneFileAndWaitDevice(&gSaveManager, &gSaveWorkBuffer);
    ReturnToPreviousScene(scene->base.manager);
}

/* Step wrapper around ClearBgFlagAndCallbacks. */
void CallClearBgFlagAndCallbacks(void) {
    ClearBgFlagAndCallbacks();
}

/* Step: waits for the save file to close, then requests scene mode 0x11.
 * 0x02002288 (named ReplaceSceneMode) stores the mode at manager + 0x70
 * as RequestSceneMode does, but sets the flag at + 0xA0 instead of + 0xA1. */
void OpenShopRecordMusic(ShopScene *scene) {
    CloseSceneFileAndWaitDevice(&gSaveManager, &gSaveWorkBuffer);
    ReplaceSceneMode(scene->base.manager, 0x11);
}
