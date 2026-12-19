/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMicSampling main_02017888_usa_local
#define OS_IsRunOnEmulator target_02093934
#define DC_FlushRange target_02093e28
#define MIi_CpuClearFast target_02095568
/* NAMES END */
typedef unsigned int u32;

/* The start of CMic, the microphone object (typeinfo 020c08f4 "4CMic",
 * vtable 020c0904: destructors 0x02017718 and 0x02017738; constructor
 * 0x020176e8): the sampling part, used by the code at 0x020176e8-
 * 0x02017a84. The pitch detector follows at 0x30 (DetectPitch) and the
 * note tracker at 0xFD4 (AdvanceSampleRingBuffer). The same layout is
 * declared in InitSampleBuffer, ReadMicSamples and
 * StopActiveChannelIfFlagged. */
typedef struct Mic {
    const void *vtable;
    void *buffer;                  /* 0x04 the sample ring buffer (heap) */
    u32 bufferSize;                /* 0x08 bytes */
    int amp;                       /* 0x0C passed to 0x0209bc68 when it changes */
    /* 0x10 NitroSDK MICAutoParam, passed to MIC_StartAutoSampling */
    int type;                      /* 0x10 MICSamplingType */
    void *samples;                 /* 0x14 = buffer */
    u32 samplesSize;               /* 0x18 = bufferSize */
    u32 rate;                      /* 0x1C ARM7 cycles per sample */
    int loop;                      /* 0x20 */
    void *fullCallback;            /* 0x24 */
    void *fullArgument;            /* 0x28 */
    unsigned char sampling : 1;    /* 0x2C auto sampling started */
} Mic;

void DC_FlushRange(void *start, u32 size);
void MIi_CpuClearFast(u32 value, void *destination, u32 size);
/* MIC_StartAutoSampling (see the renames). */
int target_0209b210(void *param);
int OS_IsRunOnEmulator(void);

/* Clears the sample buffer, flushes it from the cache and starts the
 * microphone's auto sampling into it, unless it is running already.
 * OS_IsRunOnEmulator always returns 0; the start is skipped when it
 * does not (probably a check left from development). */
void StartMicSampling(Mic *mic) {
    MIi_CpuClearFast(0, mic->buffer, mic->bufferSize);
    DC_FlushRange(mic->buffer, mic->bufferSize);
    if (mic->sampling) {
        return;
    }
    if (OS_IsRunOnEmulator() == 0) {
        target_0209b210(&mic->type);
    }
    mic->sampling = 1;
}
