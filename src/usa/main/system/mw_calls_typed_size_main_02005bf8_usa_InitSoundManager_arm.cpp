/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSoundManager main_02005bf8_usa_InitSoundManager
#define ConstructStreamBuffer target_02005ca0
#define NNS_SndHandleInit target_0208c33c
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;
extern "C" {
void ConstructStreamBuffer(void *), NNS_SndHandleInit(void *);
}

/* The sound system's constructor (run by the static initialiser
 * __sinit_020b7014 on gSound): clears the handles, heaps, blocks and the
 * stream effect, sets the volume (and restoredMasterVolume) to 127 and the fade
 * floor to 0. */
extern "C" SoundSystem *InitSoundManager(SoundSystem *sound) {
  ConstructStreamBuffer(sound->unknownD4008);
  NNS_SndHandleInit(sound->musicHandle);
  sound->unknownD50E4 = 0;
  for (int i = 0; i < 3; i++)
    (&sound->heap)[i] = 0;         /* heap and heaps[0..1] */
  for (int i = 0; i < 2; i++)
    sound->blocks[i] = 0;
  sound->effectBuffer = 0;
  sound->unknownD50D0 = 1;
  sound->unknownD50D1 = 1;
  sound->fadingOut = 0;
  sound->musicStarted = 0;
  sound->volume = SOUND_MAX_VOLUME;
  sound->minVolume = 0;
  sound->restoredMasterVolume = SOUND_MAX_VOLUME;
  sound->effect.counter = 0;
  sound->effect.level = 0;
  sound->effect.samples = 0;
  sound->effect.rate = 0;
  return sound;
}
