typedef int s32;
#include "wwdiy/shop.h"

/* Declared without prototypes, as the matched code was compiled. */
s32 ReplaceSceneMode();
s32 ReturnToPreviousScene();
s32 FinishCreationLoad();
s32 EndPanelSlide();
extern s32 gSaveManager;
extern s32 gSaveWorkBuffer;

/* Step: waits for the save file to close, then marks the scene manager's
 * scene as finished (ReturnToPreviousScene), probably leaving the shop. */
void LeaveShop(ShopScene *scene) {
    FinishCreationLoad(&gSaveManager, &gSaveWorkBuffer);
    ReturnToPreviousScene(scene->base.manager);
}

/* Step wrapper around EndPanelSlide. */
void CallClearBgFlagAndCallbacks(void) {
    EndPanelSlide();
}

/* Step: waits for the save file to close, then requests scene mode 0x11.
 * 0x02002288 (named ReplaceSceneMode) stores the mode at manager + 0x70
 * as RequestSceneMode does, but sets the flag at + 0xA0 instead of + 0xA1. */
void OpenShopRecordMusic(ShopScene *scene) {
    FinishCreationLoad(&gSaveManager, &gSaveWorkBuffer);
    ReplaceSceneMode(scene->base.manager, 0x11);
}
