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
