#include "wwdiy/center_exchange.h"
/* Offsets in CenterScene: the OSThread and the end of its stack of 0x800
 * bytes. */
#define PACK_THREAD 0x4B1BC
#define PACK_STACK 0x4B27C
#define PACK_THREAD_PRIORITY 0x1E
int OS_CreateThread(void *thread, int *entry, int argument, void *stackTop, int stackSize, int priority);
int OS_WakeupThreadDirect(void *thread);
int IsPacking(CenterScene *);
void PackThreadMain(void *);
void StopPackThread(CenterScene *);

/* Starts the thread that packs or unpacks a creation (packSource and the
 * fields behind it), so that the screen goes on meanwhile. */
void StartPackThread(void *scene) {
    struct Stack { unsigned char bytes[CENTER_PACK_STACK_SIZE]; unsigned char top; };
    struct SceneWithStack { unsigned char prefix[PACK_STACK]; struct Stack stack; };
    int priority;
    int stackSize;

    IsPacking(scene);
    StopPackThread(scene);
    ((CenterScene *) scene)->packThreadStarted = 1;
    stackSize = CENTER_PACK_STACK_SIZE;
    priority = PACK_THREAD_PRIORITY;
    OS_CreateThread(scene + PACK_THREAD, (int *) PackThreadMain, (int) scene, ((unsigned char *)((unsigned char *)&((struct SceneWithStack *)scene)->stack + CENTER_PACK_STACK_SIZE)), stackSize, priority);
    OS_WakeupThreadDirect(scene + PACK_THREAD);
}
