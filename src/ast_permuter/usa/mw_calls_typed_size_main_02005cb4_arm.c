/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSoundStreamHeapAndThread main_02005cb4_usa_ast
#define RetryCardOperation target_020076b4
#define AllocNextFreeSlot target_0208dce0
#define IsIdle target_0208dea0
#define gBackupDevice target_0219f920
#define NNS_SndArcPlayerSetup target_0208e894
#define CreateHeapInRegion target_0208db34
#define CallSendSoundCommand17 target_0208bf6c_a3
#define NNS_SndArcInit target_0208d440_a4
#define ShutdownSoundSystem target_0208beb4
#define StartSoundStreamThread target_0208eff8
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

extern s32 gBackupDevice;
s32 RetryCardOperation(s32 *);
s32 AllocNextFreeSlot(s32 *);
s32 IsIdle(s32, s32);
s32 NNS_SndArcPlayerSetup(s32);
u32 CreateHeapInRegion(void *, s32);
void  CallSendSoundCommand17(s32, s32, s32);
void  NNS_SndArcInit(void *, s32 *, s32, s32);
void ShutdownSoundSystem(void);
void StartSoundStreamThread(s32, s32, u32);

/* "/Sound/DSMIO_NTR_Sound_US.sdat", the sound archive. */
extern s32 target_020bfef8;

/* Starts the sound system: checks the save chip first (RetryCardOperation,
 * probably because the archive is read from the card), creates the sound
 * heap on heapArea, opens the sound archive on it, sets up the players,
 * loads group 0 into the heap (IsIdle, probably NNS_SndArcLoadGroup) and
 * saves the heap state (AllocNextFreeSlot, probably
 * NNS_SndHeapSaveState), starts the stream thread, and resets the music
 * fade to full volume. */
void InitSoundStreamHeapAndThread(SoundSystem *sound)
{
  u32 heap;
  RetryCardOperation(&gBackupDevice);
  ShutdownSoundSystem();
  heap = (u32) (sound->heap = (void *) CreateHeapInRegion(sound, SOUND_HEAP_SIZE));
  NNS_SndArcInit(sound->archive, &target_020bfef8, (s32) heap, 0);
  NNS_SndArcPlayerSetup(0);
  IsIdle(0, (s32) sound->heap);
  AllocNextFreeSlot((s32 *) sound->heap);
  StartSoundStreamThread(sound->streamThread, 0x1000, 0U);
  sound->fadingOut = 0;
  sound->musicStarted = 0;
  sound->volume = SOUND_MAX_VOLUME;
  sound->minVolume = 0;
  sound->unknownD50DC = SOUND_MAX_VOLUME;
  CallSendSoundCommand17(SOUND_MAX_VOLUME, (s32) sound->unknownD5000, 0);
}
