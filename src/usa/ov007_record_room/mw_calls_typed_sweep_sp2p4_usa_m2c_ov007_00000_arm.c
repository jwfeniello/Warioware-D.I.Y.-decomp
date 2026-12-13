/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRecordStopButton ov007_021e0108_usa_m2c_sweep_sp2p4_byte
#define PressRecordNextButton ov007_021e02dc_usa_m2c_sweep_sp2p4_byte
#define ActivateButtonAndPlaySound target_02037bd4
#define StopRecordVoices target_021e2bb4
#define PlaySoundEffect target_02005ba4
#define InitTempoTiming target_020346e8
#define StopRecordPlayback target_021e3714
#define PlayNextRecord target_021e37d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

 PlaySoundEffect();
 InitTempoTiming();
 ActivateButtonAndPlaySound();
 StopRecordVoices();
 StopRecordPlayback();
 PlayNextRecord();

/* Press handler of the stop button: rewinds the record, ends a gap, stops
 * playback and the voices. */
void PressRecordStopButton(RecordPlayer *player, RecordSprite *button) {
    ActivateButtonAndPlaySound(player, button, 0, 1, 0);
    InitTempoTiming(&player->timing, 0);
    player->gapTime = 0;
    StopRecordPlayback(player);
    StopRecordVoices(player);
}

/* Press handler of the next button: stops the voices and goes to the next
 * record without a gap. */
void PressRecordNextButton(RecordPlayer *player, RecordSprite *button) {
    ActivateButtonAndPlaySound(player, button, 0, 1, 0);
    StopRecordVoices(player);
    PlayNextRecord(player);
    player->gapTime = 0;
    PlaySoundEffect(player->sound, RECORD_SOUND_ON);
}
