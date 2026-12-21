typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

 PlaySoundEffect();
 InitTempoTiming();
 ShowButtonStateAndPlaySound();
 StopRecordVoices();
 StopRecordPlayback();
 PlayNextRecord();

/* Press handler of the stop button: rewinds the record, ends a gap, stops
 * playback and the voices. */
void PressRecordStopButton(RecordPlayer *player, RecordSprite *button) {
    ShowButtonStateAndPlaySound(player, button, 0, 1, 0);
    InitTempoTiming(&player->timing, 0);
    player->gapTime = 0;
    StopRecordPlayback(player);
    StopRecordVoices(player);
}

/* Press handler of the next button: stops the voices and goes to the next
 * record without a gap. */
void PressRecordNextButton(RecordPlayer *player, RecordSprite *button) {
    ShowButtonStateAndPlaySound(player, button, 0, 1, 0);
    StopRecordVoices(player);
    PlayNextRecord(player);
    player->gapTime = 0;
    PlaySoundEffect(player->sound, RECORD_SOUND_ON);
}
