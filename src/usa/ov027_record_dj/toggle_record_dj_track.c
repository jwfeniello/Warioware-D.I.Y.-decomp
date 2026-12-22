#include "wwdiy/record_dj.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"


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
