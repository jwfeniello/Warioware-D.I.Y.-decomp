/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveCreationToSlotAndWait main_0202c288_usa_narrow_args
#define WaitForDeviceWorker target_02007580
#define FindFreeCreationBlock target_0202c4b0
#define WriteCreationToShelf target_0202c600_a2662840387
#define StartClearFreeCreationBlock target_0202c4e0_a3197533978
/* NAMES END */
#include "wwdiy/save.h"

#define gBackupDevice target_0219f920  /* cartridge backup (save) device */
extern int gBackupDevice;
int FindFreeCreationBlock(SaveManager *manager, int kind);
void WaitForDeviceWorker(int *device);

/* Stores the creation being written (SaveManager.writeRecord) in a free
 * cartridge block of kind `kind` and puts it in slot `slot`, waiting for the
 * device after each step. Does nothing when every id is taken. */
void SaveCreationToSlotAndWait(SaveManager *manager, int kind, int slot) {
    /* Declared here with five arguments; the routine uses three. */
    extern void WriteCreationToShelf(SaveManager *, int, int, int, int);
    /* Starts the device thread on the free block (probably clearing it). */
    extern void StartClearFreeCreationBlock(SaveManager *, int);

    if (FindFreeCreationBlock(manager, kind) != 0) {
        StartClearFreeCreationBlock(manager, kind);
        WaitForDeviceWorker(&gBackupDevice);
        WriteCreationToShelf(manager, kind, slot, 0, 0);
        WaitForDeviceWorker(&gBackupDevice);
    }
}
