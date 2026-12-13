/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordPlayback ov007_021e2670_usa_Function
#define SetEntryAnimation target_02011960
#define SeekTempoTiming target_02034728
#define PlayNextRecord target_021e37d0
#define PlayRecordNote target_021e28b0
#define PlayRecordDrum target_021e2a44
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
#include "wwdiy/record_player.h"

/* The frame time: field RECORD_PLAYER_FRAME_TIME_OFFSET of the virtual base,
 * whose offset is in vtable[-3]. */
#define FRAME_TIME(player) \
    (*(s32 *)((u8 *)(player) + (*(s32 **)(player))[-3] + RECORD_PLAYER_FRAME_TIME_OFFSET))

extern "C" {
void SetEntryAnimation(void *, s32, s32);
void SeekTempoTiming(MusicTiming *, s32);
void PlayNextRecord(RecordPlayer *);
void PlayRecordNote(RecordPlayer *, s32, s32, s32, s32);
void PlayRecordDrum(RecordPlayer *, s32, s32, s32);
void SetSpriteAnimationIndex(u8 *, s32);
}

/* Plays the loaded record, every frame. While playing (and the position
 * knob is not held) it counts down the gap before a record, or else
 * advances the timing by the frame time. When the timing reaches a new step
 * it plays the step's notes and drums (melodic track t on sequence player
 * 11 + t, the rhythm track on player 15); past the last pattern it goes to
 * the next record. On each beat it restarts the beat sprites and lights. */
extern "C" void UpdateRecordPlayback(RecordPlayer *player)
{
    if (player->playing != 0 && player->positionHeld == 0) {
        s32 t = player->gapTime;
        if (t != 0) {
            player->gapTime = t - FRAME_TIME(player);
            SetEntryAnimation(&player->beatSprites[0], 0, 0);
            SetEntryAnimation(&player->beatSprites[1], 0, 0);
            if (player->gapTime < 0) {
                player->gapTime = 0;
                SetEntryAnimation(&player->beatSprites[0], 0, 1);
                SetEntryAnimation(&player->beatSprites[1], 0, 1);
            }
        } else {
            SeekTempoTiming(&player->timing, FRAME_TIME(player));
        }
    }
    if (player->timing.stepReached == 0)
        return;
    RecordFile *record = player->record;
    s32 n = player->timing.step;
    if (n >= ((u8)record->song.pattern_count << 5)) {
        PlayNextRecord(player);
        return;
    }
    s32 pattern = n / MUSIC_STEPS;
    s32 step = n % MUSIC_STEPS;
    s32 i;
    MusicPattern *notes = &record->song.patterns[pattern];
    for (i = 0; i < MUSIC_MELODIC_TRACKS; i++) {
        s32 note = notes->notes[i][step];
        if (note != MUSIC_NO_NOTE) {
            PlayRecordNote(player, pattern, i + 11, i, note);
            SeekTempoTiming(&player->timing, 0);
        }
    }
    for (i = 0; i < MUSIC_DRUM_ROWS; i++) {
        s32 drum = notes->drums[i][step];
        if (drum != MUSIC_NO_NOTE) {
            PlayRecordDrum(player, pattern, 15, drum);
            SeekTempoTiming(&player->timing, 0);
        }
    }
    s32 q = step % MUSIC_STEPS_PER_BEAT;
    if (q == 0) {
        SetEntryAnimation(&player->beatSprites[0], 0, 1);
        SetEntryAnimation(&player->beatSprites[1], 0, 1);
    }
    if (q != 0)
        return;
    for (i = 0; i <= 0xf; i++) {
        RecordSprite *light = &player->beatLights[i];
        if (light->animation != RECORD_BEAT_SKIP_ANIMATION)
            SetSpriteAnimationIndex(light->image, RECORD_BEAT_ANIMATION);
    }
}
