/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseWindowOnWifiError ov005_022004ac_usa_m2c_regobjects_sweep_sp2p4_registers_open
#define StopSoundEffect target_02005bb0
#define CancelPromptWindow target_020387d4
#define gNoCallback target_020bfc00
#define GetTransferContext_020263b8 target_020263b8
#define IsTransferStateAReady target_020264ac
#define IsTransferStateBReady target_020264d8
#define Transfer_GetByte31E7 target_02026714
#define Transfer_GetByte31F7 target_020267f0
#define IsWindowOpen target_02202b54
#define IsWindowClosed target_02202b90
#define SetCenterStep target_021fc004_a3846334523
/* NAMES END */
#include "wwdiy/center_exchange.h"
void StopSoundEffect();
void CancelPromptWindow();
extern SceneCallback gNoCallback;
extern unsigned char *gCenterWork;
int GetTransferContext_020263b8();
int IsTransferStateAReady();           /* there is an error, reported or not */
int IsTransferStateBReady();           /* an error is reported */
int Transfer_GetByte31E7();            /* statusNdFailed */
int Transfer_GetByte31F7();            /* statusStorageFailed */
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
    worker = GetTransferContext_020263b8();
    hasError = IsTransferStateBReady();
    if ((hasError == 0) && (IsTransferStateAReady(worker) == 0)) {
        if ((storage != 0) && (Transfer_GetByte31F7(worker) != 0)) {
            hasError = 1;
        }
        if ((download != 0) && (Transfer_GetByte31E7(worker) != 0)) {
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
