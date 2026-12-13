/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPaletteFileToTarget main_02007f28_usa_relations
#define LoadPaletteData target_02007a08
#define LoadFile target_02001304
#define FreeHeapLocked target_0200274c
#define FindBlockPLTTAndInit target_02088554
/* NAMES END */
#include "wwdiy/scene.h"
#include "wwdiy/system.h"
typedef unsigned int u32;
#define NULL 0

typedef _Bool bool;

extern int LoadFile();
extern int FreeHeapLocked();
extern int LoadPaletteData();
extern int FindBlockPLTTAndInit();

/* NNSG2dPaletteData, as words: [2] the size in bytes, [3] the colours. */
#define PLTT_SIZE 2
#define PLTT_DATA 3
#define TARGET_KIND (GRAPHICS_BG | GRAPHICS_OBJ)

/* Loads the palette of the NCLR file at `path` into the palette buffers
 * (gPalettes) that `target` names (canvas.h VRAM target flags: an engine
 * bit and GRAPHICS_BG or GRAPHICS_OBJ): `size` bytes from byte `srcOffset`
 * of the file's colours to byte `dstOffset` of the buffer; a size of 0
 * means the rest after srcOffset, and it is capped at the palette's size
 * (not less the offset). */
void LoadPaletteFileToTarget(PaletteBuffer *palettes, unsigned int target, int path, int dstOffset, int srcOffset, int size)
{
    int file;
    int paletteSize;
    unsigned int mainKind;
    unsigned int subKind;
    int *pltt;

    pltt = NULL;
    file = LoadFile(path, 0);
    FindBlockPLTTAndInit(file, &pltt);
    paletteSize = pltt[PLTT_SIZE];
    if (!size)
        size = paletteSize - srcOffset;
    if ((unsigned int)size > (unsigned int)paletteSize)
        size = paletteSize;
    if (target & GRAPHICS_MAIN_ENGINE)
    {
        mainKind = target & TARGET_KIND;
        if (mainKind == GRAPHICS_BG)
            LoadPaletteData(&palettes[PALETTE_MAIN_BG], dstOffset, pltt[PLTT_DATA], srcOffset, size);
        if (mainKind == GRAPHICS_OBJ)
            LoadPaletteData(&palettes[PALETTE_MAIN_OBJ], dstOffset, pltt[PLTT_DATA], srcOffset, size);
    }
    if (target & GRAPHICS_SUB_ENGINE)
    {
        subKind = target & TARGET_KIND;
        if (subKind == GRAPHICS_BG)
            LoadPaletteData(&palettes[PALETTE_SUB_BG], dstOffset, pltt[PLTT_DATA], srcOffset, size);
        if (subKind == GRAPHICS_OBJ)
            LoadPaletteData(&palettes[PALETTE_SUB_OBJ], dstOffset, pltt[PLTT_DATA], srcOffset, size);
    }
    if (file)
        FreeHeapLocked(file);
    return;
}
