#include "wwdiy/widget.h"
typedef unsigned int u32;

void FreeHeapLocked(void *block);
void CopyToVram(int target, void *pixels, int offset, unsigned int size);
void NNS_G2dGetUnpackedCharacterData(void *file, CharFileData **data);
void MI_UncompressLZ8(void *source, void *destination);
u32 *LoadFile(int path, int flags);
u32 *AllocWithFlags(unsigned int size, int flags);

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
