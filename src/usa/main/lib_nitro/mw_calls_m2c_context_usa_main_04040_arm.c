/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FS_Init main_02098a70_usa_context
#define SendAsyncCommand main_0209900c_usa_context
#define HandleLockCommand main_0209905c_usa_context
#define FS_Init_bss_021d65f8 target_021d65f8
#define FSi_InitRom target_020990d8
#define LockAndSetup target_0209d464
#define UnlockAndTeardown target_0209d480
#define CARDi_ReadRom target_0209da1c
#define SetModeByCheck target_02098fe8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 FSi_InitRom();
 LockAndSetup();
 UnlockAndTeardown();
 CARDi_ReadRom();
extern s32 SetModeByCheck();
extern s32 FS_Init_bss_021d65f8;
extern s32 target_021d65fc;

void FS_Init(s32 arg0) {
    if (FS_Init_bss_021d65f8 != 0) {
        return;
    }
    FS_Init_bss_021d65f8 = 1;
    FSi_InitRom(arg0);
}

s32 SendAsyncCommand(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    CARDi_ReadRom(M2C_FIELD(&target_021d65fc, s32 *, 4), arg2, arg1, arg3, SetModeByCheck, arg0, 1);
    return 6;
}

s32 HandleLockCommand(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 9:
        LockAndSetup((s32) (u16) target_021d65fc);
        return 0;
    case 10:
        UnlockAndTeardown((s32) (u16) target_021d65fc);
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}

