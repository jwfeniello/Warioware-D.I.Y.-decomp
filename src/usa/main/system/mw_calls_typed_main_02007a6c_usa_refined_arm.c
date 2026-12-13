/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPaletteFileToBuffer main_02007a6c_usa_refined
#define FreeHeapLocked target_0200274c
#define FindBlockPLTTAndInit target_02088554
#define AllocDynamicBuffer target_02007994
#define LoadPaletteData target_02007a08
#define LoadFile target_02001304
/* NAMES END */
#include "wwdiy/scene.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define NULL 0

s32 FreeHeapLocked();
s32 FindBlockPLTTAndInit();
extern s32 AllocDynamicBuffer();
extern s32 LoadPaletteData();
s32 LoadFile();

/* NNSG2dPaletteData: the size in bytes and the colours. */
typedef struct PaletteData {
    int format;
    int extended;
    u32 size;                      /* 0x08 */
    s32 colors;                    /* 0x0C */
} PaletteData;

/* Loads the palette of the NCLR file at `path` into `palette`: `size`
 * bytes (0 or more than the palette's size: all of it) from byte
 * `srcOffset` of its colours to byte `dstOffset` of the buffer, which is
 * allocated with room for `size` bytes if it has none. Returns the size
 * copied. */
u32 LoadPaletteFileToBuffer(PaletteBuffer *palette, s32 *path, s32 dstOffset, s32 srcOffset, int size) {
    PaletteData *pltt;
    s32 file;
    u32 paletteSize;
    u32 copied;

    pltt = NULL;
    copied = size;
    file = LoadFile(path, 0);
    FindBlockPLTTAndInit(file, &pltt);
    paletteSize = pltt->size;
    if (copied == 0) {
        copied = paletteSize;
    }
    if (copied > paletteSize) {
        copied = paletteSize;
    }
    if (palette->colors == 0) {
        AllocDynamicBuffer(palette, copied >> 1);
    }
    LoadPaletteData(palette, dstOffset, pltt->colors, srcOffset, copied);
    if (file != 0) {
        FreeHeapLocked(file);
    }
    return copied;
}
