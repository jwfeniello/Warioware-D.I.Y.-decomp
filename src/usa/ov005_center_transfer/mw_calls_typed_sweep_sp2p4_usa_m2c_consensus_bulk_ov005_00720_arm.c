/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowWifiDialogueError ov005_02201084_usa_m2c_consensus_bulk_sweep_sp2p4_value_0
#define GetTransferHolder target_020263b8
#define Transfer_HasReportedError target_020264d8
#define ShowWifiError target_02200164
#define ShowRequestFailed target_02200344
#define ShowWifiDialogueError_data_02205198 target_02205198_a902
#define ShowWifiDialogueError_data_022058e0 target_022058e0_a902
/* NAMES END */
#include "wwdiy/center_exchange.h"
int * GetTransferHolder();
int Transfer_HasReportedError();
void ShowWifiError();
void ShowRequestFailed();

/* The progress window of the Wi-Fi dialogue has closed because of an error:
 * shows it; then the dialogue goes on (ResumeWifiDialogue, entries 63 and
 * 296). */
void ShowWifiDialogueError(CenterScene *scene) {
    extern const SceneCallback ShowWifiDialogueError_data_02205198;
    extern const SceneCallback ShowWifiDialogueError_data_022058e0;

    if (Transfer_HasReportedError((void **) GetTransferHolder()) != 0) {
        ShowWifiError(scene, ShowWifiDialogueError_data_02205198);
        return;
    }
    ShowRequestFailed(scene, ShowWifiDialogueError_data_022058e0);
}
