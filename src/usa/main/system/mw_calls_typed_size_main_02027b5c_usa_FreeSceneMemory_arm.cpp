/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeSceneMemory main_02027b5c_usa_FreeSceneMemory
#define FreeHeapLocked target_0200274c
#define gCompanyDoor target_021a2b5c
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define NNS_FndFreeToExpHeap target_02087ef8
/* NAMES END */
#include "wwdiy/scene_manager.h"
typedef unsigned char u8;
extern "C" {
extern SceneHeapGlobals gCompanyDoor; /* the bss block at 0x021a2b5c */
int OS_DisableInterrupts();
void OS_RestoreInterrupts(int), NNS_FndFreeToExpHeap(SceneHeap *, u8 *), FreeHeapLocked(u8 *);
}

/* Frees a block with interrupts off: to the scene heap when it lies inside
 * it (the heap head sits at the heap's start), otherwise through
 * FreeHeapLocked (0x0200274c). */
extern "C" void FreeSceneMemory(u8 *block) {
  volatile int interrupts = OS_DisableInterrupts();
  SceneHeap *heap = gCompanyDoor.heap;
  if (block >= (u8 *)heap && block < heap->end)
    NNS_FndFreeToExpHeap(heap, block);
  else
    FreeHeapLocked(block);
  OS_RestoreInterrupts(interrupts);
}
