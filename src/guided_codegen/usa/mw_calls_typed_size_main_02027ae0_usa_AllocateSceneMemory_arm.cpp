/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocateSceneMemory main_02027ae0_usa_AllocateSceneMemory
#define gCompanyDoor target_021a2b5c
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define NNS_FndAllocFromExpHeapEx target_02087ec8
#define NNS_FndFreeToExpHeap target_02087ef8
#define FreeHeapLocked target_0200274c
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

extern "C" u8 *AllocateSceneMemory(unsigned size) {
  volatile int interrupts = DisableIrq();
  if (size < 64)
    size = 64;
  unsigned reverse = 0;
  if (size >= 0x4800) {
    reverse = gCompanyDoor.alternate;
    gCompanyDoor.alternate = !reverse;
  }
  u8 *result = NNS_FndAllocFromExpHeapEx(gCompanyDoor.heap, size, reverse ? -32 : 32);
  SetIrqDisableBit(interrupts);
  return result;
}
