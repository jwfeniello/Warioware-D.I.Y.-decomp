/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeSceneMemory main_02027b5c_usa_FreeSceneMemory
#define gCompanyDoor target_021a2b5c
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define NNS_FndFreeToExpHeap target_02087ef8
#define FreeHeapLocked target_0200274c
#define NNS_FndAllocFromExpHeapEx target_02087ec8
/* NAMES END */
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
extern SceneRuntime gCompanyDoor;
int DisableIrq();
void SetIrqDisableBit(int), NNS_FndFreeToExpHeap(Heap *, u8 *), FreeHeapLocked(u8 *);
u8 *NNS_FndAllocFromExpHeapEx(Heap *, unsigned, int);
}

extern "C" void FreeSceneMemory(u8 *block) {
  volatile int interrupts = DisableIrq();
  Heap *heap = gCompanyDoor.heap;
  if (block >= (u8 *)heap && block < heap->end)
    NNS_FndFreeToExpHeap(heap, block);
  else
    FreeHeapLocked(block);
  SetIrqDisableBit(interrupts);
}
