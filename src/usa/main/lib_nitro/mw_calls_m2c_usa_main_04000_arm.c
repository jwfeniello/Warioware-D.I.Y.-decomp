/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SND_SetWaveDataAddress main_02096fe8_usa_m2c
#define TailCall_02097064 main_02097058_usa_m2c
#define DC_StoreRange target_02093e0c
#define LockMutex_021d4a04 target_02096328
#define UnlockMutex_021d4a04 target_0209633c
#define PXI_InitFifo target_02097064
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DC_StoreRange();
 LockMutex_021d4a04();
 UnlockMutex_021d4a04();
 PXI_InitFifo();

void SND_SetWaveDataAddress(s32 arg0, s32 arg1, s32 arg2) {
    LockMutex_021d4a04();
    M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x3C) = arg2;
    DC_StoreRange(arg0 + 0x3C + (arg1 * 4), 4);
    UnlockMutex_021d4a04();
}

void TailCall_02097064(void) {
    PXI_InitFifo();
}

