/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCharacterGraphicsFile main_020088e0_usa_refined
#define FreeHeapLocked target_0200274c
#define FlushCopyGraphicsTiles target_020086d8
#define FindBlockCHARAndInit target_020884bc
#define MI_UncompressLZ8 target_02095860
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned int u32;

void FreeHeapLocked(void *block);
void FlushCopyGraphicsTiles(int target, void *pixels, int offset, unsigned int size);
void FindBlockCHARAndInit(void *file, CharFileData **data);
void MI_UncompressLZ8(void *source, void *destination);
u32 *LoadFile(int path, int flags);
u32 *AllocWithFlags(unsigned int size, int flags);

/* Loads an NCGR file (LZ-compressed when `compressed` is set), copies its
 * characters to byte `offset` of the character base of each target in
 * `target` (FlushCopyGraphicsTiles) and frees the file. */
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
    FindBlockCHARAndInit(file, &data);
    FlushCopyGraphicsTiles(target, data->pixels, offset, data->size);
    if (file == 0) {
        return;
    }
    FreeHeapLocked(file);
}
