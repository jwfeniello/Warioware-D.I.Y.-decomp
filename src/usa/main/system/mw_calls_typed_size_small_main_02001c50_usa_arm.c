/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceStepSequence main_02001c50_usa_call
#define WrapTouchHistoryIndex main_02005000_usa_call
#define ShutdownSound main_02005d5c_usa_call
#define StartBackupRead main_02006ec8_usa_call
#define StartBackupClear main_02007188_usa_call
#define StartBackupWrite main_020074dc_usa_call
#define InitPalettes main_02007de0_usa_call
#define FreePalettes main_02007e24_usa_call
#define BeginBackupRequest target_0200772c
#define OS_CreateThread target_02093140
#define OS_WakeupThreadDirect target_020934dc
#define NNS_SndHeapDestroy target_0208dba4
#define AllocPalette target_02007994
#define FreePalette target_020079c0
#define FillPaletteBuffer target_020079ec
#define FreeSoundDataBuffers target_02005e68
#define StopStreamEffect target_020061c8
#define NNS_SndStopSoundAll target_0208bf78
#define NNS_SndCaptureStopOutputEffect target_0208f04c
#define NNS_SndHeapClear target_0208dbbc
#define RunBackupWrite target_02006c18
#define RunBackupRead target_02006c44
#define RunBackupClear target_02006c70
/* NAMES END */
#include "wwdiy/scene.h"
#include "wwdiy/system_small.h"

void BeginBackupRequest(BackupDevice *device);
void OS_CreateThread(void *thread, void (*entry)(), void *argument, void *stackTop, int stackSize,
                     int priority);
void OS_WakeupThreadDirect(void *thread);
void AllocPalette(PaletteBuffer *palette, int colors);
void FreePalette(PaletteBuffer *palette);
void FillPaletteBuffer(PaletteBuffer *palette, int color);
void FreeSoundDataBuffers(SoundSystem *sound);
void StopStreamEffect(SoundSystem *sound);
void NNS_SndStopSoundAll(void);
void NNS_SndCaptureStopOutputEffect(void);
void NNS_SndHeapDestroy(void *heap);       /* probably NNS_SndHeapDestroy */
void NNS_SndHeapClear(void *heap);
extern void RunBackupWrite();
extern void RunBackupRead();
extern void RunBackupClear();

/* One frame of a screen's step sequence: starts the step that was asked for,
 * or counts the frame and adds its time to the running one. */
void AdvanceStepSequence(StepSequence *sequence, int frameTime)
{
  int next = sequence->next;

  if (next == STEP_NONE) {
    ++sequence->frames;
    sequence->previousTime = sequence->time;
    sequence->time += frameTime;
  } else {
    sequence->step = next;
    sequence->next = STEP_NONE;
    sequence->frames = 0;
    sequence->time = 0;
  }
}

/* Brings an index into the 256-entry touch history back into range. */
int WrapTouchHistoryIndex(int index)
{
  while (index > TOUCH_HISTORY - 1)
    index -= TOUCH_HISTORY;
  while (index < 0)
    index += TOUCH_HISTORY;
  return index;
}

#define SOUND_HEAPS 3                  /* SoundSystem.heap and heaps[2], side by side */

/* Stops all sound and destroys the three sound heaps. The Center does this
 * before it goes online (InitSoundStreamHeapAndThread starts sound again). */
void ShutdownSound(SoundSystem *sound)
{
  int i;

  NNS_SndStopSoundAll();
  StopStreamEffect(sound);
  NNS_SndCaptureStopOutputEffect();
  FreeSoundDataBuffers(sound);
  for (i = 0; i < SOUND_HEAPS; ++i) {
    /* Heap i is reached by shifting the whole object by i words; indexing
     * from &sound->heap compiles differently. */
    SoundSystem *shifted = (SoundSystem *)((void **)sound + i);
    void *heap = shifted->heap;
    void **slot = &shifted->heap;

    if (heap != 0) {
      NNS_SndHeapClear(heap);
      NNS_SndHeapDestroy(*slot);
      *slot = 0;
    }
  }
}

/* The start of BackupDevice: the request its worker thread carries out, and
 * the thread's stack. */
typedef struct BackupWorker {
  void *buffer;                        /* 0x00 */
  int offset;                          /* 0x04 in the save area */
  int size;                            /* 0x08 bytes */
  unsigned char thread[0xCC - 0x0C];   /* 0x0C an OSThread */
  unsigned char stack[0x1000];         /* 0xCC */
  int lockId;                          /* 0x10CC BackupDevice.lockId; the stack's top */
} BackupWorker;
SYSTEM_FIELD(BackupWorker, thread, 0x0C);
SYSTEM_FIELD(BackupWorker, lockId, 0x10CC);
#define BACKUP_WORKER_PRIORITY 19

/* Starts reading from the save chip on the worker thread, after waiting for
 * the request before it. Like the next two it does nothing without a working
 * chip. */
void StartBackupRead(BackupDevice *device, int offset, void *buffer, int size)
{
  BackupWorker *worker = (BackupWorker *)device;

  if (device->ready != 0) {
    BeginBackupRequest(device);
    worker->buffer = buffer;
    worker->offset = offset;
    worker->size = size;
    OS_CreateThread(worker->thread, RunBackupRead, worker, worker->stack + sizeof(worker->stack),
                    sizeof(worker->stack), BACKUP_WORKER_PRIORITY);
    OS_WakeupThreadDirect(worker->thread);
  }
}

/* Starts filling a part of the save area with zeros. */
void StartBackupClear(BackupDevice *device, int offset, int size)
{
  BackupWorker *worker = (BackupWorker *)device;

  if (device->ready != 0) {
    BeginBackupRequest(device);
    worker->buffer = 0;
    worker->offset = offset;
    worker->size = size;
    OS_CreateThread(worker->thread, RunBackupClear, worker, worker->stack + sizeof(worker->stack),
                    sizeof(worker->stack), BACKUP_WORKER_PRIORITY);
    OS_WakeupThreadDirect(worker->thread);
  }
}

/* Starts writing to the save chip. */
void StartBackupWrite(BackupDevice *device, int offset, void *buffer, int size)
{
  BackupWorker *worker = (BackupWorker *)device;

  if (device->ready != 0) {
    BeginBackupRequest(device);
    worker->buffer = buffer;
    worker->offset = offset;
    worker->size = size;
    OS_CreateThread(worker->thread, RunBackupWrite, worker, worker->stack + sizeof(worker->stack),
                    sizeof(worker->stack), BACKUP_WORKER_PRIORITY);
    OS_WakeupThreadDirect(worker->thread);
  }
}

#define PALETTE_COLORS (PALETTE_BYTES / 2)

/* Gives each palette buffer of gPalettes room for 256 colours, all black. */
void InitPalettes(PaletteBuffer *palettes)
{
  int i;

  for (i = 0; i < PALETTE_COUNT; ++i) {
    AllocPalette(&palettes[i], PALETTE_COLORS);
    FillPaletteBuffer(&palettes[i], 0);
  }
}

/* Frees the colours of all of them. */
void FreePalettes(PaletteBuffer *palettes)
{
  int i;

  for (i = 0; i < PALETTE_COUNT; ++i)
    FreePalette(&palettes[i]);
}
