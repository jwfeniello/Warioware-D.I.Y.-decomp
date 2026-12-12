/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueDmaCopy main_02002918_usa_QueueDmaCopy
#define EnqueueDmaRequest target_02002b8c
/* NAMES END */
struct SourceWord {
  unsigned address : 28, reserved : 4;
};
struct DestinationWord {
  unsigned address : 28, channel : 2, wide : 1, fill : 1;
};
struct Transfer {
  SourceWord source;
  DestinationWord dest;
  unsigned size;
  void *allocation;
};
extern "C" void EnqueueDmaRequest(void *, Transfer *);

extern "C" void QueueDmaCopy(void *queue, unsigned src,
                                               unsigned dst, unsigned size,
                                               int width, void *owned) {
  Transfer cmd;
  cmd.source.address = src;
  cmd.dest.address = dst;
  cmd.dest.channel = 3;
  cmd.dest.wide = (width == 16 ? 0 : 1) != 0;
  cmd.dest.fill = 0;
  cmd.size = size;
  cmd.allocation = owned;
  EnqueueDmaRequest(queue, &cmd);
}
