/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayRecordDjNote ov027_021e0c74_usa_PlaySceneInstrumentVoice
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

/* Plays a note of melodic track `track` of pattern `pattern` of the record
 * on sequence player `player` (11 + track), with the track's instrument
 * (sequence archive instrument / 8, sequence note + 25 * (instrument % 8)),
 * volume (scaled by the volume knob), pan, and the record's tempo and
 * pitch raised by the pitch knob. It lights the speaker on the pan's side
 * and raises the track's level meter. As ov007's PlayRecordInstrumentVoice
 * with the pitch added. */
extern "C" void PlayRecordDjNote(RecordDj *dj, int pattern,
                                         int player, int track, int note) {
  u8 strength;
  u8 pan;
  RecordFile **record = &gSaveWriteRecord;
  MusicPattern *voice = &(*record)->song.patterns[pattern];
  strength = voice->volume[track];
  u8 level = (gRecordDjVolumeValues[strength] * dj->volume) >> 12;
  pan = voice->pan[track];
  if (level) {
    if (pan <= 2)
      SetEntryAnimation(&dj->speakers[0], 0, 1);
    if (pan >= 2)
      SetEntryAnimation(&dj->speakers[1], 0, 1);
  }
  if (strength)
    dj->levels[track] = strength << 12;
  if (dj->levels[track] > 16384)
    dj->levels[track] = 16384;
  if (target_0219f010[RECORD_DJ_SYSTEM_SOUND_ON]) {
    int instrument = (u8)voice->instrument[track];
    NNS_SndArcPlayerStartSeqArcEx(dj->voices[track], player, -1, -1,
                    instrument / MUSIC_INSTRUMENT_GROUP,
                    note + (instrument % MUSIC_INSTRUMENT_GROUP) * MUSIC_NOTE_SLOTS);
    NNS_SndPlayerSetVolume(dj->voices[track], level);
    NNS_SndPlayerSetTrackPan(dj->voices[track], 65535, gRecordDjPanValues[pan]);
    int tempo;
    int pitchShift;
    int tempoRatio;
    u8 *output;
    tempo = RECORD_DJ_UBYTE((*record)->song.tempo);
    /* Never true: the tempo is read unsigned. */
    tempo = tempo == -1 ? RECORD_DEFAULT_BPM : MUSIC_TEMPO_BPM(tempo);
    pitchShift = GetTrackPitchForPitch(tempo, dj->pitch);
    tempoRatio = GetTempoRatioForPitch(tempo, dj->pitch);
    /* &dj->voices[track], computed again from the scene's address; the
     * member expression reuses the one above and compiles differently. */
    output = (u8 *)dj + RECORD_DJ_VOICES_OFFSET + track * 8;
    NNS_SndPlayerSetTempoRatio(output, tempoRatio);
    NNS_SndPlayerSetTrackPitch(output, 65535, pitchShift);
  }
}
