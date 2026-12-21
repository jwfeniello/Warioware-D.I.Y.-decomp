#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepOpenCrateOwnerPage;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
#define kOpenCrateOwnerPage gCenterStepOpenCrateOwnerPage  /* 021ea814 */
void BeginStoreDownload(CenterScene *scene);

/* Connected to Nintendo WFC: fades to the Warehouse, or downloads what the
 * NinSoft Store has. */
void OpenWfcService(CenterScene *scene) {
    int choice;

    choice = scene->wfcChoice;
    switch (choice) {
    case CENTER_WFC_WAREHOUSE:
        StartCenterFadeOut(scene, kOpenCrateOwnerPage, 1U, 1, 1);
        SetCenterStep(scene, 0, gNoCallback);
        return;
    case CENTER_WFC_STORE:
        BeginStoreDownload(scene);
        return;
    }
}
