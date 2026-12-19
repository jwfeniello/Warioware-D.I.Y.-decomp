/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPaletteFromBuffer main_02007b0c_usa_m2c_integers_sweep_sp2p4_args_implicit
#define FreeHeapLocked target_0200274c
#define FindBlockPLTTAndInit target_02088554
#define CopyHalfwords target_020954f0
#define MemCopy32 target_020955c4
#define AllocDynamicBuffer target_02007994
#define AllocWithFlags target_02002730
/* NAMES END */
#include "wwdiy/scene.h"

void FreeHeapLocked();
int FindBlockPLTTAndInit();
void CopyHalfwords();
void MemCopy32();
int AllocDynamicBuffer();
int AllocWithFlags();

/* The start of an NCLR file: its size in bytes at 0x8. */
typedef struct PaletteFile {
    int header[2];
    int size;
} PaletteFile;
/* The palette data of an NCLR file. */
typedef struct PaletteFileData {
    int colorFormat;
    int extended;
    unsigned int size;                 /* 0x8 bytes of colours */
    int colors;                        /* 0xC their address */
} PaletteFileData;

/* Copies the colours of an NCLR file in memory into a palette buffer,
 * `offset` bytes from its start; the buffer is allocated to fit when it has
 * no colours yet. Works on a copy of the file, because finding the palette
 * block changes its offsets into addresses. Returns the bytes copied. */
unsigned int LoadPaletteFromBuffer(PaletteBuffer *palette, PaletteFile *file, int offset) {
    PaletteFileData *data;
    int copy;
    int fileSize;
    unsigned int size;

    fileSize = file->size;
    copy = AllocWithFlags(fileSize, 0);
    MemCopy32(file, copy, fileSize);
    data = 0;
    FindBlockPLTTAndInit(copy, &data);
    size = data->size;
    if (palette->colors == 0) {
        AllocDynamicBuffer(palette, size >> 1);
    }
    CopyHalfwords(data->colors, (int)palette->colors + offset, size);
    if (copy != 0) {
        FreeHeapLocked(copy);
    }
    return size;
}
