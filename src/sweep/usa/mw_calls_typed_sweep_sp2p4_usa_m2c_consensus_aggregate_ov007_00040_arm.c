/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseRecordVolumeKnob ov007_021e2224_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ReleaseRecordPositionKnob ov007_021e24d0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

extern SceneCallback gNoCallback;
void PlaySoundEffect(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

/* Release handler of the volume knob: ends its drag. */
void ReleaseRecordVolumeKnob(RecordPlayer *player, RecordSprite *knob) {
    ActivateButtonAndPlaySound(player, knob, 0U, 0, 0);
    knob->release = gNoCallback;
    knob->step = gNoCallback;
    PlaySoundEffect(player->sound, RECORD_SOUND_KNOB_RELEASE);
}

/* Release handler of the position knob: ends its drag; the knob shows
 * animation 2 while playing, 0 when stopped. */
void ReleaseRecordPositionKnob(RecordPlayer *player, RecordSprite *knob) {
    if (player->playing != 0) {
        ActivateButtonAndPlaySound(player, knob, 0U, 2, 0);
    } else {
        ActivateButtonAndPlaySound(player, knob, 0U, 0, 0);
    }
    knob->release = gNoCallback;
    knob->step = gNoCallback;
    player->positionHeld = 0;
    PlaySoundEffect(player->sound, RECORD_SOUND_KNOB_RELEASE);
}
