/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadByteValue main_020a6338_usa_m2c
#define Strlen_020a6724 main_020a6724_usa_m2c
#define InitStaticObjectsWithAtExit main_020a78f4_usa_m2c
#define ReadU16Value main_020a6360_usa_m2c
#define ConvertGlobalFloatToDouble main_020a7b3c_usa_m2c
#define IsWhitespace main_020a67e0_usa_m2c
#define OSi_ThreadInfo target_021d4680
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define Crc8UpdateTable target_020a6200
#define MATHi_CRC16UpdateRev target_020a627c
#define RuntimeFloatToDouble target_020b37dc
#define OS_TryLockMutex target_02093d00
#define RegisterAtExit target_020b6888
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 OS_LockMutex();
 OS_UnlockMutex();
 Crc8UpdateTable();
 MATHi_CRC16UpdateRev();
 RuntimeFloatToDouble();
extern M2C_UNK OSi_ThreadInfo;
extern M2C_UNK target_021dddc8;
extern s32 target_020c8108;
extern s32 target_021ddd80;
extern s32 target_021ddda4;
s32 OS_TryLockMutex();
s32 RegisterAtExit();

u8 ReadByteValue(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2) {
    u8 sp0;

    sp0 = 0;
    Crc8UpdateTable(arg0, &sp0, arg1, arg2);
    return sp0;
}

s32 Strlen_020a6724(s8 *arg0) {
    s32 var_r2;

    var_r2 = 0;
    if (*arg0 != 0) {
        do {
            var_r2 += 1;
        } while (*(arg0 + var_r2) != 0);
    }
    return var_r2;
}

s32 InitStaticObjectsWithAtExit(M2C_UNK arg0) {
    s32 temp_r0;
    s32 temp_r4;

    if (OS_TryLockMutex(&target_021dddc8) == 0) {
        target_021ddd80 = M2C_FIELD(M2C_FIELD(&OSi_ThreadInfo, void **, 4), s32 *, 0x6C);
        target_021ddda4 = 1;
    } else if (target_021ddd80 == M2C_FIELD(M2C_FIELD(&OSi_ThreadInfo, void **, 4), s32 *, 0x6C)) {
        target_021ddda4 += 1;
    } else {
        OS_LockMutex(&target_021dddc8);
        target_021ddd80 = M2C_FIELD(M2C_FIELD(&OSi_ThreadInfo, void **, 4), s32 *, 0x6C);
        target_021ddda4 = 1;
    }
    temp_r4 = RegisterAtExit(arg0);
    temp_r0 = target_021ddda4 - 1;
    target_021ddda4 = temp_r0;
    if (temp_r0 == 0) {
        OS_UnlockMutex(&target_021dddc8);
    }
    return temp_r4;
}

u16 ReadU16Value(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2) {
    u16 sp0;

    sp0 = 0;
    MATHi_CRC16UpdateRev(arg0, &sp0, arg1, arg2);
    return sp0;
}

void ConvertGlobalFloatToDouble(void) {
    RuntimeFloatToDouble(target_020c8108);
}

s32 IsWhitespace(s8 arg0) {
    s32 var_r0;
    u32 temp_r3;

    temp_r3 = arg0 - 9;
    var_r0 = 0;
    if (temp_r3 > 0x17U) {
        return 0;
    }
    if (0x80001F & (1 << temp_r3)) {
        var_r0 = 1;
    }
    return var_r0;
}

