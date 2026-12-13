/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseRecordDjVolumeKnob ov027_021dfc3c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ReleaseRecordDjPitchKnob ov027_021dfee8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ReleaseRecordDjEffectKnob ov027_021e00e8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ReleaseRecordDjDisc ov027_021e08ec_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
#include "wwdiy/record_dj.h"

extern SceneCallback gNoCallback;
void PlaySoundEffect(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

/* Release handler of the volume knob (RECORD_DJ_CB_RELEASE_VOLUME): ends
 * the drag. */
void ReleaseRecordDjVolumeKnob(RecordDj *dj, RecordDjSprite *knob) {
    ActivateButtonAndPlaySound(dj, knob, 0U, 0, 0);
    knob->release = gNoCallback;
    knob->step = gNoCallback;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_KNOB_RELEASE);
}

/* Release handler of the pitch knob (RECORD_DJ_CB_RELEASE_PITCH). */
void ReleaseRecordDjPitchKnob(RecordDj *dj, RecordDjSprite *knob) {
    ActivateButtonAndPlaySound(dj, knob, 0U, 0, 0);
    knob->release = gNoCallback;
    knob->step = gNoCallback;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_KNOB_RELEASE);
}

/* Release handler of the effect knob (RECORD_DJ_CB_RELEASE_EFFECT). */
void ReleaseRecordDjEffectKnob(RecordDj *dj, RecordDjSprite *knob) {
    ActivateButtonAndPlaySound(dj, knob, 0U, 0, 0);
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
