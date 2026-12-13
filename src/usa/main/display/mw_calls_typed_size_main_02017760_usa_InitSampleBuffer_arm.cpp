/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicSampling main_02017760_usa_InitSampleBuffer
#define SetMicAmpSetting target_02017858
#define FreeSampleBuffer target_02017828
#define AllocWithFlags target_02002730
#define DC_FlushRange target_02093e28
/* NAMES END */

/* The start of CMic, the microphone (see FlushAndStartDmaTransfer). */
struct Mic {
  const void *vtable;
  void *buffer;          /* 0x04 the sample ring buffer (heap) */
  unsigned bufferSize;   /* 0x08 bytes */
  int amp;               /* 0x0C passed to 0x0209bc68 when it changes */
  /* 0x10 NitroSDK MICAutoParam, passed to MIC_StartAutoSampling */
  int type;              /* 0x10 MICSamplingType */
  void *samples;         /* 0x14 */
  unsigned samplesSize;  /* 0x18 */
  unsigned rate;         /* 0x1C ARM7 cycles per sample */
  int loop;              /* 0x20 */
  void *fullCallback;    /* 0x24 */
  void *fullArgument;    /* 0x28 */
};
extern "C" {
void FreeSampleBuffer(Mic *);
void *AllocWithFlags(unsigned, int);
void DC_FlushRange(void *, unsigned);
void SetMicAmpSetting(Mic *, void *amp);
}

/* MICSamplingType values with one byte per sample (MIC_SAMPLING_TYPE_8BIT,
 * _SIGNED_8BIT); the others take two. */
#define MIC_TYPE_8BIT 0
#define MIC_TYPE_SIGNED_8BIT 2
/* The ARM7 clock (33.513982 MHz): MICAutoParam.rate is in its cycles. */
#define ARM7_CLOCK_HZ 0x1ff61fe

/* Sets up a microphone sampler: frees the old buffer, allocates a looping
 * ring buffer for `durationMs` + 16 ms of samples at `rateHz` (rounded up
 * to 32 bytes, flushed from the cache), applies `amp` (storing !amp first
 * so that SetMicAmpSetting always passes it on) and fills in the
 * MICAutoParam. Sampling starts with FlushAndStartDmaTransfer. */
extern "C" void InitMicSampling(Mic *mic, unsigned rateHz, unsigned durationMs,
                                 unsigned type, void *amp) {
  FreeSampleBuffer(mic);
  unsigned bytes;
  switch (type) {
  case MIC_TYPE_8BIT:
  case MIC_TYPE_SIGNED_8BIT:
    bytes = 1;
    break;
  default:
    bytes = 2;
    break;
  }
  unsigned size = (((durationMs + 16) * (bytes * rateHz) / 1000) + 31) & ~31;
  mic->buffer = AllocWithFlags(size, 1);
  mic->bufferSize = size;
  DC_FlushRange(mic->buffer, size);
  mic->amp = amp == 0;
  SetMicAmpSetting(mic, amp);
  mic->type = type;
  mic->samples = mic->buffer;
  mic->samplesSize = mic->bufferSize;
  mic->rate = ARM7_CLOCK_HZ / rateHz;
  mic->loop = 1;
  mic->fullCallback = 0;
  mic->fullArgument = 0;
}
