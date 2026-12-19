/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicPitchLevel main_02018410_usa_recovered_types
#define ReadMicSamples target_02017914
#define DetectPitch target_02017ba8
#define PushTrackedNote target_02017e8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef unsigned char u8;

#include "wwdiy/mic_input.h"

#define MIC_SAMPLE_BYTES 0x200
#define MIC_WARMUP_FRAMES 0x22     /* no pitch is read in the first 34 frames */

extern s32 ReadMicSamples();
extern void DetectPitch();
extern void PushTrackedNote();

/* Per-frame microphone update: while enabled, after the first 34 frames
 * reads 512 bytes of samples and detects their pitch, then pushes the
 * pitch, clamped to 0-255 (0 before that), into the note tracker. */
void UpdateMicPitchLevel(MicInput *mic)

{
  uint pitch;
  u8 samples [MIC_SAMPLE_BYTES];
  
  mic->frames = mic->frames + 1;
  if (mic->enabled != 0) {
    pitch = 0;
    if (MIC_WARMUP_FRAMES < mic->frames) {
      ReadMicSamples(mic,(int)samples,MIC_SAMPLE_BYTES);
      DetectPitch(mic->pitchDetector,samples);
      pitch = mic->pitch;
    }
    if ((int)pitch < 0) {
      pitch = 0;
    }
    if (0xff < (int)pitch) {
      pitch = 0xff;
    }
    PushTrackedNote(&mic->tracker,pitch & 0xff);
  }
  return;
}
