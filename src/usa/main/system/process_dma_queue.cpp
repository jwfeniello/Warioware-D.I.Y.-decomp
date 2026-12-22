#include "wwdiy/system.h"
#include "wwdiy/decls/main_system.h"

/* DmaQueue and DmaCommand (wwdiy/system.h) with the source word readable
 * both as a 28-bit address (a copy; the retail code masks it) and as the
 * whole fill value. */
struct QueueEntry {
  union {
    DmaTarget source;
    unsigned value;
  };
  DmaTarget dest;
  unsigned bytes;
  void *owned;
};
struct Queue {
  QueueEntry commands[DMA_QUEUE_LENGTH];
  unsigned count;
};
extern "C" {
void DC_FlushRange(unsigned, unsigned),
    MI_DmaCopy16(unsigned, unsigned, unsigned, unsigned),
    MI_DmaCopy32(unsigned, unsigned, unsigned, unsigned),
    MI_DmaFill16(unsigned, unsigned, unsigned short, unsigned),
    MI_DmaFill32(unsigned, unsigned, unsigned, unsigned);
}

/* Runs the queued DMA transfers (copies, or fills with the value) in
 * order, flushing the data cache over the source and destination first,
 * frees the heap block of each copy that owns one, and empties the queue.
 * Entries of size 0 are skipped. */
extern "C" void ProcessDmaQueue(Queue *queue) {
  for (unsigned i = 0; i < queue->count; ++i) {
    QueueEntry &cmd = queue->commands[i];
    if (!cmd.bytes)
      continue;
    DC_FlushRange(cmd.source.address, cmd.bytes);
    DC_FlushRange(cmd.dest.address, cmd.bytes);
    if (!cmd.dest.fill) {
      if (!cmd.dest.wide)
        MI_DmaCopy16(cmd.dest.channel, cmd.source.address, cmd.dest.address,
                        cmd.bytes);
      else
        MI_DmaCopy32(cmd.dest.channel, cmd.source.address, cmd.dest.address,
                        cmd.bytes);
      if (cmd.owned) {
        FreeHeapLocked(cmd.owned);
        cmd.owned = 0;
      }
    } else if (!cmd.dest.wide)
      MI_DmaFill16(cmd.dest.channel, cmd.dest.address,
                      (unsigned short)cmd.value, cmd.bytes);
    else
      MI_DmaFill32(cmd.dest.channel, cmd.dest.address, cmd.value, cmd.bytes);
  }
  queue->count = 0;
}
