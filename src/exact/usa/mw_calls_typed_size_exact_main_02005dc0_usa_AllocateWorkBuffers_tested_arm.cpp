/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocSoundHeaps main_02005dc0_usa_AllocateWorkBuffers
#define FreeSoundDataBuffers target_02005e68
#define AllocWithFlags target_02002730
#define CreateHeapInRegion target_0208db34
/* NAMES END */
#include "wwdiy/system.h"
extern "C" {
void FreeSoundDataBuffers(SoundSystem *);
void *AllocWithFlags(unsigned, int);
void *CreateHeapInRegion(void *, unsigned);
}

/* Makes sure the sound system has its two extra sound heaps: if either is
 * missing, frees both and allocates two 100 KB blocks with a heap on each.
 * Returns 1 when both heaps exist, else frees what was made and returns
 * 0. */
extern "C" int AllocSoundHeaps(SoundSystem *sound) {
  if (sound->heaps[0] && sound->heaps[1])
    return 1;
  FreeSoundDataBuffers(sound);
  for (int i = 0; i < 2; ++i) {
    sound->blocks[i] = AllocWithFlags(SOUND_BLOCK_SIZE, 0);
    if (sound->blocks[i])
      sound->heaps[i] = CreateHeapInRegion(sound->blocks[i], SOUND_BLOCK_SIZE);
  }
  if (sound->heaps[0] && sound->heaps[1])
    return 1;
  FreeSoundDataBuffers(sound);
  return 0;
}
