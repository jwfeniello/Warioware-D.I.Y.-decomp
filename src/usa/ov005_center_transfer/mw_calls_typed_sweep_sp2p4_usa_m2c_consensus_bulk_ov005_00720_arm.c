/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowWifiDialogueError ov005_02201084_usa_m2c_consensus_bulk_sweep_sp2p4_value_0
#define GetTransferContext_020263b8 target_020263b8
#define IsTransferStateBReady target_020264d8
#define ShowWifiError target_02200164
#define ShowRequestFailed target_02200344
/* NAMES END */
#include "wwdiy/center_exchange.h"
int * GetTransferContext_020263b8();
int IsTransferStateBReady();
void ShowWifiError();
void ShowRequestFailed();

/* The progress window of the Wi-Fi dialogue has closed because of an error:
 * shows it; then the dialogue goes on (ResumeWifiDialogue, entries 63 and
 * 296). */
void ShowWifiDialogueError(CenterScene *scene) {
    extern const SceneCallback target_02205198_a902;
    extern const SceneCallback target_022058e0_a902;

    if (IsTransferStateBReady((void **) GetTransferContext_020263b8()) != 0) {
        ShowWifiError(scene, target_02205198_a902);
        return;
    }
    ShowRequestFailed(scene, target_022058e0_a902);
}
