/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayRecordNote ov007_021e28b0_usa_PlayRecordInstrumentVoice
#define SetEntryAnimation target_02011960
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
/* NAMES END */
#include "wwdiy/record_player.h"
typedef unsigned char u8;
extern "C" {
/* data_0219f010[208]: playback is skipped while it is 0; probably the
 * sound output switch. */
extern u8 target_0219f010[];
extern u8 gRecordVolumeValues[];
extern signed char gRecordPanValues[];
void SetEntryAnimation(void *, int, int),
    NNS_SndArcPlayerStartSeqArcEx(void *, int, int, int, int, int), NNS_SndPlayerSetVolume(void *, int),
    NNS_SndPlayerSetTrackPan(void *, int, int), NNS_SndPlayerSetTempoRatio(void *, int);
}

/* Plays a note of melodic track `track` of pattern `pattern` of the loaded
 * record: on sequence player `player` (11 + track), with the track's
 * instrument (sequence archive instrument / 8, sequence note +
 * 25 * (instrument % 8)), volume (scaled by the screen's volume), pan and
 * the record's tempo. It lights the speaker on the pan's side and raises the
 * track's level meter. */
extern "C" void PlayRecordNote(RecordPlayer *scene, int pattern,
                                          int sequencePlayer, int track,
                                          int note) {
  u8 strength;
  u8 pan;

  MusicPattern *voice = &scene->record->song.patterns[pattern];
  strength = voice->volume[track];
  u8 level = (gRecordVolumeValues[strength] * scene->volume) >> 12;
  pan = voice->pan[track];
  if (level) {
    if (pan <= 2)
      SetEntryAnimation(&scene->speakers[0], 0, 1);
    if (pan >= 2)
      SetEntryAnimation(&scene->speakers[1], 0, 1);
  }
  if (strength)
    scene->levels[track] = strength << 12;
  if (scene->levels[track] > 16384)
    scene->levels[track] = 16384;
  if (target_0219f010[208]) {
    int instrument = (u8)voice->instrument[track];
    NNS_SndArcPlayerStartSeqArcEx(scene->voices[track], sequencePlayer, -1, -1,
                    instrument / MUSIC_INSTRUMENT_GROUP,
                    note + (instrument % MUSIC_INSTRUMENT_GROUP) * MUSIC_NOTE_SLOTS);
    NNS_SndPlayerSetVolume(scene->voices[track], level);
    NNS_SndPlayerSetTrackPan(scene->voices[track], 65535, gRecordPanValues[pan]);
    int tempo;
    tempo = (u8)scene->record->song.tempo;
    /* Never true: the tempo is read unsigned. */
    tempo = tempo == -1 ? RECORD_DEFAULT_BPM : MUSIC_TEMPO_BPM(tempo);
    NNS_SndPlayerSetTempoRatio(scene->voices[track],
                    (unsigned short)((tempo << 8) / RECORD_DEFAULT_BPM));
  }
}
