/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define exit_computebound main_0207febc_usa_context
#define OS_SetThreadPriority target_02093600
#define OSi_ThreadInfo target_021d4680
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 OS_SetThreadPriority();
extern M2C_UNK OSi_ThreadInfo;

void exit_computebound(u32 arg0) {
    if (arg0 >= 0x20U) {
        return;
    }
    OS_SetThreadPriority(M2C_FIELD(&OSi_ThreadInfo, s32 *, 4), (s32) arg0);
}

