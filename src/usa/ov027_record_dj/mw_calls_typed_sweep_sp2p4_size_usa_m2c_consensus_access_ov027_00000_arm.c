/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleRecordDjTrack ov027_021df97c_usa_m2c_consensus_access_sweep_sp2p4_deref_u8_s
#define PlaySoundEffect target_02005ba4
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/record_dj.h"

void PlaySoundEffect();
void ShowButtonStateAndPlaySound();

/* Press handler of the five track buttons: mutes the button's track
 * (trackOn[id] = 0, animation 2) or turns it on again (animation 1). */
void ToggleRecordDjTrack(RecordDj *dj, RecordDjSprite *button) {
    u8 track;
    u8 *trackOn;

    track = button->id;
    trackOn = dj->trackOn;
    if (trackOn[track] != 0) {
        ShowButtonStateAndPlaySound(dj, button, 0U, 2, 0);
        trackOn[track] = 0;
        PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_OFF);
        return;
    }
    ShowButtonStateAndPlaySound(dj, button, 0U, 1, 0);
    trackOn[track] = 1;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_ON);
}
