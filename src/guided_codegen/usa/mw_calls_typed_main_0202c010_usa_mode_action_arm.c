/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelPendingSaveOperation main_0202c010_usa_mode_action
#define WaitForDeviceWorkerThunk target_0200754c
#define FS_CancelFile target_02098ebc
/* NAMES END */
#include "wwdiy/save.h"

#define gBackupDevice target_0219f920  /* cartridge backup (save) device */
extern int gBackupDevice;
void WaitForDeviceWorkerThunk(int *device);
void FS_CancelFile(u8 *file);

/* Stops the save manager's pending load: cancels an async file read, or
 * waits for the card read thread. A running worker thread is left alone. */
void CancelPendingSaveOperation(SaveManager *manager) {
    switch (manager->loadState) {
    case SAVE_LOAD_FILE:
        FS_CancelFile(manager->file);
        return;
    case SAVE_LOAD_CARD:
        WaitForDeviceWorkerThunk(&gBackupDevice);
        return;
    case SAVE_LOAD_THREAD:
        break;
    }
}
