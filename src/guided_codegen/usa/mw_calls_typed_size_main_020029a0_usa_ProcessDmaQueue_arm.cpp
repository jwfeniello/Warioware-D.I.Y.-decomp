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
void target_02093e28(unsigned, unsigned),
    target_0209505c(unsigned, unsigned, unsigned, unsigned),
    target_02094f6c(unsigned, unsigned, unsigned, unsigned),
    target_02094fdc(unsigned, unsigned, unsigned short, unsigned),
    target_02094eec(unsigned, unsigned, unsigned, unsigned),
    target_0200274c(void *);
}

extern "C" void main_020029a0_usa_ProcessDmaQueue(DmaQueue *queue) {
  for (unsigned i = 0; i < queue->count; ++i) {
    DmaCommand &cmd = queue->commands[i];
    if (!cmd.bytes)
      continue;
    target_02093e28(cmd.source.address, cmd.bytes);
    target_02093e28(cmd.dest.address, cmd.bytes);
    if (!cmd.dest.fill) {
      if (!cmd.dest.wide)
        target_0209505c(cmd.dest.channel, cmd.source.address, cmd.dest.address,
                        cmd.bytes);
      else
        target_02094f6c(cmd.dest.channel, cmd.source.address, cmd.dest.address,
                        cmd.bytes);
      if (cmd.owned) {
        target_0200274c(cmd.owned);
        cmd.owned = 0;
      }
    } else if (!cmd.dest.wide)
      target_02094fdc(cmd.dest.channel, cmd.dest.address,
                      (unsigned short)cmd.value, cmd.bytes);
    else
      target_02094eec(cmd.dest.channel, cmd.dest.address, cmd.value, cmd.bytes);
  }
  queue->count = 0;
}
