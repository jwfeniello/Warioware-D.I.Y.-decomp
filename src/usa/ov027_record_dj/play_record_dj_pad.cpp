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
