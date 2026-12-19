/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayChannelPatternPreview_021f41a4 ov018_021f41a4_usa_PlayChannelPatternPreview
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define gMusicSong target_021a2c1c
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define _s32_div_f target_020b3f68
#define GetShownSongTempo target_021f78a0
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 target_0219f010[];
extern MusicSong *gMusicSong;
extern u8 target_021fef80[]; /* volume per index: 0, 32, 64, 96, 127 */
extern s8 target_021fef78[]; /* pan per index: -64, -32, 0, +32, +64 */
void NNS_SndArcPlayerStartSeqArcEx(MusicSound *, int, int, int, int, int),
    NNS_SndPlayerSetVolume(MusicSound *, int), NNS_SndPlayerSetTrackPan(MusicSound *, int, int),
    NNS_SndPlayerSetTempoRatio(MusicSound *, unsigned short);
int _s32_div_f(int, int);
int GetShownSongTempo(ArrangementScene *);
void SetControlVisibility(MusicWidget *, int), SetSpriteAnimationIndex(u8 *, int);
}

#define NOTES_PER_INSTRUMENT 25 /* sequences per instrument: one per note slot */
#define ANIM_NOTE_INDICATOR 334

/* Plays note slot `note` of melodic track `track` of pattern `patternIndex`
 * on the track's sound handle (trackSounds[track]) with the pattern's
 * instrument (sequence archive instrument / 8, sequence
 * (instrument % 8) * 25 + note), volume and pan for that track and a tempo
 * ratio of BPM / 120, then shows the track's note indicator
 * widgetsCE94[11 + track] with animation 334. Does nothing while the byte
 * at target_0219f010 + 0xD0 is 0. `player` is passed through to
 * NNS_SndArcPlayerStartSeqArcEx (callers use track + 11). */
extern "C" void PlayChannelPatternPreview_021f41a4(ArrangementScene *scene, int patternIndex,
                                                   int player,
                                                   int track,
                                                   int note) {
  MusicPattern *pattern;
  if (!target_0219f010[0xd0])
    return;
  pattern = &gMusicSong->patterns[patternIndex];
  MusicSound *handle = &scene->trackSounds[track];
  /* The (u8) casts match retail, which reads these bytes unsigned. */
  int instrument = (u8)pattern->instrument[track];
  NNS_SndArcPlayerStartSeqArcEx(handle, player, -1, -1, instrument / MUSIC_INSTRUMENT_GROUP,
                                (instrument % MUSIC_INSTRUMENT_GROUP) * NOTES_PER_INSTRUMENT + note);
  NNS_SndPlayerSetVolume(handle, target_021fef80[(u8)pattern->volume[track]]);
  int pan = target_021fef78[(u8)pattern->pan[track]];
  NNS_SndPlayerSetTrackPan(handle, 65535, pan);
  int tempo = GetShownSongTempo(scene);
  int bpm = tempo == -1 ? 120 : MUSIC_TEMPO_BPM(tempo);
  NNS_SndPlayerSetTempoRatio(handle, _s32_div_f(bpm * 256, 120));
  MusicWidget *widget = &scene->widgetsCE94[track + 11];
  SetControlVisibility(widget, 1);
  SetSpriteAnimationIndex(widget->image, ANIM_NOTE_INDICATOR);
}
