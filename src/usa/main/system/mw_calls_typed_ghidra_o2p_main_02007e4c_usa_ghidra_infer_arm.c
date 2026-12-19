/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyPalettesToVram main_02007e4c_usa_ghidra_infer
#define FlushAndDmaCopy target_02002b00
#define CopyPalettesToVram_data_020b7520 target_020b7520
#define gDmaQueue target_020c88a4
/* NAMES END */
#include "wwdiy/scene.h"
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 FlushAndDmaCopy();
/* The palette RAM address of each palette buffer: main BG, main OBJ, sub
 * BG, sub OBJ (0x05000000-0x05000600), then 0 for the other three. */
extern u8 CopyPalettesToVram_data_020b7520[];
extern u8 gDmaQueue[];

#define FLUSH 1

/* Copies the palette buffers that have a palette RAM address to it now,
 * 512 bytes each with DMA (FlushAndDmaCopy runs the copy at once rather
 * than queueing it; the name CopyPalettesToVram is wrong). */
void CopyPalettesToVram(PaletteBuffer *palettes)
{
  int i;

  i = 0;
  do {
    if (((int *)CopyPalettesToVram_data_020b7520)[i] != 0) {
      FlushAndDmaCopy(((u32)gDmaQueue), palettes[i].colors,
                    ((int *)CopyPalettesToVram_data_020b7520)[i], PALETTE_BYTES, FLUSH);
    }
    i = i + 1;
  } while (i < PALETTE_COUNT);
  return;
}
