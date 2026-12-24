#include "wwdiy/record_home.h"
#include "wwdiy/save_access.h"
extern "C" {
extern u8 target_0219f010[];
extern SceneCallback gRecordHomeHandlers[];
void InitBlankMusicPattern(MusicPattern *);
void SetControlVisibility(void *, int);
void SetSpriteAnimationIndex(u8 *image, short animation);
void MoveDisplayObjectTo(RecordHomeSprite *, int x, int y, int, int);
void SetEntryAnimation(RecordHomeSprite *, int, int);
void InitTempoTiming(MusicTiming *, int);
void PositionArrangementTimelineMarkers(RecordHome *);
void ClearMotion(u8 *);
void ShowRecordSongLength(RecordHome *);
void ShowRecordPlaybackTime(RecordHome *);
void PlaySoundEffect(MusicSound *, int sound);
}

#define EDITED_RECORD ((RecordFile *)gSaveManager.writeRecord)
#define BLANK_SONG_TEMPO 6                /* 120 BPM */
#define HOME_SOUND_DELETE 36
#define HOME_PALETTE_UNUSED 2             /* patterns after the end of the song */

#pragma always_inline on
static inline void SetPalette(RecordHomeSprite *sprite, int palette) { sprite->palette = palette; }

/* The thumbnail of the last pattern played. */
#define LAST_THUMBNAIL(home) \
    ((home)->patternSprites[HOME_UBYTE(EDITED_RECORD->song.pattern_count) - 1 + HOME_PATTERN_THUMBNAILS])

/* HOME_HANDLER_DELETE_CONFIRMED, yes to "Delete this music?": empties all 24
 * patterns, sets the song's option, tempo and length back to their defaults,
 * stops the preview and redraws the song page with the delete sound. */
extern "C" void ClearEditedSong(RecordHome *home) {
    RecordFile *record = EDITED_RECORD;
    MusicSong *song = &record->song;
    for (int i = 0; i < MUSIC_PATTERNS; i++)
        InitBlankMusicPattern(&song->patterns[i]);
    record->song.option = 0;
    record->song.tempo = BLANK_SONG_TEMPO;
    record->song.pattern_count = MUSIC_PATTERNS;

    SetControlVisibility(&home->makeList, 1);
    SetControlVisibility(&home->editList, 0);
    for (int i = 0; i < MUSIC_PATTERNS; i++) {
        RecordHomeSprite *thumbnail = &home->patternSprites[HOME_PATTERN_THUMBNAILS + i];
        SetSpriteAnimationIndex(thumbnail->image, HOME_THUMBNAIL_BLANK);
        RecordHomeSprite *bar;
        if (i != 0) {
            bar = &home->bars[i];
            SetSpriteAnimationIndex(bar->image, HOME_BAR_BLANK);
        } else {
            bar = &home->bars[i];
            SetSpriteAnimationIndex(bar->image, HOME_BAR_BLANK_PLAYING);
        }
        SetControlVisibility(bar, 1);
    }
    SetSpriteAnimationIndex(home->patternSprites[HOME_PATTERN_TEMPO].image,
                            HOME_UBYTE(EDITED_RECORD->song.tempo) + HOME_TEMPO_ANIMATION);
    MoveDisplayObjectTo(&home->patternSprites[HOME_PATTERN_OPTION], 160, -21, 8, 4);
    home->topSprites[HOME_TOP_GOAL].x = LAST_THUMBNAIL(home).x + 13;
    home->topSprites[HOME_TOP_GOAL].y = LAST_THUMBNAIL(home).y - 32;

    /* stop the preview, as ResetPreviewPlayback */
    if (home->playing) {
        SetEntryAnimation(&home->bars[HOME_BAR_PLAY], 0, 0);
        SceneCallback onPress = gRecordHomeHandlers[HOME_HANDLER_PLAY_11];
        onPress.adjust -= SCENE_CALLBACK_ADJUST;
        home->bars[HOME_BAR_PLAY].press = onPress;
        home->playing = 0;
    }
    target_0219f010[HOME_SYSTEM_BUSY] = 0;
    InitTempoTiming(&home->timing, 0);
    PositionArrangementTimelineMarkers(home);
    ClearMotion(home->topSprites[HOME_TOP_PLAYHEAD].motion);
    if (HOME_UBYTE(EDITED_RECORD->song.option))
        SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_OPTION_STOPPED);
    else
        SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_STOPPED);

    ShowRecordSongLength(home);
    ShowRecordPlaybackTime(home);
    for (int i = 0; i < MUSIC_PATTERNS; i++) {
        if (i >= HOME_UBYTE(EDITED_RECORD->song.pattern_count)) {
            SetPalette(&home->patternSprites[HOME_PATTERN_THUMBNAILS + i], HOME_PALETTE_UNUSED);
            SetPalette(&home->bars[i], HOME_PALETTE_UNUSED);
        } else {
            SetPalette(&home->patternSprites[HOME_PATTERN_THUMBNAILS + i], 0);
            SetPalette(&home->bars[i], 0);
        }
    }
    PlaySoundEffect(&home->effectSound, HOME_SOUND_DELETE);
}
