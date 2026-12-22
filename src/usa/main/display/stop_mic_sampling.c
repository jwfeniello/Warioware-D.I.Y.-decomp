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
#include "wwdiy/decls/main_lib_nitro.h"

/* Stops the microphone's auto sampling if this sampler started it
 * (FreeMicSampling calls it first). */
void StopMicSampling(Mic *mic) {
    if (!mic->sampling) {
        return;
    }
    if (OS_IsRunOnEmulator() == 0) {
        MIC_StopAutoSampling();
    }
    mic->sampling = 0;
}
