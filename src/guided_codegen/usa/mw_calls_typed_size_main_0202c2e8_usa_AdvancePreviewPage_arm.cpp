/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwitchSaveCopy main_0202c2e8_usa_AdvancePreviewPage
#define StartCardWriteThread target_02007188
/* NAMES END */
#include "wwdiy/save.h"

#define gBackupDevice target_0219f920  // cartridge backup (save) device
extern "C" {
extern u8 gBackupDevice[];
// Starts the device thread on `size` bytes at `offset` (no buffer).
void StartCardWriteThread(void *device, int offset, int size);
}

// Moves the save manager to the other copy of the save record (copyIndex
// 0 <-> 1) and starts the device thread on that copy's 0x3000 bytes,
// probably to prepare it for the next write.
extern "C" void SwitchSaveCopy(SaveManager *manager) {
  ++manager->copyIndex;
  while (manager->copyIndex > SAVE_COPIES - 1)
    manager->copyIndex -= SAVE_COPIES;
  while (manager->copyIndex < 0)
    manager->copyIndex += SAVE_COPIES;
  StartCardWriteThread(gBackupDevice, manager->copyIndex * SAVE_RECORD_SIZE, SAVE_RECORD_SIZE);
}
