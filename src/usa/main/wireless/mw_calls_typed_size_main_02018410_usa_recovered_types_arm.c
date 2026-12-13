/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicPitchLevel main_02018410_usa_recovered_types
#define DetectPitch target_02017ba8
#define ReadMicSamples target_02017914
#define PushTrackedNote target_02017e8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef unsigned char u8;

/* The parts of the microphone object (CMic) this function uses. */
struct Mic {
  u8 pad0[0x30];
  u8 pitchDetector[0xfb8 - 0x30];   /* 0x30 DetectPitch's state */
  int pitch;                        /* 0xFB8 DetectPitch's result */
  u8 padFbc[0xfd4 - 0xfbc];
  u8 smoother[0x1030 - 0xfd4];      /* 0xFD4 see EstimateMode */
  int frames;                       /* 0x1030 */
  struct { unsigned char enabled:1; } flags; /* 0x1034 */
};

#define MIC_SAMPLE_BYTES 0x200
#define MIC_WARMUP_FRAMES 0x22     /* no pitch is read in the first 34 frames */

extern s32 ReadMicSamples();
extern void DetectPitch();
extern void PushTrackedNote();

/* Per-frame microphone update: while enabled, after the first 34 frames
 * reads 512 bytes of samples and detects their pitch, then pushes the
 * pitch, clamped to 0-255 (0 before that), into the smoother. */
void UpdateMicPitchLevel(struct Mic *mic)

{
  uint pitch;
  u8 samples [MIC_SAMPLE_BYTES];
  
  mic->frames = mic->frames + 1;
  if (mic->flags.enabled != 0) {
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
    PushTrackedNote(mic->smoother,pitch & 0xff);
  }
  return;
}
