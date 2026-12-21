#include "wwdiy/system.h"

extern BackupDevice gBackupDevice;
int RetryCardOperation(BackupDevice *);
int NNS_SndHeapSaveState(void *heap);             /* saves the heap's state, for a later load */
int NNS_SndArcLoadGroup(int group, int heap);               /* loads a group of the sound archive into a heap */
void NNS_SndHeapLoadState(void *heap, int level);

/* The state of the main sound heap that holds only the sounds every screen
 * uses, probably. */
#define SOUND_HEAP_COMMON_LEVEL 1

/* Changes the sounds of the screen: drops what the main sound heap got after
 * its first state and loads sound group `group` there, unless the music has
 * been started already. Returns whether the group was loaded. */
int LoadScreenSoundGroup(SoundSystem *sound, int group) {
    int loaded;

    if (sound->musicStarted != 0) {
        return 0;
    }
    RetryCardOperation(&gBackupDevice);
    NNS_SndHeapLoadState(sound->heap, SOUND_HEAP_COMMON_LEVEL);
    if (NNS_SndArcLoadGroup(group, (int)sound->heap) != 0) {
        loaded = 1;
    } else {
        loaded = 0;
    }
    NNS_SndHeapSaveState(sound->heap);
    return loaded;
}
