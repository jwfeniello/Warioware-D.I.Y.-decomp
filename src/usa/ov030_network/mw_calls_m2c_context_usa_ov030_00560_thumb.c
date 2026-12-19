/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define atermset_soAlloc ov030_02226328_usa_context
#define atermset_SendFrame ov030_02226b54_usa_context
#define atermset_soFree ov030_02226358_usa_context
#define AtermApc_GetEvent ov030_022263a8_usa_context
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define SetIrqDisableBit target_02094b80
#define atermset_SendBroadcast target_02226b19
#define DisableIrq target_02094b6c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 OS_LockMutex();
 OS_UnlockMutex();
 SetIrqDisableBit();
 atermset_SendBroadcast();
extern M2C_UNK target_022541c4;
extern s32 DisableIrq();
extern s32 target_022541b4;
extern s8 target_02254130;

s32 atermset_soAlloc(s32 arg0, s32 arg1) {
    s32 temp_r4;

    if (arg1 > 0) {
        OS_LockMutex(&target_022541c4);
        temp_r4 = M2C_FIELD(&target_02254130, s32 (**)(s32), 4)(arg1);
        OS_UnlockMutex(&target_022541c4);
        return temp_r4;
    }
    return 0;
}

void atermset_SendFrame(s32 arg0, s32 *arg1, u8 *arg2, s32 arg3) {
    atermset_SendBroadcast(arg0, (s32 *) arg2, (u8 *) arg3);
}

void atermset_soFree(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg1 != 0) && (arg2 > 0)) {
        OS_LockMutex(&target_022541c4);
        M2C_FIELD(&target_02254130, M2C_UNK (**)(s32), 0xC)(arg1);
        OS_UnlockMutex(&target_022541c4);
    }
}

s32 AtermApc_GetEvent(void) {
    s32 temp_r0;
    s32 temp_r2;
    s32 var_r4;

    temp_r0 = DisableIrq();
    if (M2C_FIELD(&target_02254130, s32 *, 0x68) == M2C_FIELD(&target_02254130, s32 *, 0x6C)) {
        var_r4 = 0;
    } else {
        var_r4 = (&target_022541b4)[M2C_FIELD(&target_02254130, s32 *, 0x6C)];
        temp_r2 = M2C_FIELD(&target_02254130, s32 *, 0x6C) + 1;
        M2C_FIELD(&target_02254130, s32 *, 0x6C) = temp_r2;
        if (temp_r2 >= 4) {
            M2C_FIELD(&target_02254130, s32 *, 0x6C) = 0;
        }
    }
    SetIrqDisableBit(temp_r0);
    return var_r4;
}

