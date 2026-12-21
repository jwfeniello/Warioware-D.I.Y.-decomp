typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
#include "wwdiy/music_editor.h"

extern s32 GetShownSongOption(ArrangementScene *);
extern u64 _s32_div_f(s32, s32);
extern u8 GetShownSongTempo(ArrangementScene *);
extern void SetSpriteAnimationIndex(u8 *, s16);
extern void SetControlVisibility(MusicWidget *, s32);
extern void MoveDisplayObjectTo(MusicWidget *, s16, s32, u16, u8);
extern void RefreshArrangementBarImages(ArrangementScene *);
extern void UpdateTempoIndexDigits(ArrangementScene *);
extern void UpdatePlaybackTimeDigits(ArrangementScene *);
extern void UpdateSongLengthTimeDigits(ArrangementScene *);
extern void UpdateSoundPatternHighlights(ArrangementScene *);
extern void BuildSoundPatternBeatMasks(ArrangementScene *);
void  SetEntryAnimation(MusicWidget *, s32, s32);

#define ANIM_OPTION_OFF 0xA6 /* songSettings[1] */
#define ANIM_OPTION_ON 0xA8
/* Tempo slider knob x: 0xAB + 36 * tempo / 6 for tempo 0-6, then
 * 0xCF + 36 * (tempo - 6) / 12. */
#define KNOB_LEFT 0xAB
#define KNOB_MIDDLE 0xCF

/* Refreshes the arrangement view after the song changed (undo, redo):
 * beat masks, bar images, song length digits and pattern highlights. If
 * `optionChanged`, shows widgetsCE94[8] or [9] and the option sprite for
 * the song option, slides widgetsCE94[5] to y -21 (option 0) or 11, and
 * stores the option in timing.option. If `tempoChanged`, places the tempo
 * slider knob songSettings[5], sets the tempo sprite widgetsCE94[4],
 * refreshes the time and tempo digits and stores the BPM in timing.bpm. */
void RefreshSoundPatternView_021f4af8(ArrangementScene *scene, s32 optionChanged, s32 tempoChanged) {
    u8 outgoing_0;
    s32 bpm;
    u8 tempo;
    s32 knobX;
    u8 tempo_2;

    BuildSoundPatternBeatMasks(scene);
    RefreshArrangementBarImages(scene);
    UpdateSongLengthTimeDigits(scene);
    UpdateSoundPatternHighlights(scene);
    if (optionChanged != 0) {
        if (GetShownSongOption(scene) == 0) {
            SetControlVisibility(&scene->widgetsCE94[8], 1);
            SetControlVisibility(&scene->widgetsCE94[9], 0);
            SetSpriteAnimationIndex(scene->songSettings[1].image, ANIM_OPTION_OFF);
            outgoing_0 = 4;
            MoveDisplayObjectTo(&scene->widgetsCE94[5], 0xa2, -0x15, 8, outgoing_0);
        } else {
            SetControlVisibility(&scene->widgetsCE94[8], 0);
            SetControlVisibility(&scene->widgetsCE94[9], 1);
            SetSpriteAnimationIndex(scene->songSettings[1].image, ANIM_OPTION_ON);
            outgoing_0 = 4;
            MoveDisplayObjectTo(&scene->widgetsCE94[5], 0xa2, 0xb, 8, outgoing_0);
        }
        scene->timing.option = GetShownSongOption(scene);
    }
    if (tempoChanged != 0) {
        tempo = GetShownSongTempo(scene);
        if (tempo == 0) {
            knobX = KNOB_LEFT;
        } else if ((u32) tempo < MUSIC_TEMPO_DEFAULT) {
            knobX = (s32) _s32_div_f(tempo * 36, 6) + KNOB_LEFT;
        } else {
            knobX = (s32) _s32_div_f((tempo - MUSIC_TEMPO_DEFAULT) * 36, 12) + KNOB_MIDDLE;
        }
        scene->songSettings[5].x = knobX;
        SetEntryAnimation(&scene->widgetsCE94[4], 0, (s32) tempo);
        UpdateSongLengthTimeDigits(scene);
        UpdatePlaybackTimeDigits(scene);
        UpdateTempoIndexDigits(scene);
        tempo_2 = GetShownSongTempo(scene);
        if (tempo_2 == -1U) {
            bpm = 120;
        } else {
            bpm = MUSIC_TEMPO_BPM(tempo_2);
        }
        scene->timing.bpm = bpm;
    }
}
