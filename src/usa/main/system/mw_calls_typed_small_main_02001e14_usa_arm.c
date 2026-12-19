/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocPointerVectorStorage main_02001e14_usa_call
#define AllocPointerArrayOrPanic main_02001e74_usa_call
#define DeleteScene main_0200206c_usa_call
#define DestructCompositeInPlace main_02002090_usa_call
#define ReplaceSceneMode main_02002288_usa
#define RequestSceneMode main_02002298_usa
#define ReturnToPreviousScene main_020022b0_usa
#define ResetSceneStack main_020022bc_usa
#define StartSceneManagerDefault main_020022cc_usa_call
#define SuspendSceneDefault main_020025f8_usa_call
#define ResumeSceneDefault main_020025fc_usa_call
#define DrawActiveScene main_02002600_usa_call
#define DestructScene main_0200267c_usa_call
#define AllocLocked main_020026b8_usa_call
#define DisableInterrupts main_02002700_usa_body
#define EnableInterrupts_02002718 main_02002718_usa_body
#define FreeHeapLocked main_0200274c_usa_call
#define ConstructMainHeap main_02002780_usa_call
#define InitMainHeap main_02002784_usa_call
#define CheckMainHeap main_0200283c_usa_call
#define ClearDmaQueue main_02002890_usa
#define EnqueueDmaRequest main_02002b8c_usa_body
#define ConstructRandomState main_02002bcc_usa_call
#define ConstructGlobalRandom main_02002bf0_usa_call
#define Printf target_020aaedc
#define AbortProgram target_020a78d0
#define gSceneConstructionVtables target_020bfd94
#define gMainHeap target_020c88a0
#define GetSharedTableEntryDC4 target_02094058
#define GetSharedTableEntryDA0 target_0209406c
#define OperatorNew target_02002840
#define OperatorDelete_02002878 target_02002878
#define DestructPointerVector target_02001bf8
#define SeedMicrogameRandomState target_01ff813c
#define gVectorLengthErrorText target_020bfd68
#define gAllocationErrorText target_020bfca4
#define DeleteAllChildren target_02001a88
#define AllocFromHeapAndClear target_020027f8
#define NNS_FndFreeToExpHeap target_02087ef8
#define NNS_FndCreateExpHeapEx target_02087e84
#define OS_InitArena target_02093ee8
#define OS_InitAlloc target_02094234
#define OS_SetArenaLo target_02094220
/* NAMES END */
#include "wwdiy/microgame.h"
#include "wwdiy/system.h"

void Printf(const char *format);
void AbortProgram(void);
void *OperatorNew(unsigned int size);
void OperatorDelete_02002878(void *block);
void DestructPointerVector(PointerVector *vector);
void SeedMicrogameRandomState(RandomState *random, unsigned int seed);
extern const char gVectorLengthErrorText[]; /* "vector length error" */
extern const char gAllocationErrorText[]; /* "Memory allocation failure" */

/* Functions of this file under the link names the calls use. */
void **target_02001e74(unsigned int *allocator, unsigned int count, int hint);
unsigned int target_02002700(void);          /* DisableInterrupts */
unsigned int target_02002718(void);          /* EnableInterrupts_02002718 */
RandomState *target_02002bcc(RandomState *random, unsigned int seed); /* ConstructRandomState */

/* ---- Pointer vectors (update lists) ---- */

/* Gives an empty vector storage for `capacity` pointers. */
void AllocPointerVectorStorage(PointerVector *vector, unsigned int capacity)
{
  if (capacity > POINTER_VECTOR_MAX) {
    Printf(gVectorLengthErrorText);
    AbortProgram();
  }
  vector->data = target_02001e74(&vector->capacity, capacity, 0);
  vector->capacity = capacity;
}

/* std::allocator<T *>::allocate: memory for `count` pointers; the game stops
 * when there is none. `allocator` and `hint` are not used. */
