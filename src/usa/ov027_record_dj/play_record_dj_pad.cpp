#include "wwdiy/record_dj.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
extern int gRecordDjPadSounds[RECORD_DJ_BANKS][RECORD_DJ_PAD_COUNT];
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
