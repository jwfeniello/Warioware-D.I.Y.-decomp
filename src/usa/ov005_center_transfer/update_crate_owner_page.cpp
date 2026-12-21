#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepLeaveCrateOwnerOffline_2;
#define kLeaveCrateOwnerOffline gCenterStepLeaveCrateOwnerOffline_2  /* 021eba90 */
extern "C" {
/* 1 when a lost connection or an error opened its message. */
int ShowWifiErrorWhenClosed(CenterScene *, SceneCallback onDisconnected, SceneCallback onFailed);
int GetTransferHolder();                 /* the Wi-Fi worker */
void Transfer_RequestOperationCEnabled(int worker, int enabled);
}

/* Step of the Warehouse's menu: an error ends with the Wi-Fi menu; while
 * there is none, the storage service is kept off. */
extern "C" void UpdateCrateOwnerPage(CenterScene *scene) {
  if (CanRunStep(scene) && 
      !ShowWifiErrorWhenClosed(scene, kLeaveCrateOwnerOffline, gNoCallback)) {
    Transfer_RequestOperationCEnabled(GetTransferHolder(), 0);
  }
}
