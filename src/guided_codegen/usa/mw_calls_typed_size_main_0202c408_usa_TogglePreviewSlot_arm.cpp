/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleSaveBlockBank main_0202c408_usa_TogglePreviewSlot
#define WriteCartridgeBackupData target_02006f38
/* NAMES END */
#include "wwdiy/save.h"

#define gBackupDevice target_0219f920  // cartridge backup (save) device
extern "C" {
extern u8 gBackupDevice[];
// Fills `size` bytes at `offset` with zeros, one 0x800-byte sector at a time.
void WriteCartridgeBackupData(void *device, int offset, int size);
}

// Double-buffered blocks: block i, bank b is at 0x20000 + (i * 2 + b) * 0x10000.
#define SAVE_BANKED_BLOCKS 0x20000
#define SAVE_BANK_SIZE 0x10000

// Switches block `block` to its other bank (SaveRecord.blockBank), marks the
// manager dirty and clears the newly selected bank on the cartridge.
// WriteChecksummedSaveBlock then writes the block there.
extern "C" void ToggleSaveBlockBank(SaveManager *manager, int block) {
  signed char bank = !manager->record.blockBank[block];
  // Stored through a pointer moved by `block`; blockBank[block] = bank
  // compiles differently.
  ((SaveRecord *)((u8 *)manager + block))->blockBank[0] = bank;
  manager->dirty = 1;
  WriteCartridgeBackupData(gBackupDevice, ((block * 2 + bank) << 16) + SAVE_BANKED_BLOCKS,
                           SAVE_BANK_SIZE);
}
