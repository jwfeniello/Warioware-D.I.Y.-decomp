/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocateSceneMemory main_02027ae0_usa_AllocateSceneMemory
#define gCompanyDoor target_021a2b5c
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define NNS_FndAllocFromExpHeapEx target_02087ec8
/* NAMES END */
#include "wwdiy/scene_manager.h"
typedef unsigned char u8;
extern "C" {
extern SceneHeapGlobals gCompanyDoor; /* the bss block at 0x021a2b5c */
int OS_DisableInterrupts();
void OS_RestoreInterrupts(int);
u8 *NNS_FndAllocFromExpHeapEx(SceneHeap *, unsigned, int);
}

/* Allocates `size` bytes (at least 64) from the scene heap with interrupts
 * off. Blocks of 0x4800 bytes or more come alternately from the bottom and
 * the top of the heap (a negative alignment allocates from the top). The
 * `volatile` keeps the retail stack slot for the saved interrupt state. */
extern "C" u8 *AllocateSceneMemory(unsigned size) {
  volatile int interrupts = OS_DisableInterrupts();
  if (size < SCENE_HEAP_MIN_BLOCK)
    size = SCENE_HEAP_MIN_BLOCK;
  unsigned fromTop = 0;
  if (size >= SCENE_HEAP_LARGE) {
    fromTop = gCompanyDoor.largeFromTop;
    gCompanyDoor.largeFromTop = !fromTop;
  }
  u8 *result = NNS_FndAllocFromExpHeapEx(gCompanyDoor.heap, size,
                                         fromTop ? -SCENE_HEAP_ALIGN : SCENE_HEAP_ALIGN);
  OS_RestoreInterrupts(interrupts);
  return result;
}
