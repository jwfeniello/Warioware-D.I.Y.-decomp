/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayArrangementDrumPreview ov018_021f42e8_usa_tables
#define gMusicSong target_021a2c1c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define _s32_div_f target_020b3f68
#define GetShownSongTempo target_021f78a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

void SetSpriteAnimationIndex(u8 *, s32);
void SetControlVisibility(MusicWidget *, s32);
void NNS_SndPlayerSetVolume(MusicSound *, s32);
void SndPlayerSetTrackPan(MusicSound *, s32, s32);
void NNS_SndPlayerSetTempoRatio(MusicSound *, u16);
void NNS_SndArcPlayerStartSeqArcEx(MusicSound *, s32, s32, s32, s32, s32);
extern u8 target_0219f010[];
extern s8 target_021fef78[]; /* pan for each pan index */
extern u8 target_021fef80[]; /* volume for each volume index */
extern MusicSong *gMusicSong;
s16 _s32_div_f(s32, s32);
u32 GetShownSongTempo(ArrangementScene *);

#define DRUM_SEQ_ARC 6      /* sequence archive of the drum sounds */
#define ANIM_NOTE_INDICATOR 0x14E

/* Plays drum `drum` of pattern `pattern` of gMusicSong on the rhythm
 * track's sound handle (trackSounds[4]), if the byte at
 * target_0219f010 + 0xD0 is set: sequence kit * 14 + drum of the drum
 * archive, with the pattern's rhythm-track volume and pan, at a tempo
 * ratio of BPM / 120. Then shows the rhythm track's note indicator
 * (widgetsCE94[15]) with animation 0x14E. */
void PlayArrangementDrumPreview(ArrangementScene *scene, s32 pattern, s32 player, s32 drum) {
    MusicPattern *p;
    s32 bpm;
    u32 tempo;

    if (target_0219f010[0xD0] != 0) {
        p = &gMusicSong->patterns[pattern];
        NNS_SndArcPlayerStartSeqArcEx(&scene->trackSounds[MUSIC_RHYTHM_TRACK], player, -1, -1, DRUM_SEQ_ARC,
                                      ((u8)p->drum_kit * MUSIC_DRUM_IDS) + drum);
        NNS_SndPlayerSetVolume(&scene->trackSounds[MUSIC_RHYTHM_TRACK],
                               target_021fef80[(u8)p->volume[MUSIC_RHYTHM_TRACK]]);
        SndPlayerSetTrackPan(&scene->trackSounds[MUSIC_RHYTHM_TRACK], 0xFFFF,
                             target_021fef78[(u8)p->pan[MUSIC_RHYTHM_TRACK]]);
        tempo = GetShownSongTempo(scene);
        if (tempo == -1U) {
            bpm = 120;
        } else {
            bpm = (tempo * 10) + 60;
        }
        NNS_SndPlayerSetTempoRatio(&scene->trackSounds[MUSIC_RHYTHM_TRACK], (u16)_s32_div_f(bpm << 8, 120));
        SetControlVisibility(&scene->widgetsCE94[11 + MUSIC_RHYTHM_TRACK], 1);
        SetSpriteAnimationIndex(scene->widgetsCE94[11 + MUSIC_RHYTHM_TRACK].image, ANIM_NOTE_INDICATOR);
    }
}
