/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayDrumTrackNote ov018_021ebb68_usa_PlayDrumTrackNote
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex;
}
extern "C" {
extern int target_020c0b60; /* tempo index, or -1 */
/* Volume levels (0, 32, 64, 96, 127) and pan offsets (-64 .. +64). */
extern const u8 target_021fb128[];
extern const signed char target_021fb120[];
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, unsigned short),
    SetSpriteAnimationIndex(u8 *, short);
}
extern "C" int _s32_div_f(int, int);

/* One 0x170-byte drum icon object per drum, from editor +0x1bb3c. */
struct W {
  u8 head[200], image[168];
};

#define EDIT_PATTERN (gMusicEditSong->patterns[gMusicEditPatternIndex])
/* Sound handle of the rhythm track (track 4 of the 8-byte handles at
 * editor +0x2348c). */
#define DRUM_HANDLE (editor + 0x234ac)

/* Plays drum `note` (0-13) of the edited pattern's drum kit: sequence
 * archive 6, entry kit * 14 + note. With `solo` it plays at full volume and
 * centre pan, otherwise with the rhythm track's volume and pan. The tempo
 * ratio is BPM / 120 in 8.8 fixed point (tempo index 6 = 120 BPM when
 * target_020c0b60 is -1). With `animate` the drum's icon shows animation
 * 152 + note. */
extern "C" void PlayDrumTrackNote(u8 *editor, int seq, int note,
                                                     u8 animate, u8 solo) {
  NNS_SndArcPlayerStartSeqArcEx(DRUM_HANDLE, seq, -1, -1, 6,
                  (u8)EDIT_PATTERN.drum_kit * 14 + note);
  if (solo) {
    NNS_SndPlayerSetVolume(DRUM_HANDLE, 127);
    SndPlayerSetTrackPan(DRUM_HANDLE, 65535, 0);
  } else {
    NNS_SndPlayerSetVolume(
        DRUM_HANDLE,
        target_021fb128[(u8)EDIT_PATTERN.volume[4]]);
    SndPlayerSetTrackPan(
        DRUM_HANDLE, 65535,
        target_021fb120[(u8)EDIT_PATTERN.pan[4]]);
  }
  int tempo = target_020c0b60;
  if (tempo == -1)
    tempo = 6;
  NNS_SndPlayerSetTempoRatio(DRUM_HANDLE, _s32_div_f((tempo * 10 + 60) << 8, 120));
  if (animate)
    SetSpriteAnimationIndex(((W *)(editor + 0x1bb3c))[note].image, note + 152);
}
