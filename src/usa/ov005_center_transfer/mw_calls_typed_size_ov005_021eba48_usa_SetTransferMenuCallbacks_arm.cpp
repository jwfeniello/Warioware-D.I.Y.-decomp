/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressCrateOwnerBack ov005_021eba48_usa_SetTransferMenuCallbacks
#define gCenterStepResumeCrateOwnerPageB target_02205a90
#define StartWifiDialogue target_022007c8
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepResumeCrateOwnerPageB;
#define kResumeCrateOwnerPageB gCenterStepResumeCrateOwnerPageB  /* 021ec82c */
#define kLeaveCrateOwnerPage gCenterSteps[349]  /* 021ec87c */
/* StartWfcConnection, see ConfirmWfcMenu (0x021ea54c). */
extern "C" void StartWifiDialogue(CenterScene *, SceneCallback done, SceneCallback failed, int mode);

/* "Back" in the Warehouse's menu: disconnects from Nintendo WFC and returns
 * to the Wi-Fi menu. */
extern "C" void PressCrateOwnerBack(CenterScene *scene) {
  StartWifiDialogue(scene, kResumeCrateOwnerPageB, kLeaveCrateOwnerPage, 2);
}
