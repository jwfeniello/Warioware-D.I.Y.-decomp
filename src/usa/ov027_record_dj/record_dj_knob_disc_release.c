typedef int s32;
#include "wwdiy/record_dj.h"

extern SceneCallback gNoCallback;
void PlaySoundEffect(void *, s32);
void ShowButtonStateAndPlaySound(void *, void *, u8, s32, s32);

/* Release handler of the volume knob (RECORD_DJ_CB_RELEASE_VOLUME): ends
 * the drag. */
void ReleaseRecordDjVolumeKnob(RecordDj *dj, RecordDjSprite *knob) {
    ShowButtonStateAndPlaySound(dj, knob, 0U, 0, 0);
    knob->release = gNoCallback;
    knob->step = gNoCallback;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_KNOB_RELEASE);
}

/* Release handler of the pitch knob (RECORD_DJ_CB_RELEASE_PITCH). */
void ReleaseRecordDjPitchKnob(RecordDj *dj, RecordDjSprite *knob) {
    ShowButtonStateAndPlaySound(dj, knob, 0U, 0, 0);
    knob->release = gNoCallback;
    knob->step = gNoCallback;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_KNOB_RELEASE);
}

/* Release handler of the effect knob (RECORD_DJ_CB_RELEASE_EFFECT). */
void ReleaseRecordDjEffectKnob(RecordDj *dj, RecordDjSprite *knob) {
    ShowButtonStateAndPlaySound(dj, knob, 0U, 0, 0);
    knob->release = gNoCallback;
    knob->step = gNoCallback;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_KNOB_RELEASE);
}

/* Release handler of the disc (RECORD_DJ_CB_RELEASE_DISC): ends the
 * scratch. */
void ReleaseRecordDjDisc(RecordDj *dj, RecordDjSprite *disc) {
    disc->release = gNoCallback;
    disc->step = gNoCallback;
    dj->scratching = 0;
}
