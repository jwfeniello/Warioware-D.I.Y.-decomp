/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocateAlignedBuffers main_0201a870_usa_AllocateAlignedBuffers
#define AllocChannelBufferAligned target_0201e23c
#define MemCopyWrapper target_0201856c
#define FreeChannelBuffers_0201a950 target_0201a950
#define GetSendBufferSize target_0201d454
#define GetReceiveBufferSize target_0201d3ec
#define ResetSlotQueue target_0201a9e8
/* NAMES END */
typedef unsigned char u8;
struct Buffers {
  int reserved[3];
  int data, indices, lookup, count, stride;
};
struct Context {
  u8 padding[0x24];
  u8 width;
  u8 padding2[15];
  u8 height;
};
extern "C" {
extern Context *target_021a2b34;
void FreeChannelBuffers_0201a950();
unsigned GetSendBufferSize(Buffers *), GetReceiveBufferSize(Buffers *);
int AllocChannelBufferAligned(Context *, int);
void MemCopyWrapper(int), ResetSlotQueue(Buffers *);
}
inline const unsigned &larger(const unsigned &a, const unsigned &b) {
  return a < b ? b : a;
}

inline unsigned aligned(const unsigned &size) { return (size + 3) & ~3u; }
inline unsigned rounded(unsigned size) { return (size + 3) & ~3u; }
inline unsigned largerCopy(const unsigned &a, const unsigned &b) {
  return a < b ? b : a;
}

extern "C" void AllocateAlignedBuffers(Buffers *buffers) {
  Context *ctx = target_021a2b34;
  FreeChannelBuffers_0201a950();
  buffers->count = ctx->width * ctx->height * 4;
  unsigned value = larger(GetReceiveBufferSize(buffers), GetSendBufferSize(buffers));
  unsigned stride = (value + 3) & ~3u;
  buffers->stride = stride;
  buffers->data = AllocChannelBufferAligned(ctx, stride * buffers->count);
  buffers->indices = AllocChannelBufferAligned(ctx, buffers->count);
  buffers->lookup = AllocChannelBufferAligned(ctx, buffers->count * 4);
  if (buffers->data & 1)
    MemCopyWrapper(0x878);
  if (buffers->lookup & 3)
    MemCopyWrapper(0x87a);
  ResetSlotQueue(buffers);
}