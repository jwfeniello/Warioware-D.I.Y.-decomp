/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Http_Resolve ov030_0221155c_usa_m2c
#define CPS_Resolve target_0207fa58
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CPS_Resolve();
 OS_LockMutex();
 OS_UnlockMutex();
extern s8 *target_02252768;

void ov030_02213794_usa_m2c(s32 arg0) {
    OS_LockMutex(target_02252768 + 0x11DC);
    M2C_FIELD(target_02252768, s32 *, 0x1000) = arg0;
    OS_UnlockMutex(target_02252768 + 0x11DC);
}

void DWCi_Http_Resolve(void *arg0) {
    CPS_Resolve(M2C_FIELD(arg0, s32 *, 0x1124));
}

