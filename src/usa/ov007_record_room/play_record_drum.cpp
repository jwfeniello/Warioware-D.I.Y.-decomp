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

/* Plays drum `drum` of the rhythm track of pattern `pattern` of the loaded
 * record, as PlayRecordInstrumentVoice does for a melodic track: sequence
 * archive 6, sequence drum + 14 * kit. */
extern "C" void PlayRecordDrum(RecordPlayer *scene, int pattern,
                                        int sequencePlayer, int drum) {
  u8 strength;
  u8 pan;

  MusicPattern *voice = &scene->record->song.patterns[pattern];
  strength = voice->volume[MUSIC_RHYTHM_TRACK];
  u8 level = (gRecordVolumeValues[strength] * scene->volume) >> 12;
  pan = voice->pan[MUSIC_RHYTHM_TRACK];
  if (level) {
    if (pan <= 2)
      SetEntryAnimation(&scene->speakers[0], 0, 1);
    if (pan >= 2)
      SetEntryAnimation(&scene->speakers[1], 0, 1);
  }
  if (strength)
    scene->levels[MUSIC_RHYTHM_TRACK] = strength << 12;
  if (scene->levels[MUSIC_RHYTHM_TRACK] > 16384)
    scene->levels[MUSIC_RHYTHM_TRACK] = 16384;
  if (target_0219f010[208]) {
    NNS_SndArcPlayerStartSeqArcEx(scene->drumVoice, sequencePlayer, -1, -1, 6,
                    drum + (u8)voice->drum_kit * MUSIC_DRUM_IDS);
    NNS_SndPlayerSetVolume(scene->drumVoice, level);
    NNS_SndPlayerSetTrackPan(scene->drumVoice, 65535, gRecordPanValues[pan]);
    int tempo = (u8)scene->record->song.tempo;
    /* Never true: the tempo is read unsigned. */
    tempo = tempo == -1 ? RECORD_DEFAULT_BPM : MUSIC_TEMPO_BPM(tempo);
    NNS_SndPlayerSetTempoRatio(scene->drumVoice, (unsigned short)((tempo << 8) / RECORD_DEFAULT_BPM));
  }
}
