/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveAndReleaseScene ov002_021e4fa0_usa_m2c
#define CallClearBgFlagAndCallbacks ov002_021e5434_usa_m2c
#define SaveAndCloseScene ov002_021e4e80_usa_m2c
#define ReplaceSceneMode target_02002288
#define ReturnToPreviousScene target_020022b0
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define ClearBgFlagAndCallbacks target_021e5390
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
/* NAMES END */
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"

/* Declared without prototypes, as the matched code was compiled. */
 ReplaceSceneMode();
 ReturnToPreviousScene();
 CloseSceneFileAndWaitDevice();
 ClearBgFlagAndCallbacks();
extern M2C_UNK gSaveManager;
extern M2C_UNK gSaveWorkBuffer;

/* Step: waits for the save file to close, then marks the scene manager's
 * scene as finished (ReturnToPreviousScene), probably leaving the shop. */
void SaveAndReleaseScene(ShopScene *scene) {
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
void SaveAndCloseScene(ShopScene *scene) {
    CloseSceneFileAndWaitDevice(&gSaveManager, &gSaveWorkBuffer);
    ReplaceSceneMode(scene->base.manager, 0x11);
}
