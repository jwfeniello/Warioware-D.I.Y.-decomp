#include "wwdiy/system_small.h"

void OS_Init(void);
void InitMainHeap(int *heap);
void *ReadFileIntoBuffer(const char *path, void *data, int *length);
void FS_ChangeDir(const char *path);
void DestroyVectorStorage_02001dd4(PointerVector *vector);
void OperatorDelete_02002878(void *block);
extern int gMainHeap;        /* the main heap: the handle InitMainHeap makes */
extern const char gRootDirectory[]; /* "/" */
extern void *gTaskVtable[];    /* Task's vtable */

/* NitroSDK RTCDate. */
typedef struct CalendarDate {
  int year;                        /* since 2000 */
  int month;
  int day;
  int weekday;                     /* 0 is Sunday */
} CalendarDate;
void RTC_ConvertDayToDate(CalendarDate *date, int day);

typedef void (*TaskMethod)(Task *);
/* Task's virtual slots. 0 and 1 are the destructors. */
enum TaskSlot {
  TASK_START = 2,                  /* the object's own start work */
  TASK_RUN_START = 3,              /* called from outside: runs TASK_START */
  TASK_STEP = 4,                   /* the object's own frame work */
  TASK_UPDATE = 5,                 /* UpdateTask: times the frame and runs TASK_STEP */
  TASK_DRAW = 6,                   /* the object's own drawing */
  TASK_RUN_DRAW = 7                /* runs TASK_DRAW unless the task is hidden */
};
#define TASK_METHOD(task, slot) (((TaskMethod *)(task)->vtable)[slot])

/* Called by the start-up code (CopyAutoloadSections) once the ITCM and DTCM parts of
 * the program are copied to their places. Empty in this game. */
void AutoloadCallback(void)
{
}

/* Empty. The network libraries call it with the address of their
 * "[SDK+...]" version text, only to keep the text in the program. */
void KeepVersionText(void)
{
}

/* The start-up code calls this before the static constructors: starts the
 * operating system library and makes the main heap. */
void InitSystemAndHeap(void)
{
  OS_Init();
  InitMainHeap(&gMainHeap);
}

/* Reads a whole file into `data`, or into a new heap block when `data` is
 * null, and returns the buffer. */
void *LoadFile(const char *path, void *data)
{
  int length = 0;

  return ReadFileIntoBuffer(path, data, &length);
}

/* Splits a day number (days since 2000, as the save file keeps them) into the
 * date shown on the menus. */
void GetDateTimeFields(int dayNumber, int *year, int *month, int *day, int *weekday)
{
  CalendarDate date;

  RTC_ConvertDayToDate(&date, dayNumber);
  *year = date.year;
  *month = date.month;
  *day = date.day;
  *weekday = date.weekday;
}

/* Sets the ROM directory that file names are relative to, given from the
 * root. */
void SetRomDirectory(const char *directory)
{
  FS_ChangeDir(gRootDirectory);
  FS_ChangeDir(directory);
}

/* ---- Task: the base class of everything that is updated every frame
 * (C++ class IComponent by its type info) ---- */

/* The constructor. */
void ConstructTask(Task *task)
{
  task->vtable = gTaskVtable;
  task->unknown4 = 0;
  task->unknown8 = 0;
  task->unknown10 = 0;
  task->unknownC = 0;
  task->paused = 0;
  task->hidden = 0;
  task->time = 0;
  task->frameTime = 0;
  task->frames = 0;
}

/* TASK_STEP of the base class: nothing. */
void StepTaskDefault(void)
{
}

/* TASK_RUN_DRAW: draws the task unless it is hidden. */
void DrawTaskIfVisible(Task *task)
{
  if (task->hidden == 0)
    TASK_METHOD(task, TASK_DRAW)(task);
}

/* TASK_DRAW of the base class: nothing. */
void DrawTaskDefault(void)
{
}

/* TASK_START of the base class: nothing. */
void StartTaskDefault(void)
{
}

/* ---- Update lists: a std::vector of pointers and its iterators ---- */

/* end(): the address after the last element. */
void GetVectorEnd(void ***end, PointerVector *vector)
{
  *end = vector->data + vector->size;
}

/* Start work of IComposite, the class of tasks with a list of children:
 * nothing (its slot 2). */
void StartCompositeDefault(void)
{
}

/* Task's deleting destructor; there is nothing to destruct. */
Task *DeleteTask(Task *task)
{
  OperatorDelete_02002878(task);
  return task;
}

/* Frame work of IComposite itself (its slot 5), before its children are
 * updated: nothing. */
void StepCompositeDefault(void)
{
}

/* std::reverse_iterator: `base` is one past the element it stands for, whose
 * address is stored in `element` when it is read. */
typedef struct ReverseIterator {
  void **element;
  void **base;
} ReverseIterator;

/* The address of the element the iterator stands for. */
void **DereferenceReverseIterator(ReverseIterator *iterator)
{
  void **element = iterator->base - 1;

  iterator->element = element;
  return element;
}

/* iterator++: `previous` gets the iterator as it was. */
void PostIncrementReverseIterator(ReverseIterator *previous, ReverseIterator *iterator)
{
  previous->element = iterator->element;
  previous->base = iterator->base;
  --iterator->base;
}

/* Drawing of IComposite itself (its slot 9), after its children: nothing. */
void DrawCompositeDefault(void)
{
}

/* The vector's destructor: frees the storage, not the objects in it. */
PointerVector *DestructPointerVector(PointerVector *vector)
{
  DestroyVectorStorage_02001dd4(vector);
  return vector;
}

/* std::swap, used when a vector changes to larger storage: the first for
 * its size and capacity, the second for its data pointer. */
void SwapVectorSizes(unsigned int *a, unsigned int *b)
{
  unsigned int old = *a;

  *a = *b;
  *b = old;
}

/* The same for two data pointers. */
void SwapVectorData(void ***a, void ***b)
{
  void **old = *a;

  *a = *b;
  *b = old;
}

/* A step sequence starts cleared: step 0, with step 0 also asked for, so
 * that the first AdvanceStepSequence starts it. */
void ClearStepSequence(StepSequence *sequence)
{
  sequence->step = 0;
  sequence->next = 0;
  sequence->frames = 0;
  sequence->time = 0;
  sequence->previousTime = 0;
}

/* TASK_RUN_START: starts the task. */
void StartTask(Task *task)
{
  TASK_METHOD(task, TASK_START)(task);
}

/* Task's destructor: nothing to do. */
void DestructTask(void)
{
}