void **AllocPointerArrayOrPanic(unsigned int *allocator, unsigned int count, int hint)
{
  void **pointers = OperatorNew(count * sizeof(void *));

  if (pointers == 0) {
    Printf(gAllocationErrorText);
    AbortProgram();
  }
  return pointers;
}

/* ---- The base classes of a scene ---- */

/* IComposite: a task with a list of children; its Task is a virtual base. */
typedef struct Composite {
  int *vtable;
  PointerVector children;          /* 0x04 */
} Composite;
/* The vtables a base class runs its constructor or destructor with, the
 * compiler's "virtual table table". */
typedef struct BaseVtables {
  int *own;
  int *task;                       /* for the virtual base */
} BaseVtables;
extern BaseVtables gSceneConstructionVtables; /* for IComposite inside IScene */
void DeleteAllChildren(Composite *object);
Composite *target_02002090(Composite *object, BaseVtables *vtables); /* DestructCompositeInPlace */

/* The deleting destructor of IScene, the base class of the scenes. */
Composite *DeleteScene(Composite *scene)
{
  target_02002090(scene, &gSceneConstructionVtables);
  OperatorDelete_02002878(scene);
  return scene;
}

/* IComposite's destructor when it runs as part of a derived class's: deletes
 * the children and frees the list. */
Composite *DestructCompositeInPlace(Composite *object, BaseVtables *vtables)
{
  object->vtable = vtables->own;
  TASK_OF(object)->vtable = vtables->task;
  DeleteAllChildren(object);
  DestructPointerVector(&object->children);
  return object;
}

/* ---- Scene change requests, carried out by UpdateSceneStack ---- */

/* Leave this screen for the one of `mode` (enum SceneMode). */
void ReplaceSceneMode(SceneManager *manager, int mode)
{
  manager->replace = 1;
  manager->nextMode = mode;
}

/* Open the screen of `mode` on top of this one, which is deleted and built
 * again when the player comes back. */
void RequestSceneMode(SceneManager *manager, int mode)
{
  manager->push = 1;
  manager->keep = 0;
  manager->nextMode = mode;
}

/* Go back to the screen below. */
void ReturnToPreviousScene(SceneManager *manager)
{
  manager->pop = 1;
}

/* Leave every screen and start again with the one of `mode`. */
void ResetSceneStack(SceneManager *manager, int mode)
{
  manager->reset = 1;
  manager->rootMode = mode;
}

/* The start work of the scene manager (Task slot 2): nothing. */
void StartSceneManagerDefault(void)
{
}

/* What a scene does by default before another is opened on top of it and when
 * it is back on top (its slots 12 and 13): nothing. */
void SuspendSceneDefault(void)
{
}

/* Slot 13, the scene is back on top. */
void ResumeSceneDefault(void)
{
}

typedef void (*SceneMethod)(void *scene);
#define SCENE_RUN_DRAW 11          /* virtual slot: draw unless hidden */

/* The drawing of the scene manager (Task slot 6): draws the active scene. */
void DrawActiveScene(SceneManager *manager)
{
  struct SceneObject *scene = manager->active;

  if (scene != 0)
    (*(SceneMethod **)scene)[SCENE_RUN_DRAW](scene);
}

/* IScene's destructor. */
Composite *DestructScene(Composite *scene)
{
  target_02002090(scene, &gSceneConstructionVtables);
  return scene;
}

/* ---- The main heap ---- */

extern int gMainHeap;        /* the NitroSystem expanded heap's handle */
void *AllocFromHeapAndClear(int *heap, unsigned int size, int fromTop, int clear);
void NNS_FndFreeToExpHeap(int heap, void *block);
int NNS_FndCreateExpHeapEx(unsigned int start, unsigned int size, int options);
#define REG_IME (*(volatile unsigned short *)0x04000208) /* the interrupt master switch */

/* Allocates from the main heap with interrupts off; everything the game
 * allocates goes through here. `fromTop` takes the block from the end of the
 * heap, `clear` zeroes it. */
