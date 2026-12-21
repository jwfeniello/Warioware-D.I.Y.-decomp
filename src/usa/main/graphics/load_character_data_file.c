#include "wwdiy/widget.h"

void FreeHeapLocked();
void CopyToVram();
void NNS_G2dGetUnpackedCharacterData();
void MI_UncompressLZ8();
unsigned int *LoadFile();
unsigned int *AllocWithFlags();

/* Loads an NCGR file and copies `size` bytes of its pixels, from
 * `sourceOffset` on, to the VRAM of `target` at `vramOffset`, at once.
 * `compressed` nonzero: the file is LZ-compressed (the first word holds the
 * unpacked size). */
void LoadCharacterDataFile(int target, int path, int vramOffset, int sourceOffset, int size, unsigned char compressed) {
    CharFileData *data;
    unsigned int *unpacked;
    unsigned int *file;

    file = LoadFile(path, 0);
    if (compressed != 0) {
        unpacked = AllocWithFlags(*file >> 8, 0);
        MI_UncompressLZ8(file, unpacked);
        if (file != 0) {
            FreeHeapLocked(file);
        }
        file = unpacked;
    }
    data = 0;
    NNS_G2dGetUnpackedCharacterData(file, &data);
    CopyToVram(target, (int)data->pixels + sourceOffset, vramOffset, size);
    if (file != 0) {
        FreeHeapLocked(file);
    }
}
