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
void target_0201a950();
unsigned target_0201d454(Buffers *), target_0201d3ec(Buffers *);
int target_0201e23c(Context *, int);
void target_0201856c(int), target_0201a9e8(Buffers *);
}
inline const unsigned &larger(const unsigned &a, const unsigned &b) {
  return a < b ? b : a;
}

inline unsigned aligned(const unsigned &size) { return (size + 3) & ~3u; }
inline unsigned rounded(unsigned size) { return (size + 3) & ~3u; }
inline unsigned largerCopy(const unsigned &a, const unsigned &b) {
  return a < b ? b : a;
}

extern "C" void main_0201a870_usa_AllocateAlignedBuffers(Buffers *buffers) {
  Context *ctx = target_021a2b34;
  target_0201a950();
  buffers->count = ctx->width * ctx->height * 4;
  unsigned value = larger(target_0201d3ec(buffers), target_0201d454(buffers));
  unsigned stride = (value + 3) & ~3u;
  buffers->stride = stride;
  buffers->data = target_0201e23c(ctx, stride * buffers->count);
  buffers->indices = target_0201e23c(ctx, buffers->count);
  buffers->lookup = target_0201e23c(ctx, buffers->count * 4);
  if (buffers->data & 1)
    target_0201856c(0x878);
  if (buffers->lookup & 3)
    target_0201856c(0x87a);
  target_0201a9e8(buffers);
}