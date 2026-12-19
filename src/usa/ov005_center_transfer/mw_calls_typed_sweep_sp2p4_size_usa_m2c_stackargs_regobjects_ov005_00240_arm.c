/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenWfcService ov005_021ea75c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open_s
#define gCenterStepOpenCrateOwnerPage target_02205ba0
#define SetCenterStep target_021fc004_a1051944562
#define StartCenterFadeOut target_0220276c_a1051944562
#define BeginStoreDownload target_021ea880
#define gNoCallback target_020bfc00
/* NAMES END */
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
