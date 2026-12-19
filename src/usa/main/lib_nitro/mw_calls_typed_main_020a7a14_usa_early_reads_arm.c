/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitProgram main_020a7a14_usa_early_reads
#define OSi_ThreadInfo target_021d4680
#define fflush target_020a8524
#define ExitProgram_bss_021ddc80 target_021ddc80
#define OS_TryLockMutex target_02093d00
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define CallDebugBreakSemihost target_020b687c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define NULL 0

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK * fflush(M2C_UNK *);
extern M2C_UNK target_021ddc70;
extern M2C_UNK target_021dddc8;
extern u16 OSi_ThreadInfo;
extern u32 ExitProgram_bss_021ddc80[];
extern u32 target_021ddd80[];
extern u32 target_021ddda4[];
s32 OS_TryLockMutex(void *);
void OS_LockMutex(void *);
void OS_UnlockMutex(void *);
void CallDebugBreakSemihost(void);

void ExitProgram(void) {
    s32 temp_r1;
    u32 temp_r1_2;

    if (OS_TryLockMutex(&target_021dddc8) == 0) {
        *target_021ddd80 = VOL_FIELD(VOL_FIELD(&OSi_ThreadInfo, void **, 4), u32 *, 0x6C);
        *target_021ddda4 = 1;
    } else if (*target_021ddd80 == VOL_FIELD(VOL_FIELD(&OSi_ThreadInfo, void **, 4), u32 *, 0x6C)) {
        *target_021ddda4 += 1;
    } else {
        OS_LockMutex(&target_021dddc8);
        *target_021ddd80 = VOL_FIELD(VOL_FIELD(&OSi_ThreadInfo, void **, 4), u32 *, 0x6C);
        *target_021ddda4 = 1;
    }
    if ((s32) VOL_FIELD(&target_021ddc70, s32 *, 8) > 0) {
        do {
            temp_r1 = VOL_FIELD(&target_021ddc70, s32 *, 8) - 1;
            M2C_UNK (*cb)() = (M2C_UNK (*)())((u32 *)ExitProgram_bss_021ddc80)[temp_r1];
            VOL_FIELD(&target_021ddc70, s32 *, 8) = temp_r1;
            cb();
        } while ((s32) VOL_FIELD(&target_021ddc70, s32 *, 8) > 0);
    }
    temp_r1_2 = *target_021ddda4 - 1;
    *target_021ddda4 = temp_r1_2;
    if (temp_r1_2 == 0) {
        OS_UnlockMutex(&target_021dddc8);
    }
    if (VOL_FIELD(&target_021ddc70, M2C_UNK (**)(), 0) != NULL) {
        VOL_FIELD(&target_021ddc70, M2C_UNK (**)(), 0)();
        VOL_FIELD(&target_021ddc70, M2C_UNK (**)(), 0) = NULL;
    }
    fflush(NULL);
    CallDebugBreakSemihost();
}