void *AllocLocked(unsigned int size, int fromTop, int clear)
{
  int enabled = target_02002700();
  void *block = AllocFromHeapAndClear(&gMainHeap, size, fromTop, clear);

  if (enabled != 0)
    target_02002718();
  return block;
}

/* Turns interrupts off, or on, and returns whether they were on. */
unsigned int DisableInterrupts(void)
{
  unsigned int enabled = REG_IME;

  REG_IME = 0;
  return enabled;
}

/* The other way round. */
unsigned int EnableInterrupts_02002718(void)
{
  unsigned int enabled = REG_IME;

  REG_IME = 1;
  return enabled;
}

/* Gives a block back to the main heap with interrupts off. */
void FreeHeapLocked(void *block)
{
  int enabled = target_02002700();

  NNS_FndFreeToExpHeap(gMainHeap, block);
  if (enabled != 0)
    target_02002718();
}

/* The static constructor of the main heap object: nothing, as InitMainHeap
 * has already run. */
void ConstructMainHeap(void)
{
}

void OS_InitArena(void);
unsigned int GetSharedTableEntryDC4(int arena); /* OS_GetArenaHi */
unsigned int GetSharedTableEntryDA0(int arena); /* OS_GetArenaLo */
unsigned int OS_InitAlloc(int arena, unsigned int start, unsigned int end, int maxHeaps);
void OS_SetArenaLo(int arena, unsigned int start);
#define OS_ARENA_MAIN 0            /* the main memory the program does not use */

/* Makes the main heap out of all the free main memory, less the bookkeeping
 * of the system's own allocator, on 16-byte boundaries. */
void InitMainHeap(int *heap)
{
  unsigned int freeEnd;
  unsigned int freeStart;
  unsigned int start;
  unsigned int end;

  OS_InitArena();
  freeEnd = GetSharedTableEntryDC4(OS_ARENA_MAIN);
  freeStart = GetSharedTableEntryDA0(OS_ARENA_MAIN);
  unsigned int allocatorEnd = OS_InitAlloc(OS_ARENA_MAIN, freeStart, freeEnd, 2);
  OS_SetArenaLo(OS_ARENA_MAIN, allocatorEnd);
  start = (GetSharedTableEntryDA0(OS_ARENA_MAIN) + 15) & ~15;
  end = GetSharedTableEntryDC4(OS_ARENA_MAIN);
  *heap = NNS_FndCreateExpHeapEx(start, (end & ~15) - start, 0);
}

/* Called with the main heap when the program ends, before the Center starts
 * the network and by the paint screen; probably a check of the heap that is
 * empty in the retail game. */
void CheckMainHeap(void)
{
}

/* ---- The DMA queue ---- */

/* Forgets the queued transfers. */
void ClearDmaQueue(DmaQueue *queue)
{
  queue->count = 0;
}

/* Adds a transfer to the queue, which ProcessDmaQueue runs after the next
 * VBlank; an empty one is dropped. There is no check for a full queue. */
void EnqueueDmaRequest(DmaQueue *queue, DmaCommand *command)
{
  if (command->size != 0) {
    DmaCommand *entry = &queue->commands[queue->count++];

    /* Copied by member; a struct assignment compiles differently. */
    entry->source = command->source;
    entry->dest = command->dest;
    entry->size = command->size;
    entry->owned = command->owned;
  }
}

/* ---- Random numbers ---- */

/* The constructors of a random generator with a seed and no fixed sequence;
 * the second, which only calls the first, is the one gRandom is built
 * with. */
RandomState *ConstructRandomState(RandomState *random, unsigned int seed)
{
  SeedMicrogameRandomState(random, seed);
  random->sequence = 0;
  random->count = 0;
  random->index = 0;
  return random;
}

/* gRandom's constructor. */
RandomState *ConstructGlobalRandom(RandomState *random, unsigned int seed)
{
  target_02002bcc(random, seed);
  return random;
}
