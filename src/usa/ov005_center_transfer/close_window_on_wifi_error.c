#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_menu_ui.h"
void StopSoundEffect();
extern SceneCallback gNoCallback;
extern unsigned char *gCenterWork;
int GetTransferHolder();
int Transfer_HasError();           /* there is an error, reported or not */
int Transfer_HasReportedError();           /* an error is reported */
int Transfer_HasDownloadFailed();            /* statusNdFailed */
int Transfer_HasStorageFailed();            /* statusStorageFailed */
int IsWindowOpen();          /* the window is open */
int IsWindowClosed();        /* the window is closed */

/* Whether Nintendo WFC has an error to show: of the connection, of a storage
 * request (`storage`), a download (`download`) or a bad file. The waiting
 * window that is open is closed after its second, and the step cleared. */
int CloseWindowOnWifiError(CenterScene *scene, int storage, int download) {
    extern void SetCenterStep();
    int worker;
    int hasError;

    if (IsWindowClosed() != 0) {
        return 0;
    }
    worker = GetTransferHolder();
    hasError = Transfer_HasReportedError();
    if ((hasError == 0) && (Transfer_HasError(worker) == 0)) {
        if ((storage != 0) && (Transfer_HasStorageFailed(worker) != 0)) {
            hasError = 1;
        }
        if ((download != 0) && (Transfer_HasDownloadFailed(worker) != 0)) {
            hasError = 1;
        }
        if (CENTER_WIFI->failed != 0) {
            hasError = 1;
        }
    }
    if (hasError != 0) {
        if ((IsWindowOpen(scene) != 0) && (scene->timer >= CENTER_WINDOW_FRAMES)) {
            CancelPromptWindow(scene);
            SetCenterStep(scene, 0, gNoCallback);
            StopSoundEffect(scene->soundA, 0xF);
        }
        return 1;
    }
    return 0;
}
