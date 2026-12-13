/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMusicArrangementPlayback ov013_021ded40_usa_Function
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define SeekTempoTiming target_02034728
#define StartAnimationSimple target_0200d730
#define IncrementCounter target_02039d4c
#define UpdateSceneLayerScroll target_02038cf0
#define PositionArrangementTimelineMarkers target_021e1d4c
#define ShowRecordPlaybackTime target_021e1e60
#define PlayRecordMelodyNote target_021e177c
#define PlayRecordDrumNote target_021e1890
#define UpdateAnimationTimer target_0200d814
#define InitTempoTiming target_020346e8
#define UpdateScrollWithSpeedButton target_02038d04
#define ScrollBackgroundStep target_02038d8c
/* NAMES END */
// NAME: mw_calls_typed_size_ov013_021ded40_usa_Function_arm
#include "wwdiy/record_home.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

/* The scene's control (SceneBase.control): virtual slot 3 is its frame
 * update, given the frame time. */
struct RecordHomeControl {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void update(int time);
};

/* The frame time: field 0x1C of the virtual base, found through the offset
 * in vtable[-3] (as PLAY_VIRTUAL_BASE_TIME in wwdiy/microgame_play.h). */
#define FRAME_TIME(home) (*(int *)((u8 *)(home) + *(int *)(*(u8 **)(home) - 0xc) + 0x1c))

/* SoundArc banks the preview notes play from: bank 11 + track for the
 * melodic tracks, 15 for the drums. */
#define PREVIEW_MELODY_BANK 0xb
#define PREVIEW_DRUM_BANK 0xf
/* The playhead's bounce when notes play (topSprites[HOME_TOP_PLAYHEAD]). */
#define PLAYHEAD_BOUNCE_ENTRY 2
#define PLAYHEAD_BOUNCE_ANIMATION 0x4d

extern "C" {
void UpdateSceneLayerScroll(...);
void SeekTempoTiming(...);
void PositionArrangementTimelineMarkers(...);
void ShowRecordPlaybackTime(...);
void PlayRecordMelodyNote(...);
void PlayRecordDrumNote(...);
void SetEntryAnimation(...);
void UpdateAnimationTimer(...);
void StartAnimationSimple(...);
void InitTempoTiming(...);
void SetSpriteAnimationIndex(...);
void UpdateScrollWithSpeedButton(...);
void ScrollBackgroundStep(...);
void IncrementCounter(...);

extern RecordFile *gSaveWriteRecord;

/* The screen's frame update. While the song plays it advances the timing,
 * moves the playhead and shows the time played; on each new step it plays
 * the step's notes (melodic tracks, then drums) and bounces the playhead,
 * and it rewinds at the end of the song. Then it marks the playing
 * pattern's label and bar, updates the control and the scrolling
 * background, and counts frames (IncrementCounter) while savingWindow.state is 0. */
void UpdateMusicArrangementPlayback(RecordHome *home)
{
    UpdateSceneLayerScroll(home);
    if (home->playing != 0) {
        SeekTempoTiming(&home->timing, FRAME_TIME(home));
        PositionArrangementTimelineMarkers(home);
        ShowRecordPlaybackTime(home);
    }
    if (home->timing.stepReached != 0) {

        s32 patternIndex;
        MusicPattern *pattern;
        s32 position;
        s32 played;
        s32 patternCount;
        s32 i;
        s32 step;
        RecordFile *record;
        RecordFile **recordPointer;
        position = home->timing.step;
        patternIndex = position / MUSIC_STEPS;
        step = position % MUSIC_STEPS;
        recordPointer = &gSaveWriteRecord;
        record = *recordPointer;
        patternCount = (u8)record->song.pattern_count;
        pattern = &record->song.patterns[patternIndex];
        played = 0;
        if (patternCount == 0)
            patternCount = 1;
        if (position < patternCount * MUSIC_STEPS) {
            for (i = 0; i < MUSIC_MELODIC_TRACKS; i++) {
                s32 note = pattern->notes[i][step];
                if (note != MUSIC_NO_NOTE) {
                    PlayRecordMelodyNote(home, patternIndex, i + PREVIEW_MELODY_BANK, i, note);
                    played = 1;
                }
            }
            for (i = 0; i < MUSIC_DRUM_ROWS; i++) {
                s32 drum = pattern->drums[i][step];
                if (drum != MUSIC_NO_NOTE) {
                    PlayRecordDrumNote(home, patternIndex, PREVIEW_DRUM_BANK, drum);
                    played = 1;
                }
            }
        }
        if (played) {
            s32 variant = 0;
            if ((u8)(*recordPointer)->song.option != 0)
                variant = 3;
            SetEntryAnimation(&home->topSprites[HOME_TOP_PLAYHEAD], 0, variant + PLAYHEAD_BOUNCE_ENTRY);
            UpdateAnimationTimer(home->topSprites[HOME_TOP_PLAYHEAD].motion);
            StartAnimationSimple(home->topSprites[HOME_TOP_PLAYHEAD].motion, 0, -1);
            StartAnimationSimple(home->topSprites[HOME_TOP_PLAYHEAD].motion, 9,
                                 (s16)(variant + PLAYHEAD_BOUNCE_ANIMATION));
            SeekTempoTiming(&home->timing, 0);
        }
        if (home->timing.step >= patternCount * MUSIC_STEPS)
            InitTempoTiming(&home->timing, 0);
    }
    {
    s32 k;
    s32 playingPattern = home->timing.step / MUSIC_STEPS;
    for (k = 0; k < MUSIC_PATTERNS; k++) {
        int blank;
        RecordHomeSprite *bar = &home->bars[k];
        blank = 0;
        /* The bar shows HOME_BAR_BLANK or HOME_BAR_BLANK_PLAYING. */
        if ((u16)(s16)(bar->animation - HOME_BAR_BLANK) <= 1)
            blank = 1;
        if (k == playingPattern) {
            SetEntryAnimation(&home->patternSprites[HOME_PATTERN_LABELS + k], 0, 1);
            if (blank)
                SetSpriteAnimationIndex(bar->image, HOME_BAR_BLANK_PLAYING);
            else
                SetSpriteAnimationIndex(bar->image, HOME_BAR_FILLED_PLAYING);
        } else {
            SetEntryAnimation(&home->patternSprites[HOME_PATTERN_LABELS + k], 0, 0);
            if (blank)
                SetSpriteAnimationIndex(bar->image, HOME_BAR_BLANK);
            else
                SetSpriteAnimationIndex(bar->image, HOME_BAR_FILLED);
        }
    }
    }
    {
        RecordHomeControl *control = (RecordHomeControl *)&home->base.control;
        control->update(FRAME_TIME(home));
    }
    UpdateScrollWithSpeedButton(home);
    ScrollBackgroundStep(home);
    if (home->savingWindow.state == 0)
        IncrementCounter(home, 1);
}
}
