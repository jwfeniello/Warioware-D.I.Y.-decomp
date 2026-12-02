typedef unsigned char u8;
struct Heap {
  u8 header[0x1c];
  u8 *end;
};
struct SceneRuntime {
  u8 reserved[0x18];
  u8 alternate;
  u8 padding[0x27];
  Heap *heap;
};
extern "C" {
extern SceneRuntime target_021a2b5c;
int target_02094b6c();
void target_02094b80(int), target_02087ef8(Heap *, u8 *), target_0200274c(u8 *);
u8 *target_02087ec8(Heap *, unsigned, int);
}

extern "C" u8 *main_02027ae0_usa_AllocateSceneMemory(unsigned size) {
  volatile int interrupts = target_02094b6c();
  if (size < 64)
    size = 64;
  unsigned reverse = 0;
  if (size >= 0x4800) {
    reverse = target_021a2b5c.alternate;
    target_021a2b5c.alternate = !reverse;
  }
  u8 *result = target_02087ec8(target_021a2b5c.heap, size, reverse ? -32 : 32);
  target_02094b80(interrupts);
  return result;
}
