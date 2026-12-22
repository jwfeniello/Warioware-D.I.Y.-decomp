#include "wwdiy/save.h"

#define gBackupDevice target_0219f920  /* cartridge backup (save) device */
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"
int FindFreeCreationBlock(SaveManager *manager, int kind);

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
