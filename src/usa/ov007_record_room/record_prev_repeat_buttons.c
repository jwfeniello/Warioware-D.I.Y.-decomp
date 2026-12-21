typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

void PlaySoundEffect(void *, s32);
void InitTempoTiming(MusicTiming *, s32);
void ShowButtonStateAndPlaySound(void *, void *, u8, s32, s32);
void StopRecordVoices(void *);
void PlayPreviousRecord(RecordPlayer *);

/* Press handler of the previous button: stops the voices, then goes to the
 * previous record during a gap or near the start of a record, and
 * otherwise restarts the record. */
void PressRecordPreviousButton(RecordPlayer *player, RecordSprite *button) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ShowButtonStateAndPlaySound(player, button, 0U, 1, outgoing_0);
    StopRecordVoices(player);
    PlaySoundEffect(player->sound, RECORD_SOUND_ON);
    if ((player->gapTime != 0) || (player->timing.position < RECORD_RESTART_POSITION)) {
        PlayPreviousRecord(player);
        player->gapTime = 0;
        return;
    }
    InitTempoTiming(&player->timing, 0);
}

/* Press handler of the repeat button: cycles the repeat mode off, all, one
 * (button animations 1, 3, 5). */
void CycleRecordRepeatMode(RecordPlayer *player, RecordSprite *button) {
    s32 outgoing_0;
    u32 mode;

    mode = player->repeatMode;
    switch (mode) {
    case RECORD_REPEAT_OFF:
        outgoing_0 = 0;
        ShowButtonStateAndPlaySound(player, button, 0U, 1, outgoing_0);
        player->repeatMode = RECORD_REPEAT_ALL;
        PlaySoundEffect(player->sound, RECORD_SOUND_ON);
        return;
    case RECORD_REPEAT_ALL:
        outgoing_0 = 0;
        ShowButtonStateAndPlaySound(player, button, 0U, 3, outgoing_0);
        player->repeatMode = RECORD_REPEAT_ONE;
        PlaySoundEffect(player->sound, RECORD_SOUND_ON);
        return;
    case RECORD_REPEAT_ONE:
        outgoing_0 = 0;
        ShowButtonStateAndPlaySound(player, button, 0U, 5, outgoing_0);
        player->repeatMode = RECORD_REPEAT_OFF;
        PlaySoundEffect(player->sound, RECORD_SOUND_OFF);
        return;
    }
}
