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

extern "C" void main_02027b5c_usa_FreeSceneMemory(u8 *block) {
  volatile int interrupts = target_02094b6c();
  Heap *heap = target_021a2b5c.heap;
  if (block >= (u8 *)heap && block < heap->end)
    target_02087ef8(heap, block);
  else
    target_0200274c(block);
  target_02094b80(interrupts);
}
