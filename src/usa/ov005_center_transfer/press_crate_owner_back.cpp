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
