/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayInstrumentPatternPreview ov018_021de4fc_usa_PlayInstrumentPatternPreview
#define NNS_SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music.h"
extern "C" {
extern u8 target_021fb128[]; /* volume index -> volume {0, 32, 64, 96, 127} */
extern s8 target_021fb120[]; /* pan index -> pan */
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    NNS_SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, unsigned short);
int _s32_div_f(int, int);
}

#define FULL_VOLUME 127
#define ALL_TRACKS 0xFFFF /* track mask for NNS_SndPlayerSetTrackPan */

/* Plays `note` of melodic track `track` of song pattern `pattern` on
 * `player`: the sequence archive is instrument / 8, the sequence
 * (instrument % 8) * 25 + note. With fixedVolume the volume is full and
 * the pan centred; otherwise they come from the pattern's volume and pan
 * index for the track, the volume halved when `quiet`. The tempo ratio is
 * the BPM of `tempo` relative to 120 (256 = 1.0). */
extern "C" void PlayInstrumentPatternPreview(
    MusicSong *song, int pattern, int track, int tempo, int note, u8 *player, int playerNo,
    u8 fixedVolume, u8 quiet) {
  MusicPattern *data = &song->patterns[pattern];
  int instrument = (u8)data->instrument[track];
  NNS_SndArcPlayerStartSeqArcEx(player, playerNo, -1, -1, instrument / MUSIC_INSTRUMENT_GROUP,
                  (instrument % MUSIC_INSTRUMENT_GROUP) * MUSIC_NOTE_SLOTS + note);
  if (fixedVolume) {
    NNS_SndPlayerSetVolume(player, FULL_VOLUME);
    NNS_SndPlayerSetTrackPan(player, ALL_TRACKS, 0);
  } else {
    unsigned volume;
    int index = (u8)data->volume[track];
    if (quiet)
      volume = (unsigned)target_021fb128[index] >> 1;
    else
      volume = target_021fb128[index];
    NNS_SndPlayerSetVolume(player, volume);
    NNS_SndPlayerSetTrackPan(player, ALL_TRACKS, target_021fb120[(u8)data->pan[track]]);
  }
  NNS_SndPlayerSetTempoRatio(player, _s32_div_f(MUSIC_TEMPO_BPM(tempo) * 256, 120));
}
