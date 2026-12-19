/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetArrangementPlaybackView ov018_021f5fec_usa_Function
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define IsArrangementHighlighting target_021f7928
#define InitTempoTiming target_020346e8
#define GetShownSongOption target_021f78e4
#define GetShownSongTempo target_021f78a0
#define UpdatePlaybackTimeDigits target_021f374c
#define GetArrangementBarY target_021f44b0
#define BuildSoundPatternBeatMasks target_021f6f18
#define NotifyArrangementPattern target_021f5ba0
#define gScreens target_020c94f4
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" {
int IsArrangementHighlighting(ArrangementScene *);
void InitTempoTiming(MusicTiming *, int);
int GetShownSongOption(ArrangementScene *);
int GetShownSongTempo(ArrangementScene *);
void UpdatePlaybackTimeDigits(ArrangementScene *);
int GetArrangementBarY(ArrangementScene *, int);
void BuildSoundPatternBeatMasks(ArrangementScene *);
void SetSpriteAnimationIndex(void *, int);
void SetControlVisibility(void *, int);
void NotifyArrangementPattern(ArrangementScene *, int);

/* Background layer settings; +0x1F4 is the sub screen's x scroll
 * (docs/microgame_editor.md). */
extern u8 gScreens[];
extern short target_021fef9c[]; /* first beat mark animation per track */
extern MusicSong *gMusicSong;
extern u8 target_021a2b75; /* probably the track copy mode */
extern int target_021a2c0c; /* track copied in that mode */
}

#define BG_SCROLL_X(settings) (*(int *)((u8 *)(settings) + 0x1f4))
#define PATTERN_PIXELS 192 /* width of one pattern on the strip */
#define BEAT_PIXELS 24
#define MARK_COLUMNS 11    /* beat mark columns on screen */
#define NOTE_INDICATOR 11  /* widgetsCE94[11 + track] */
#define TRACK_ROW_Y(track) ((track) * 20 + 70)

/* Resets the playback view of the arrangement scene: mode
 * ARRANGE_HIGHLIGHTING or ARRANGE_NORMAL, the timing (option, BPM =
 * 60 + 10 * tempo or 120 without a tempo), shownTime = timing.position,
 * the time digits and barDrawArgs (patterns 0, 0, 0, 1, 2 at x 32). Then
 * rebuilds beatMasks and shows the beat marks of the first 11 beats of
 * the 5 tracks, puts the strip's end marker widgetsCE94[6] at
 * pattern_count * 192 + 32, places the track marker widgetsCE94[10] on
 * the copied track's row, the picker track's row (gridFlags[0] and [2])
 * or at y 110, hides the note indicators and widgetsCE94[7], and resets
 * the pattern labels and numbers (beatMarks[55]-[58]). */
extern "C" void ResetArrangementPlaybackView(ArrangementScene *scene)
{
    int tempo, beat, track, bits, idx;
    MusicWidget *mark;

    if (IsArrangementHighlighting(scene) != 0) scene->mode = ARRANGE_HIGHLIGHTING; else scene->mode = ARRANGE_NORMAL;
    InitTempoTiming(&scene->timing, 0);
    scene->timing.option = GetShownSongOption(scene);
    tempo = GetShownSongTempo(scene);
    scene->timing.bpm = tempo == -1 ? 120 : MUSIC_TEMPO_BPM(tempo);
    scene->shownTime = scene->timing.position;
    UpdatePlaybackTimeDigits(scene);
    scene->barDrawArgs[0] = 0;
    scene->barDrawArgs[1] = 0;
    scene->barDrawArgs[2] = 0;
    scene->barDrawArgs[3] = 1;
    scene->barDrawArgs[4] = 2;
    scene->barDrawArgs[5] = 0x20;
    BG_SCROLL_X(gScreens) = -0x20;
    scene->beatMarkList.x = 0;
    scene->widgets[ARRANGE_PLAYHEAD].x = 9;
    scene->widgets[ARRANGE_PLAYHEAD].y = GetArrangementBarY(scene, 0);
    BuildSoundPatternBeatMasks(scene);
    for (beat = 0; beat < MARK_COLUMNS; beat++) {
        for (track = 0; track < MUSIC_TRACKS; track++) {
            idx = track * MARK_COLUMNS + beat;
            bits = scene->beatMasks[track][beat]; /* step bits of this beat */
            if (bits != 0) {
                mark = &scene->beatMarks[idx];
                SetSpriteAnimationIndex(mark->image, (short)(bits + target_021fef9c[track]));
                SetControlVisibility(mark, 1);
            } else {
                SetControlVisibility(&scene->beatMarks[idx], 0);
            }
            scene->beatMarks[idx].x = beat * BEAT_PIXELS + (scene->beatMarkX >> 12);
            scene->beatMarks[idx].y = TRACK_ROW_Y(track);
        }
    }
    scene->widgetsCE94[6].x = (u8)gMusicSong->pattern_count * PATTERN_PIXELS + 0x20;
    scene->widgetsCE94[8].x = 0x20;
    scene->widgetsCE94[8].y = 0x33;
    scene->widgetsCE94[8].priority = 2;
    scene->widgetsCE94[9].x = 0x20;
    scene->widgetsCE94[9].y = 0x33;
    scene->widgetsCE94[9].priority = 2;
    scene->widgetsCE94[10].x = 0x1f;
    if (target_021a2b75 != 0)
        scene->widgetsCE94[10].y = TRACK_ROW_Y(target_021a2c0c);
    else if (scene->gridFlags[0] == 0 || scene->gridFlags[2] == 0)
        scene->widgetsCE94[10].y = 0x6e;
    else
        scene->widgetsCE94[10].y = TRACK_ROW_Y(scene->pickerTrack);
    for (track = 0; track < MUSIC_TRACKS; track++)
        SetControlVisibility(&scene->widgetsCE94[track + NOTE_INDICATOR], 0);
    SetControlVisibility(&scene->widgetsCE94[7], 0);
    scene->beatMarks[55].x = 0x20;
    scene->beatMarks[57].x = 0x22;
    SetSpriteAnimationIndex(scene->beatMarks[57].image, 0xb2);
    scene->beatMarks[55].priority = 1;
    scene->beatMarks[57].priority = 1;
    scene->beatMarks[56].x = 0xe0;
    scene->beatMarks[58].x = 0xe2;
    SetSpriteAnimationIndex(scene->beatMarks[58].image, 0xb4);
    scene->beatMarks[56].priority = 1;
    scene->beatMarks[58].priority = 1;
    NotifyArrangementPattern(scene, 0);
}
