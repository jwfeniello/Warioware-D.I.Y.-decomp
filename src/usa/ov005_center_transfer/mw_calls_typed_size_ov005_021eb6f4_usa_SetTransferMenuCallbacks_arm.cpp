/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveStoreAfterError ov005_021eb6f4_usa_SetTransferMenuCallbacks
#define StartWifiDialogue target_022007c8
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kUnlockWfcMenuB gCenterSteps[356]  /* 021eb73c */
/* StartWfcConnection, see ConfirmWfcMenu (0x021ea54c). */
extern "C" void StartWifiDialogue(CenterScene *, SceneCallback done, SceneCallback failed, int mode);

/* The store's download failed and its message was read: disconnects. */
extern "C" void LeaveStoreAfterError(CenterScene *scene) {
  StartWifiDialogue(scene, gNoCallback, kUnlockWfcMenuB, 1);
}
