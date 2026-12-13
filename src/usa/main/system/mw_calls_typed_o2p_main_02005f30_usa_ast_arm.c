/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMusicOnce main_02005f30_usa_ast
#define PlaySoundById target_0208e930_a2
#define NNS_SndPlayerSetVolume target_0208c368_a2
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 PlaySoundById(void *, s32);
/* A settings object; its byte at 0xD0 is probably the music option. */
extern u8 target_0219f010[];
extern void NNS_SndPlayerSetVolume(void *, s32);

#define SETTINGS_MUSIC_ON 0xD0

/* Starts the music `sequence` on the music handle, once: does nothing
 * while musicStarted is set. The sequence plays only when the byte at
 * data_0219f010 + 0xD0 is set; the volume is applied and musicStarted set
 * either way (the name PlayMusicOnce is wrong). */
void PlayMusicOnce(SoundSystem *sound, int sequence)
{
  u8 *handle;
  if (sound->musicStarted != '\0')
  {
    return;
  }
  handle = sound->musicHandle;
  if ((*((u8 *) (target_0219f010 + SETTINGS_MUSIC_ON))) != '\0')
  {
    PlaySoundById(handle, sequence);
  }
  NNS_SndPlayerSetVolume(sound->musicHandle, sound->volume);
  sound->musicStarted = '\x01';
  return;
}
