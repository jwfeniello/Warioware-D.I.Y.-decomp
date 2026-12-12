/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessDmaQueue main_020029a0_usa_ProcessDmaQueue
#define DC_FlushRange target_02093e28
#define MI_DmaCopy16 target_0209505c
#define MI_DmaCopy32 target_02094f6c
#define MI_DmaFill16 target_02094fdc
#define MI_DmaFill32 target_02094eec
#define FreeHeapLocked target_0200274c
/* NAMES END */
struct DmaWord {
  unsigned address : 28, channel : 2, wide : 1, fill : 1;
};
struct DmaCommand {
  union {
    DmaWord source;
    unsigned value;
  };
  DmaWord dest;
  unsigned bytes;
  void *owned;
};
struct DmaQueue {
  DmaCommand commands[192];
  unsigned count;
};
extern "C" {
void DC_FlushRange(unsigned, unsigned),
    MI_DmaCopy16(unsigned, unsigned, unsigned, unsigned),
    MI_DmaCopy32(unsigned, unsigned, unsigned, unsigned),
    MI_DmaFill16(unsigned, unsigned, unsigned short, unsigned),
    MI_DmaFill32(unsigned, unsigned, unsigned, unsigned),
    FreeHeapLocked(void *);
}

extern "C" void ProcessDmaQueue(DmaQueue *queue) {
  for (unsigned i = 0; i < queue->count; ++i) {
    DmaCommand &cmd = queue->commands[i];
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
