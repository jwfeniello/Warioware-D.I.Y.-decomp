/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopMicSampling main_020178dc_usa_local
#define MIC_StopAutoSampling target_0209b2a4
#define ReturnZero_02093934 target_02093934
/* NAMES END */
typedef unsigned int u32;

/* The start of CMic, the microphone (see FlushAndStartDmaTransfer). */
typedef struct Mic {
    const void *vtable;
    void *buffer;                  /* 0x04 the sample ring buffer (heap) */
    u32 bufferSize;                /* 0x08 bytes */
    int amp;                       /* 0x0C passed to 0x0209bc68 when it changes */
    unsigned char autoParam[0x2C - 0x10]; /* 0x10 NitroSDK MICAutoParam */
    unsigned char sampling : 1;    /* 0x2C auto sampling started */
} Mic;

int MIC_StopAutoSampling(void);
int ReturnZero_02093934(void);

/* Stops the microphone's auto sampling if this sampler started it
 * (FreeSampleBuffer calls it first). */
void StopMicSampling(Mic *mic) {
    if (!mic->sampling) {
        return;
    }
    if (ReturnZero_02093934() == 0) {
        MIC_StopAutoSampling();
    }
    mic->sampling = 0;
}
