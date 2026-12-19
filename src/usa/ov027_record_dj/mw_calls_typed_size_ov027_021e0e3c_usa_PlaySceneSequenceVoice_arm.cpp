/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayRecordDjDrum ov027_021e0e3c_usa_PlaySceneSequenceVoice
#define SetEntryAnimation target_02011960
#define GetTrackPitchForPitch target_020346b8
#define GetTempoRatioForPitch target_02034698
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
/* NAMES END */
#include "wwdiy/record_dj.h"
extern "C" {
extern u8 gRecordDjVolumeValues[], target_0219f010[];
extern signed char gRecordDjPanValues[];
void SetEntryAnimation(void *, int, int),
    NNS_SndArcPlayerStartSeqArcEx(void *, int, int, int, int, int), NNS_SndPlayerSetVolume(void *, int),
    NNS_SndPlayerSetTrackPan(void *, int, int), NNS_SndPlayerSetTempoRatio(void *, int),
    NNS_SndPlayerSetTrackPitch(void *, int, int);
/* GetTrackPitchForPitch(bpm, pitch) returns pitch << 6, the track pitch of `pitch`
 * semitones; GetTempoRatioForPitch(bpm, pitch) the tempo ratio (256 for
 * 120 BPM) of the BPM raised by `pitch` (GetTempoForPitch). */
int GetTrackPitchForPitch(int, int), GetTempoRatioForPitch(int, int);
}

/* Plays drum `drum` of the rhythm track of pattern `pattern` of the record
 * on sequence player `player` (15): sequence archive 6, sequence drum +
 * 14 * kit, with the track's volume (scaled by the volume knob), pan, and
 * the record's tempo and pitch raised by the pitch knob. It lights the
 * speaker on the pan's side and raises the rhythm track's level meter. */
extern "C" void PlayRecordDjDrum(RecordDj *dj, int pattern,
                                       int player, int drum) {
  u8 strength;
  u8 pan;
  RecordFile **record = &gSaveWriteRecord;
  MusicPattern *voice = &(*record)->song.patterns[pattern];
  strength = voice->volume[MUSIC_RHYTHM_TRACK];
  u8 level = (gRecordDjVolumeValues[strength] * dj->volume) >> 12;
  pan = voice->pan[MUSIC_RHYTHM_TRACK];
  if (level) {
    if (pan <= 2)
      SetEntryAnimation(&dj->speakers[0], 0, 1);
    if (pan >= 2)
      SetEntryAnimation(&dj->speakers[1], 0, 1);
  }
  if (strength)
    dj->levels[MUSIC_RHYTHM_TRACK] = strength << 12;
  if (dj->levels[MUSIC_RHYTHM_TRACK] > 16384)
    dj->levels[MUSIC_RHYTHM_TRACK] = 16384;
  if (target_0219f010[RECORD_DJ_SYSTEM_SOUND_ON]) {
    NNS_SndArcPlayerStartSeqArcEx(dj->drumVoice, player, -1, -1, RECORD_DJ_RHYTHM_ARCHIVE,
                                  drum + (u8)voice->drum_kit * MUSIC_DRUM_IDS);
    NNS_SndPlayerSetVolume(dj->drumVoice, level);
    NNS_SndPlayerSetTrackPan(dj->drumVoice, 65535, gRecordDjPanValues[pan]);
    int tempo = RECORD_DJ_UBYTE((*record)->song.tempo);
    /* Never true: the tempo is read unsigned. */
    tempo = tempo == -1 ? RECORD_DEFAULT_BPM : MUSIC_TEMPO_BPM(tempo);
    int pitchShift = GetTrackPitchForPitch(tempo, dj->pitch);
    NNS_SndPlayerSetTempoRatio(dj->drumVoice, GetTempoRatioForPitch(tempo, dj->pitch));
    NNS_SndPlayerSetTrackPitch(dj->drumVoice, 65535, pitchShift);
  }
}
