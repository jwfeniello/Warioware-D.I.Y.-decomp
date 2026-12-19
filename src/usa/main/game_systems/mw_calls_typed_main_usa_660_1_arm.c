/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteChecksummedSaveBlock main_0202c45c_usa_typed
#define WriteBackupData target_020071f8
#define ByteChecksum target_0202d3e8
#define ToggleSaveBlockBank target_0202c408
/* NAMES END */
#include "wwdiy/save.h"

#define gBackupDevice target_0219f920      /* cartridge backup (save) device */
extern int gBackupDevice;
void WriteBackupData(int *device, int offset, const void *data, unsigned int size);
int ByteChecksum(const void *data, unsigned int size);
void ToggleSaveBlockBank(SaveRecord *save, int block);

#define DOUBLE_BLOCKS 0x20000              /* SaveRecord.blockBank: 0x10000 bytes per block and bank */

/* Writes double-buffered block `block` of the save area into the bank that is
 * not current, which then becomes the current one. `data` starts with a word
 * for the checksum, filled in here, of the `size` bytes after it
 * (ReadChecksummedSaveBlock reads it back). */
void WriteChecksummedSaveBlock(SaveRecord *save, int block, int *data, unsigned int size)
{
    int bank;

    ToggleSaveBlockBank(save, block);
    bank = save->blockBank[block];
    *data = ByteChecksum(data + 1, size);
    WriteBackupData(&gBackupDevice, ((bank + 2 * block) << 16) + DOUBLE_BLOCKS, data, size + 4);
}
