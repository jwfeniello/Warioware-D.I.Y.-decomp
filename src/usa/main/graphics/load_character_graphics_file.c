#include "wwdiy/widget.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned int u32;

void NNS_G2dGetUnpackedCharacterData(void *file, CharFileData **data);
u32 *LoadFile(int path, int flags);

/* Loads an NCGR file (LZ-compressed when `compressed` is set), copies its
 * characters to byte `offset` of the character base of each target in
 * `target` (CopyToVram) and frees the file. */
void LoadCharacterGraphicsFile(int target, int path, int offset, int compressed) {
    CharFileData *data;
    u32 *file;
    u32 *unpacked;

    file = LoadFile(path, 0);
    if (compressed != 0) {
        /* The LZ header's upper 24 bits are the unpacked size. */
        unpacked = AllocWithFlags(*file >> 8, 0);
        MI_UncompressLZ8(file, unpacked);
        if (file != 0) {
            FreeHeapLocked(file);
        }
        file = unpacked;
    }
    data = 0;
    NNS_G2dGetUnpackedCharacterData(file, &data);
    CopyToVram(target, data->pixels, offset, data->size);
    if (file == 0) {
        return;
    }
    FreeHeapLocked(file);
}
