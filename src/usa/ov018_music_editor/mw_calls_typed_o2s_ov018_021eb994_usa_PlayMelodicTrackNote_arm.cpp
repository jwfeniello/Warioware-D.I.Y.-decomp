/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMelodicTrackNote ov018_021eb994_usa_PlayMelodicTrackNote
#define gMusicEditTempo target_020c0b60
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPan target_0208c3d0
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gKeyboardKeyShapes target_021fb13c
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex;
}
extern "C" {
extern int gMusicEditTempo; /* tempo index, or -1 for 120 BPM */
/* Volume levels (0, 32, 64, 96, 127), pan offsets (-64 .. +64) and the
 * enum KeyShape of each note slot. */
extern const u8 target_021fb128[], gKeyboardKeyShapes[];
extern const signed char target_021fb120[];
void NNS_SndArcPlayerStartSeqArcEx(MusicSound *, int, int, int, int, int), NNS_SndPlayerSetVolume(MusicSound *, int),
    NNS_SndPlayerSetTrackPan(MusicSound *, int, int), NNS_SndPlayerSetTempoRatio(MusicSound *, unsigned short),
    SetSpriteAnimationIndex(u8 *, short);
}
extern "C" int _s32_div_f(int, int);

#define EDIT_PATTERN (gMusicEditSong->patterns[gMusicEditPatternIndex])
#define TRACK_HANDLE(track) (&editor->trackSounds[track])
#define NOTES_PER_INSTRUMENT MUSIC_NOTE_SLOTS /* sequences per instrument in its archive */

/* Plays note slot `note` of melodic `track` with the track's instrument
 * from the pattern being edited: sequence archive instrument / 8, entry
 * (instrument % 8) * 25 + note. With `solo` it plays at full volume and
 * centre pan, otherwise with the pattern's volume (halved with the
 * microphone tool) and pan. The tempo ratio is BPM / 120 in 8.8 fixed
 * point (tempo index 6 = 120 BPM when gMusicEditTempo is -1). With
 * `animate` the key for the note shows its pressed animation
 * (KEY_ANIMATION + 2 * shape + 1). */
extern "C" void PlayMelodicTrackNote(NoteEditor *editor, int seq,
                                                        int track, int note,
                                                        u8 animate, u8 solo) {
  int inst = (u8)EDIT_PATTERN.instrument[track];
  NNS_SndArcPlayerStartSeqArcEx(TRACK_HANDLE(track), seq, -1, -1, inst / MUSIC_INSTRUMENT_GROUP,
                  (inst % MUSIC_INSTRUMENT_GROUP) * NOTES_PER_INSTRUMENT + note);
  if (solo) {
    NNS_SndPlayerSetVolume(TRACK_HANDLE(track), 127);
    NNS_SndPlayerSetTrackPan(TRACK_HANDLE(track), 65535, 0);
  } else {
    int level = (u8)EDIT_PATTERN.volume[track];
    int vol = editor->toolGroup.selected == NOTE_TOOL_MICROPHONE ? (unsigned)target_021fb128[level] >> 1
                                                                 : target_021fb128[level];
    NNS_SndPlayerSetVolume(TRACK_HANDLE(track), vol);
    NNS_SndPlayerSetTrackPan(TRACK_HANDLE(track), 65535,
                    target_021fb120[(u8)EDIT_PATTERN.pan[track]]);
  }
  int tempo = gMusicEditTempo;
  if (tempo == -1)
    tempo = MUSIC_TEMPO_DEFAULT;
  NNS_SndPlayerSetTempoRatio(TRACK_HANDLE(track),
                  _s32_div_f(MUSIC_TEMPO_BPM(tempo) << 8, 120));
  /* The image address is added after indexing; keys[note].image compiles
   * differently. */
  if (animate)
    SetSpriteAnimationIndex((u8 *)&editor->keys[note] + 0xC8 /* image */,
                    gKeyboardKeyShapes[note] * 2 + KEY_ANIMATION + 1);
}
