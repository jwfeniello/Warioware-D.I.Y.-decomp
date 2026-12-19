/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseRecordVolumeKnob ov007_021e2224_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ReleaseRecordPositionKnob ov007_021e24d0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ShowButtonStateAndPlaySound target_02037bd4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

extern SceneCallback gNoCallback;
void PlaySoundEffect(void *, s32);
void ShowButtonStateAndPlaySound(void *, void *, u8, s32, s32);

/* Release handler of the volume knob: ends its drag. */
void ReleaseRecordVolumeKnob(RecordPlayer *player, RecordSprite *knob) {
    ShowButtonStateAndPlaySound(player, knob, 0U, 0, 0);
    knob->release = gNoCallback;
    knob->step = gNoCallback;
    PlaySoundEffect(player->sound, RECORD_SOUND_KNOB_RELEASE);
}

/* Release handler of the position knob: ends its drag; the knob shows
 * animation 2 while playing, 0 when stopped. */
void ReleaseRecordPositionKnob(RecordPlayer *player, RecordSprite *knob) {
    if (player->playing != 0) {
        ShowButtonStateAndPlaySound(player, knob, 0U, 2, 0);
    } else {
        ShowButtonStateAndPlaySound(player, knob, 0U, 0, 0);
    }
    knob->release = gNoCallback;
    knob->step = gNoCallback;
    player->positionHeld = 0;
    PlaySoundEffect(player->sound, RECORD_SOUND_KNOB_RELEASE);
}
