/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueDmaCopy main_02002918_usa_QueueDmaCopy
#define EnqueueDmaRequest target_02002b8c
/* NAMES END */
#include "wwdiy/system.h"

/* A DmaCommand whose source word is written as a 28-bit address, as the
 * retail code does (it masks the source). */
struct SourceWord {
  unsigned address : 28, reserved : 4;
};
struct Transfer {
  SourceWord source;
  DmaTarget dest;
  unsigned size;
  void *allocation;
};
extern "C" void EnqueueDmaRequest(DmaQueue *, Transfer *);

/* Queues a DMA copy of `size` bytes from `src` to `dst` on channel 3, in
 * 16-bit units when `width` is DMA_WIDTH_16 and 32-bit ones otherwise.
 * `owned`, if not null, is a heap block freed once the copy has run. */
extern "C" void QueueDmaCopy(DmaQueue *queue, unsigned src, unsigned dst,
                             unsigned size, int width, void *owned) {
  Transfer cmd;
  cmd.source.address = src;
  cmd.dest.address = dst;
  cmd.dest.channel = DMA_QUEUE_CHANNEL;
  cmd.dest.wide = (width == DMA_WIDTH_16 ? 0 : 1) != 0;
  cmd.dest.fill = 0;
  cmd.size = size;
  cmd.allocation = owned;
  EnqueueDmaRequest(queue, &cmd);
}
