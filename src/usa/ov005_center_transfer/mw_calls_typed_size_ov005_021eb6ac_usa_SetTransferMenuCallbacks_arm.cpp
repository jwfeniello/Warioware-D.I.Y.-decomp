/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveClosedStore ov005_021eb6ac_usa_SetTransferMenuCallbacks
#define StartWifiDialogue target_022007c8
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kUnlockWfcMenuB gCenterSteps[357]  /* 021eb73c */
/* StartWfcConnection, see ConfirmWfcMenu (0x021ea54c). */
extern "C" void StartWifiDialogue(CenterScene *, SceneCallback done, SceneCallback failed, int mode);

/* "OK" of "The NinSoft Store is closed.": disconnects; the Wi-Fi menu
 * stays. */
extern "C" void LeaveClosedStore(CenterScene *scene) {
  StartWifiDialogue(scene, gNoCallback, kUnlockWfcMenuB, 1);
}
