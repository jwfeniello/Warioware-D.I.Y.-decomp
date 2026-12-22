#include "wwdiy/system.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

s32 NNS_SndHeapSaveState(s32 *);
s32 IsIdle(s32, s32);
s32 NNS_SndArcPlayerSetup(s32);
void  NNS_SndSetMasterVolume(s32, s32, s32);
void  NNS_SndArcInit(void *, s32 *, s32, s32);
void NNS_SndInit(void);
void NNS_SndCaptureStartOutputEffect(s32, s32, u32);

/* "/Sound/DSMIO_NTR_Sound_US.sdat", the sound archive. */
extern s32 target_020bfef8;

/* Starts the sound system: checks the save chip first (RetryCardOperation,
 * probably because the archive is read from the card), creates the sound
 * heap on heapArea, opens the sound archive on it, sets up the players,
 * loads group 0 into the heap (IsIdle, probably NNS_SndArcLoadGroup) and
 * saves the heap state (NNS_SndHeapSaveState, probably
 * NNS_SndHeapSaveState), starts the stream thread, and resets the music
 * fade to full volume. */
void InitSoundStreamHeapAndThread(SoundSystem *sound)
{
  u32 heap;
  RetryCardOperation(&gBackupDevice);
  NNS_SndInit();
  heap = (u32) (sound->heap = (void *) NNS_SndHeapCreate(sound, SOUND_HEAP_SIZE));
  NNS_SndArcInit(sound->archive, &target_020bfef8, (s32) heap, 0);
  NNS_SndArcPlayerSetup(0);
  IsIdle(0, (s32) sound->heap);
  NNS_SndHeapSaveState((s32 *) sound->heap);
  NNS_SndCaptureStartOutputEffect(sound->streamBuffer, 0x1000, 0U);
  sound->fadingOut = 0;
  sound->musicStarted = 0;
  sound->volume = SOUND_MAX_VOLUME;
  sound->minVolume = 0;
  sound->restoredMasterVolume = SOUND_MAX_VOLUME;
  NNS_SndSetMasterVolume(SOUND_MAX_VOLUME, (s32) sound->unknownD5000, 0);
}
