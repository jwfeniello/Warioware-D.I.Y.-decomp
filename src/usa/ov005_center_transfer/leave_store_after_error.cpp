#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kUnlockWfcMenuB gCenterSteps[356]  /* 021eb73c */
/* StartWfcConnection, see ConfirmWfcMenu (0x021ea54c). */
extern "C" void StartWifiDialogue(CenterScene *, SceneCallback done, SceneCallback failed, int mode);

/* The store's download failed and its message was read: disconnects. */
extern "C" void LeaveStoreAfterError(CenterScene *scene) {
  StartWifiDialogue(scene, gNoCallback, kUnlockWfcMenuB, 1);
}
