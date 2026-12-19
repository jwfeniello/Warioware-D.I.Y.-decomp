/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCrateOwnerPage ov005_021eb9e0_usa_OpenTransferPromptOrResetSlot
#define gCenterStepLeaveCrateOwnerOffline_2 target_02205a98
#define ShowWifiErrorWhenClosed target_022005a0
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_RequestOperationCEnabled target_020267d0
#define CanRunStep target_021fc1d8
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepLeaveCrateOwnerOffline_2;
#define kLeaveCrateOwnerOffline gCenterStepLeaveCrateOwnerOffline_2  /* 021eba90 */
extern "C" {
/* 1 when a lost connection or an error opened its message. */
int ShowWifiErrorWhenClosed(CenterScene *, SceneCallback onDisconnected, SceneCallback onFailed);
int GetTransferContext_020263b8();                 /* the Wi-Fi worker */
void Transfer_RequestOperationCEnabled(int worker, int enabled);
}

/* Step of the Warehouse's menu: an error ends with the Wi-Fi menu; while
 * there is none, the storage service is kept off. */
extern "C" void UpdateCrateOwnerPage(CenterScene *scene) {
  if (CanRunStep(scene) && 
      !ShowWifiErrorWhenClosed(scene, kLeaveCrateOwnerOffline, gNoCallback)) {
    Transfer_RequestOperationCEnabled(GetTransferContext_020263b8(), 0);
  }
}
