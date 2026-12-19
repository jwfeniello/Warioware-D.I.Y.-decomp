/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunPendingDmaFill main_02004d94_usa_ast
#define MI_HBlankDmaCopy32 target_02095408
#define MI_HBlankDmaCopy16 target_02095468
#define MI_StopDma target_0209528c
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u32 MI_HBlankDmaCopy32(u32, s32, s32, u32);
extern u32 MI_HBlankDmaCopy16(u32, s32, s32, u32);
extern void MI_StopDma(u32);

#define FILL_DMA_CHANNEL 0

/* Stops DMA channel 0 and, if a fill is pending in the display settings,
 * starts it on that channel in 16-bit or 32-bit units. The pending flag
 * is not cleared here. The loads keep the order of the matched source. */
void RunPendingDmaFill(DisplaySettings *settings)
{
  u8 pending;
  u8 halfwords;
  u32 size;
  MI_StopDma(FILL_DMA_CHANNEL);
  pending = settings->fill.pending;
  if (pending == 0)
  {
    return;
  }
  halfwords = settings->fill.halfwords;
  if (halfwords != 0)
  {
    size = settings->fill.size;
    MI_HBlankDmaCopy16(FILL_DMA_CHANNEL, (u32) settings->fill.dest, settings->fill.value, size);
    return;
  }
  size = settings->fill.size;
  MI_HBlankDmaCopy32(FILL_DMA_CHANNEL, (u32) settings->fill.dest, settings->fill.value, size);
  return;
}
