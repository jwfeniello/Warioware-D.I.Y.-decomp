typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex;
}
extern "C" {
extern int gMusicEditTempo; /* tempo index, or -1 for 120 BPM */
/* Volume levels (0, 32, 64, 96, 127) and pan offsets (-64 .. +64). */
extern const u8 target_021fb128[];
extern const signed char target_021fb120[];
void NNS_SndArcPlayerStartSeqArcEx(MusicSound *, int, int, int, int, int), NNS_SndPlayerSetVolume(MusicSound *, int),
    NNS_SndPlayerSetTrackPan(MusicSound *, int, int), NNS_SndPlayerSetTempoRatio(MusicSound *, unsigned short),
    SetSpriteAnimationIndex(u8 *, short);
}
extern "C" int _s32_div_f(int, int);

#define EDIT_PATTERN (gMusicEditSong->patterns[gMusicEditPatternIndex])
#define DRUM_HANDLE (&editor->trackSounds[MUSIC_RHYTHM_TRACK])
#define DRUM_ARCHIVE 6               /* sequence archive of the drum kits */
#define DRUM_PLAYED_ANIMATION 152    /* + drum */

/* Plays drum `note` (0-13) of the edited pattern's drum kit: sequence
 * archive 6, entry kit * 14 + note. With `solo` it plays at full volume and
 * centre pan, otherwise with the rhythm track's volume and pan. The tempo
 * ratio is BPM / 120 in 8.8 fixed point (tempo index 6 = 120 BPM when
 * gMusicEditTempo is -1). With `animate` the drum's icon shows animation
 * 152 + note. */
extern "C" void PlayDrumTrackNote(NoteEditor *editor, int seq, int note,
                                                     u8 animate, u8 solo) {
  NNS_SndArcPlayerStartSeqArcEx(DRUM_HANDLE, seq, -1, -1, DRUM_ARCHIVE,
                  (u8)EDIT_PATTERN.drum_kit * MUSIC_DRUM_IDS + note);
  if (solo) {
    NNS_SndPlayerSetVolume(DRUM_HANDLE, 127);
    NNS_SndPlayerSetTrackPan(DRUM_HANDLE, 65535, 0);
  } else {
    NNS_SndPlayerSetVolume(
        DRUM_HANDLE,
        target_021fb128[(u8)EDIT_PATTERN.volume[MUSIC_RHYTHM_TRACK]]);
    NNS_SndPlayerSetTrackPan(
        DRUM_HANDLE, 65535,
        target_021fb120[(u8)EDIT_PATTERN.pan[MUSIC_RHYTHM_TRACK]]);
  }
  int tempo = gMusicEditTempo;
  if (tempo == -1)
    tempo = MUSIC_TEMPO_DEFAULT;
  NNS_SndPlayerSetTempoRatio(DRUM_HANDLE, _s32_div_f(MUSIC_TEMPO_BPM(tempo) << 8, 120));
  /* The image address is added after indexing; drumIcons[note].image
   * compiles differently. */
  if (animate)
    SetSpriteAnimationIndex((u8 *)&editor->drumIcons[note] + 0xC8 /* image */, note + DRUM_PLAYED_ANIMATION);
}
