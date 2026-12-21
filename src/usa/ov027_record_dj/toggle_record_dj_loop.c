typedef unsigned int u32;
typedef int s32;
#include "wwdiy/record_dj.h"

void PlaySoundEffect(void *, s32);
void ShowButtonStateAndPlaySound(void *, void *, u8, s32, s32);

/* Press handler of the loop button: on, the current pattern plays again
 * and again (nextPattern = pattern); off, the next pattern follows again
 * (the first after the last). */
void ToggleRecordDjLoop(RecordDj *dj, RecordDjSprite *button) {
    s32 next;

    if (dj->loopPattern != 0) {
        ShowButtonStateAndPlaySound(dj, button, 0U, 2, 0);
        dj->loopPattern = 0;
        PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_OFF);
        next = dj->pattern + 1;
        dj->nextPattern = next;
        if (next >= RECORD_DJ_UBYTE(RECORD_DJ_RECORD->song.pattern_count)) {
            dj->nextPattern = 0;
        }
        return;
    }
    ShowButtonStateAndPlaySound(dj, button, 0U, 1, 0);
    dj->loopPattern = 1;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_ON);
    dj->nextPattern = dj->pattern;
}
