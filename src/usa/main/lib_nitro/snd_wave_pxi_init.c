#include "wwdiy/nitro_libs.h"

extern void DC_StoreRange(void *start, u32 size);
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
extern void PXI_InitFifo(void);

typedef struct SndWaveArc {
    u8 unused00[0x3C];
    void *waves[1];                /* 0x3C waves[waveCount] */
} SndWaveArc;

/* Records where a wave of an archive is in memory, and lets the ARM7 see it. */
void SND_SetWaveDataAddress(SndWaveArc *waveArc, int waveNo, void *address) {
    SNDi_LockMutex();
    waveArc->waves[waveNo] = address;
    DC_StoreRange(&waveArc->waves[waveNo], sizeof(void *));
    SNDi_UnlockMutex();
}

/* Opens the line between the two CPUs. */
void PXI_Init(void) {
    PXI_InitFifo();
}
