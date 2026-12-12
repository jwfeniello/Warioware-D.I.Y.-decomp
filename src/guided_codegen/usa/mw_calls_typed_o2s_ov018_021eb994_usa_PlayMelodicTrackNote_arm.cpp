/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMelodicTrackNote ov018_021eb994_usa_PlayMelodicTrackNote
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
/* Volume levels (0, 32, 64, 96, 127), pan offsets (-64 .. +64) and a
 * per-key-slot value used to pick the key animation. */
extern const u8 target_021fb128[], target_021fb13c[];
extern const signed char target_021fb120[];
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, unsigned short),
    SetSpriteAnimationIndex(u8 *, short);
}
extern "C" int _s32_div_f(int, int);

/* One 0x170-byte keyboard key object per note slot, from editor +0x1d034. */
struct W {
  u8 head[200], image[168];
};

#define EDIT_PATTERN (gMusicEditSong->patterns[gMusicEditPatternIndex])
/* Sound handle of each track, 8 bytes apart from editor +0x2348c. */
#define TRACK_HANDLE(track) (editor + 0x2348c + (track) * 8)

/* Plays note slot `note` of melodic `track` with the track's instrument
 * from the pattern being edited: sequence archive instrument / 8, entry
 * (instrument % 8) * 25 + note. With `solo` it plays at full volume and
 * centre pan, otherwise with the pattern's volume (halved when editor
 * +0x26c2 is 3) and pan. The tempo ratio is BPM / 120 in 8.8 fixed point
 * (tempo index 6 = 120 BPM when target_020c0b60 is -1). With `animate`
 * the key for the note is animated. */
extern "C" void PlayMelodicTrackNote(u8 *editor, int seq,
                                                        int track, int note,
                                                        u8 animate, u8 solo) {
  int inst = (u8)EDIT_PATTERN.instrument[track];
  NNS_SndArcPlayerStartSeqArcEx(TRACK_HANDLE(track), seq, -1, -1, inst / 8,
                  (inst % 8) * 25 + note);
  if (solo) {
    NNS_SndPlayerSetVolume(TRACK_HANDLE(track), 127);
    SndPlayerSetTrackPan(TRACK_HANDLE(track), 65535, 0);
  } else {
    int level = (u8)EDIT_PATTERN.volume[track];
    int vol = *(short *)(editor + 0x26c2) == 3 ? (unsigned)target_021fb128[level] >> 1
                                               : target_021fb128[level];
    NNS_SndPlayerSetVolume(TRACK_HANDLE(track), vol);
    SndPlayerSetTrackPan(TRACK_HANDLE(track), 65535,
                    target_021fb120[(u8)EDIT_PATTERN.pan[track]]);
  }
  int tempo = target_020c0b60;
  if (tempo == -1)
    tempo = 6;
  NNS_SndPlayerSetTempoRatio(TRACK_HANDLE(track),
                  _s32_div_f((tempo * 10 + 60) << 8, 120));
  if (animate)
    SetSpriteAnimationIndex(((W *)(editor + 0x1d034))[note].image,
                    target_021fb13c[note] * 2 + 249);
}
