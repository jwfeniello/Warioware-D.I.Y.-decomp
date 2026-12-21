typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/music.h"

extern "C" {
/* data_ov002_021ed43c {0, 32, 64, 96, 127}: volume by index;
 * data_ov002_021ed434 {-64, -32, 0, 32, 64}: pan by index. */
extern u8 gShopVolumeByIndex[];
extern signed char gShopPanByIndex[];
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    NNS_SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, int),
    NNS_SndPlayerSetTrackPitch(u8 *, int, int);
int GetTrackPitchForPitch(int, int), GetTempoRatioForPitch(int, int);
}

#define ALL_TRACKS 0xFFFF                /* track mask of the sound calls */

/* Plays note `note` of melodic track `track` of `pattern` (MusicPattern,
 * read as bytes) on sound player `player` with handle musicSounds[track]:
 * sequence archive instrument / 8, sequence note + 25 * (instrument % 8)
 * (25 note slots per instrument), the track's volume and pan from the
 * tables, and the song's tempo (song byte 1; 120 bpm for -1) as tempo
 * ratio and pitch. */
extern "C" void PlayPreviewNote(ShopScene *scene, u8 *song, u8 *pattern, int player, int track, int note) {
  int vol;
  int pan;
  int index = (pattern + track)[MUSIC_PATTERN_INSTRUMENT_OFFSET];
  u8 *handle = scene->musicSounds[track];
  NNS_SndArcPlayerStartSeqArcEx(handle, player, -1, -1, index / MUSIC_INSTRUMENT_GROUP,
                                note + MUSIC_NOTE_SLOTS * (index % MUSIC_INSTRUMENT_GROUP));
  vol = (pattern + track)[MUSIC_PATTERN_VOLUME_OFFSET];
  pan = (pattern + track)[MUSIC_PATTERN_PAN_OFFSET];
  NNS_SndPlayerSetVolume(handle, gShopVolumeByIndex[vol]);
  NNS_SndPlayerSetTrackPan(handle, ALL_TRACKS, gShopPanByIndex[pan]);
  int tempo = song[1];
  int bpm = tempo == -1 ? 120 : 60 + 10 * tempo;
  int pitch = GetTrackPitchForPitch(bpm, 0);
  int scale = GetTempoRatioForPitch(bpm, 0);
  NNS_SndPlayerSetTempoRatio(scene->musicSounds[track], scale);
  NNS_SndPlayerSetTrackPitch(scene->musicSounds[track], ALL_TRACKS, pitch);
}
