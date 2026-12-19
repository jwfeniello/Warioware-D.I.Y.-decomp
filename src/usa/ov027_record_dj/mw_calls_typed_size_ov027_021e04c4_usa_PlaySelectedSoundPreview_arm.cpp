/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayRecordDjPad ov027_021e04c4_usa_PlaySelectedSoundPreview
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define GetTrackPitchForPitch target_020346b8
#define GetTempoRatioForPitch target_02034698
/* NAMES END */
#include "wwdiy/record_dj.h"
extern "C" {
extern int gRecordDjPadSounds[RECORD_DJ_BANKS][RECORD_DJ_PAD_COUNT];
void ShowButtonStateAndPlaySound(void *, void *, int, int, int),
    SetEntryAnimation(void *, int, int), PlaySoundEffect(void *, int),
    NNS_SndPlayerSetVolume(void *, int), NNS_SndPlayerSetTempoRatio(void *, int),
    NNS_SndPlayerSetTrackPitch(void *, int, int);
/* See PlaySceneInstrumentVoice: the track pitch and the tempo ratio of a
 * BPM raised by `pitch` semitones. */
int GetTrackPitchForPitch(int, int), GetTempoRatioForPitch(int, int);
}

/* Press handler of the four sample pads (also called by the scene update
 * for the keys): shows the pad's face played and plays the pad's sound of
 * the current bank at full volume, raised by the pitch knob like the
 * record. */
extern "C" void PlayRecordDjPad(RecordDj *dj, RecordDjSprite *pad) {
  ShowButtonStateAndPlaySound(dj, pad, 0, 1, 0);
  SetEntryAnimation(&dj->pads[pad->id + RECORD_DJ_PAD_FACE], 0,
                    dj->padBank * RECORD_DJ_BANK_ANIMATIONS + 1);
  PlaySoundEffect(dj->sound, gRecordDjPadSounds[dj->padBank][pad->id]);
  NNS_SndPlayerSetVolume(dj->sound, 127);
  int pitchShift = GetTrackPitchForPitch(RECORD_DEFAULT_BPM, dj->pitch);
  NNS_SndPlayerSetTempoRatio(dj->sound, GetTempoRatioForPitch(RECORD_DEFAULT_BPM, dj->pitch));
  NNS_SndPlayerSetTrackPitch(dj->sound, 65535, pitchShift);
}
