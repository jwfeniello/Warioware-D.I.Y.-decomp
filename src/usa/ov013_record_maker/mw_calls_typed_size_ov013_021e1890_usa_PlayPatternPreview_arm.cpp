/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayRecordDrumNote ov013_021e1890_usa_PlayPatternPreview
#define NNS_SndPlayerSetTrackPan target_0208c3d0
#define gRecordVolumeLevels target_021e215c
#define gRecordPanLevels target_021e2164
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/record_home.h"
typedef unsigned char u8;
typedef signed char s8;
extern "C" {
extern u8 target_0219f010[];
extern RecordFile *gSaveWriteRecord;
/* Player volume of each volume index and pan of each pan index. */
extern u8 gRecordVolumeLevels[];
extern s8 gRecordPanLevels[];
void NNS_SndArcPlayerStartSeqArcEx(MusicSound *, int, int, int, int, int), NNS_SndPlayerSetVolume(MusicSound *, int),
    NNS_SndPlayerSetTrackPan(MusicSound *, int, int), NNS_SndPlayerSetTempoRatio(MusicSound *, unsigned short);
int _s32_div_f(int, int);
}

/* All tracks of a player (NNS_SndPlayerSetTrackPan's track mask). */
#define ALL_TRACKS 0xFFFF
/* The tempo ratio is 256 at 120 BPM. */
#define TEMPO_RATIO_ONE 256
/* The drum kits follow the six instrument groups. */
#define DRUM_KIT_GROUP (MUSIC_INSTRUMENTS / MUSIC_INSTRUMENT_GROUP)

/* Plays one drum of a pattern on the rhythm player: the pattern's kit
 * picks the sequence (kit * 14 + drum), with the rhythm track's volume
 * and pan and the song's tempo. Does nothing while the
 * HOME_SYSTEM_SOUND_ON byte is clear. */
extern "C" void PlayRecordDrumNote(RecordHome *home, int patternIndex,
                                                      int bank, int drum) {
  MusicPattern *pattern;
  if (!target_0219f010[HOME_SYSTEM_SOUND_ON])
    return;
  RecordFile **const record = &gSaveWriteRecord;
  pattern = &(*record)->song.patterns[patternIndex];
  NNS_SndArcPlayerStartSeqArcEx(&home->rhythmSound, bank, -1, -1, DRUM_KIT_GROUP,
                  MUSIC_DRUM_IDS * (u8)pattern->drum_kit + drum);
  NNS_SndPlayerSetVolume(&home->rhythmSound, gRecordVolumeLevels[(u8)pattern->volume[MUSIC_RHYTHM_TRACK]]);
  int pan = gRecordPanLevels[(u8)pattern->pan[MUSIC_RHYTHM_TRACK]];
  NNS_SndPlayerSetTrackPan(&home->rhythmSound, ALL_TRACKS, pan);
  int tempo = (u8)(*record)->song.tempo;
  /* The 0xFF test never holds for the unsigned read; kept as written. */
  int bpm = tempo == -1 ? RECORD_DEFAULT_BPM : MUSIC_TEMPO_BPM(tempo);
  NNS_SndPlayerSetTempoRatio(&home->rhythmSound, _s32_div_f(bpm * TEMPO_RATIO_ONE, RECORD_DEFAULT_BPM));
}
