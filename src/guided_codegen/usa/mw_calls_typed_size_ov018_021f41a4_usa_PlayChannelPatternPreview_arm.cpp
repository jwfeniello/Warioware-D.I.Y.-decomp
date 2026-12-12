/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayChannelPatternPreview_021f41a4 ov018_021f41a4_usa_PlayChannelPatternPreview
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define gMusicSong target_021a2c1c
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define _s32_div_f target_020b3f68
#define GetCurrentSoundSelectionByte target_021f78a0
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music.h"
extern "C" {
extern u8 target_0219f010[];
extern MusicSong *gMusicSong;
extern u8 target_021fef80[]; /* volume per index: 0, 32, 64, 96, 127 */
extern s8 target_021fef78[]; /* pan per index: -64, -32, 0, +32, +64 */
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, unsigned short);
int _s32_div_f(int, int);
}

extern "C" {
int GetCurrentSoundSelectionByte(u8 *);
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, int);
}

/* Plays note slot `note` of melodic track `track` of pattern `patternIndex`
 * on the track's sound handle (editor + 0x2578, 8 bytes per track), using the
 * pattern's instrument, volume and pan for that track and a tempo ratio of
 * BPM / 120, then shows the track's note indicator widget. Does nothing while
 * the byte at target_0219f010 + 0xd0 is 0. `player` is passed through to
 * NNS_SndArcPlayerStartSeqArcEx (callers use track + 11). */
extern "C" void PlayChannelPatternPreview_021f41a4(u8 *editor, int patternIndex,
                                                   int player,
                                                   int track,
                                                   int note) {
  MusicPattern *pattern;
  if (!target_0219f010[0xd0])
    return;
  pattern = &gMusicSong->patterns[patternIndex];
  u8 *handle = editor + 0x2578 + 8 * track;
  /* The (u8) casts match retail, which reads these bytes unsigned. */
  int instrument = (u8)pattern->instrument[track];
  NNS_SndArcPlayerStartSeqArcEx(handle, player, -1, -1, instrument / 8,
                                (instrument % 8) * 25 + note);
  NNS_SndPlayerSetVolume(handle, target_021fef80[(u8)pattern->volume[track]]);
  int pan = target_021fef78[(u8)pattern->pan[track]];
  SndPlayerSetTrackPan(handle, 65535, pan);
  int tempo = GetCurrentSoundSelectionByte(editor);
  int bpm = tempo == -1 ? 120 : tempo * 10 + 60;
  NNS_SndPlayerSetTempoRatio(handle, _s32_div_f(bpm * 256, 120));
  u8 *widget = editor + 0xce94 + (track + 11) * 368;
  SetControlVisibility(widget, 1);
  SetSpriteAnimationIndex(widget + 0xc8, 334);
}
