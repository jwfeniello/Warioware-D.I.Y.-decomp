/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SND_SetWaveDataAddress main_02096fe8_usa_m2c
#define PXI_Init main_02097058_usa_m2c
#define DC_StoreRange target_02093e0c
#define SNDi_LockMutex target_02096328
#define SNDi_UnlockMutex target_0209633c
#define PXI_InitFifo target_02097064
/* NAMES END */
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
