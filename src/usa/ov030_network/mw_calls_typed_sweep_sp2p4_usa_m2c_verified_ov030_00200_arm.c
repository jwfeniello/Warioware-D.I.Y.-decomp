/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_AC_Destroy target_0220c66c
#define DWCi_WdsScan_Stop target_0220fc58
#define DWC_AC_CleanupGetWDSInfo target_0220fc74
#define OS_Sleep target_020936b0
#define ProcessWdsInfo target_0220f920
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK DWCi_WdsScan_Stop();
M2C_UNK DWC_AC_CleanupGetWDSInfo();
extern M2C_UNK target_02252850;
extern s32 OS_Sleep();
extern s32 DWC_AC_Destroy();
u32 ProcessWdsInfo();

s32 ov030_02216230_usa_m2c_verified_sweep_sp2p4_natural(void) {
    if (M2C_FIELD(&target_02252850, void **, 4) == NULL) {
        return (s32) &target_02252850;
    }
    if (M2C_FIELD(M2C_FIELD(&target_02252850, void **, 4), u16 *, 4) == 1) {
        if (M2C_FIELD(M2C_FIELD(&target_02252850, void **, 4), s32 *, 0x10) == 1) {
            DWCi_WdsScan_Stop();
            do {

            } while ((u32) (ProcessWdsInfo() - 2) > 2U);
            DWC_AC_CleanupGetWDSInfo();
        }
        M2C_FIELD(&target_02252850, void **, 4) = NULL;
        return (s32) &target_02252850;
    }
    if (DWC_AC_Destroy() == 0) {
        do {
            OS_Sleep(0xAU);
        } while (DWC_AC_Destroy() == 0);
    }
    M2C_FIELD(&target_02252850, void **, 4) = NULL;
    return (s32) &target_02252850;
}

