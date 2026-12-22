#include "wwdiy/scene_manager.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;
extern "C" {
extern SceneHeapGlobals gCompanyDoor; /* the bss block at 0x021a2b5c */
void NNS_FndFreeToExpHeap(SceneHeap *, u8 *);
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
