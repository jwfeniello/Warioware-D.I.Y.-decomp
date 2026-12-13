/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPaletteFromMemory main_02007bac_usa_related_routine
#define FindBlockPLTTAndInit target_02088554
#define FreeHeapLocked target_0200274c
#define MemCopy32 target_020955c4
#define AllocDynamicBuffer target_02007994
#define AllocWithFlags target_02002730
#define LoadPaletteData target_02007a08_a5
/* NAMES END */
#include "wwdiy/scene.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define NULL 0

s32 FreeHeapLocked();
s32 FindBlockPLTTAndInit();
s32 MemCopy32();
extern s32 AllocDynamicBuffer();
s32 AllocWithFlags();

extern void LoadPaletteData(void *,int,int,int,unsigned);

/* NNSG2dPaletteData: the size in bytes and the colours. */
typedef struct PaletteData {
    int format;
    int extended;
    u32 size;                      /* 0x08 */
    s32 colors;                    /* 0x0C */
} PaletteData;
/* The start of an NCLR file: its size at 8. */
typedef struct NitroFileHeader {
    u32 signature;
    u32 byteOrder;
    s32 fileSize;                  /* 0x08 */
} NitroFileHeader;

/* As LoadPaletteFile_02007a6c, for an NCLR file already in memory: works
 * on a heap copy of it (probably because FindBlockPLTTAndInit unpacks the
 * file in place) and copies at most `limit` bytes (no "0 for all" here). Returns
 * the size copied. */
u32 LoadPaletteFromMemory(PaletteBuffer *palette, NitroFileHeader *file, s32 dstOffset, s32 srcOffset, u32 limit) {
    PaletteData *pltt;
    s32 copy;
    s32 fileSize;
    u32 paletteSize;

    fileSize = file->fileSize;
    copy = AllocWithFlags(fileSize, 0);
    MemCopy32(file, copy, fileSize);
    pltt = NULL;
    FindBlockPLTTAndInit(copy, &pltt);
    paletteSize = pltt->size;
    if (limit > paletteSize) limit=paletteSize;
    if (palette->colors == 0) {
        AllocDynamicBuffer(palette, limit >> 1);
    }
    LoadPaletteData(palette,dstOffset,pltt->colors,srcOffset,limit);
    if (copy != 0) {
        FreeHeapLocked(copy);
    }
    return limit;
}
