#include "wwdiy/save.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_lib_nitro.h"

void ReadBackupData();
int ByteChecksum();

#define DOUBLE_BLOCKS 0x20000              /* SaveRecord.blockBank: 0x10000 bytes per block and bank */

/* Reads double-buffered block `block` of the save area, from the bank that is
 * current (counterpart of WriteChecksummedSaveBlock). `dest` gets a checksum
 * and then `size` bytes, which are zeroed when they do not match it. Nothing
 * happens for a block that was never written. The graphics
 * editor keeps the player's patterns in blocks 0-3 and stamps in 4-7. */
void ReadChecksummedSaveBlock(SaveRecord *save, int block, int *dest, int size) {
    signed char bank;

    bank = save->blockBank[block];
    if ((u8)bank > 1U) {
        return;
    }
    ReadBackupData(&gBackupDevice, ((bank + block * 2) << 16) + DOUBLE_BLOCKS, dest, size + 4);
    if (*dest == ByteChecksum(dest + 1, size)) {
        return;
    }
    MIi_CpuClearFast(0, dest + 1, size);
}
