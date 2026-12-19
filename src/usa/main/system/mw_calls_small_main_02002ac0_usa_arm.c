/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FlushAndDmaFill32 main_02002ac0_usa_call
#define FlushAndDmaCopy main_02002b00_usa_call
#define FlushAndDmaFill16 main_02002b4c_usa_call
#define DC_FlushRange target_02093e28
#define MI_DmaFill32 target_02094eec
#define MI_DmaCopy32 target_02094f6c
#define MI_DmaFill16 target_02094fdc
/* NAMES END */
#include "wwdiy/system.h"

void DC_FlushRange(int address, int size);
void MI_DmaFill32(int channel, int dest, int value, int size);
void MI_DmaCopy32(int channel, int source, int dest, int size);
void MI_DmaFill16(int channel, int dest, int value, int size);

/* The DMA transfers that do not wait in the queue: each runs at once on the
 * queue's channel. `flush` first writes the data cache of the memory involved
 * back, as DMA does not see the cache. The queue itself (gDmaQueue, passed
 * by the callers) is not used. */

/* Fills `size` bytes at `dest` with a 32-bit value. */
void FlushAndDmaFill32(DmaQueue *queue, int dest, int value, int size, char flush)
{
  if (flush != 0)
    DC_FlushRange(dest, size);
  MI_DmaFill32(DMA_QUEUE_CHANNEL, dest, value, size);
}

/* Copies `size` bytes. */
void FlushAndDmaCopy(DmaQueue *queue, int source, int dest, int size, char flush)
{
  if (flush != 0) {
    DC_FlushRange(source, size);
    DC_FlushRange(dest, size);
  }
  MI_DmaCopy32(DMA_QUEUE_CHANNEL, source, dest, size);
}

/* Fills `size` bytes at `dest` with a 16-bit value. */
void FlushAndDmaFill16(DmaQueue *queue, int dest, int value, int size, char flush)
{
  if (flush != 0)
    DC_FlushRange(dest, size);
  MI_DmaFill16(DMA_QUEUE_CHANNEL, dest, value, size);
}
