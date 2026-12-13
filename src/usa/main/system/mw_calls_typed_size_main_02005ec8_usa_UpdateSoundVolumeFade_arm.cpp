/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundVolumeFade main_02005ec8_usa_UpdateSoundVolumeFade
#define ProcessSoundUpdateLocked target_0208bf3c
#define NNS_SndPlayerSetVolume target_0208c368
/* NAMES END */
#include "wwdiy/system.h"
extern "C" {
void ProcessSoundUpdateLocked(), NNS_SndPlayerSetVolume(void *, int);
}

/* The sound system's frame (RunSceneLoop calls it): runs the sound
 * update, moves the music volume 4 steps down while fading out and up
 * otherwise, between minVolume and 127, and applies it to the music
 * handle. */
extern "C" void UpdateSoundVolumeFade(SoundSystem *sound) {
  ProcessSoundUpdateLocked();
  if (sound->fadingOut)
    sound->volume -= SOUND_FADE_STEP;
  else
    sound->volume += SOUND_FADE_STEP;
  if (sound->volume < sound->minVolume)
    sound->volume = sound->minVolume;
  if (sound->volume > SOUND_MAX_VOLUME)
    sound->volume = SOUND_MAX_VOLUME;
  NNS_SndPlayerSetVolume(sound->musicHandle, sound->volume);
}
