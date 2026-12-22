#include "wwdiy/system.h"
#include "wwdiy/decls/main_lib_nitro.h"
extern "C" {
void NNS_SndMain();
}

/* The sound system's frame (RunSceneLoop calls it): runs the sound
 * update, moves the music volume 4 steps down while fading out and up
 * otherwise, between minVolume and 127, and applies it to the music
 * handle. */
extern "C" void UpdateSoundVolumeFade(SoundSystem *sound) {
  NNS_SndMain();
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
