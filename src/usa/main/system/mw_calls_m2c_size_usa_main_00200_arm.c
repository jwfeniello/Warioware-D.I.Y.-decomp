/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSoundHeap main_02006248_usa_m2c
/* NAMES END */
#include "wwdiy/system.h"

#define SOUND_HEAPS 3

/* The sound heap `index`: 0 SoundSystem.heap, 1 and 2 SoundSystem.heaps; 0
 * for any other index. */
int GetSoundHeap(int sound, int index) {
    if ((index >= 0) && (index < SOUND_HEAPS)) {
        return *(int *)(sound + (index * 4) + (unsigned long)&((SoundSystem *)0)->heap);
    }
    return 0;
}
