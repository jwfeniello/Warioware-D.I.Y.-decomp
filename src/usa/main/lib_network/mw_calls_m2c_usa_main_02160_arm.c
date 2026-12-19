/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Util_RandSeed main_02050bc4_usa_m2c
#define gsPlatformUtil_msleep main_020506bc_usa_m2c
#define SOC_Fcntl target_0207aa14
#define RecordErrorCode target_0204ffe8
#define gsifree target_0205122c
#define OS_Sleep target_020936b0
#define ClearQuad_02093bcc target_02093bcc
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define gLastSocketError target_021cca7c
#define SOC_InetAtoN target_0207ac6c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 RecordErrorCode();
 gsifree();
 OS_Sleep();
 ClearQuad_02093bcc();
 OS_LockMutex();
 OS_UnlockMutex();
extern M2C_UNK gLastSocketError;
extern u32 target_020c415c;
s32 SOC_Fcntl();
s32 SOC_InetAtoN();

void main_02050198_usa_m2c(void) {
    RecordErrorCode(0, -1);
}

s32 main_020502fc_usa_m2c(M2C_UNK arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r2;

    temp_r0 = SOC_Fcntl(arg0, 3, 0);
    if (arg1 != 0) {
        var_r2 = temp_r0 & ~4;
    } else {
        var_r2 = temp_r0 | 4;
    }
    if (SOC_Fcntl(arg0, 4, var_r2) == 0) {
        return 1;
    }
    return 0;
}

void Util_RandSeed(s32 arg0) {
    u32 var_r1;

    if (arg0 != 0) {
        var_r1 = arg0 & ~0x80000000;
    } else {
        var_r1 = 1;
    }
    target_020c415c = var_r1;
}

void main_02050520_usa_m2c(void) {
    ClearQuad_02093bcc();
}

void gsPlatformUtil_msleep(void) {
    OS_Sleep();
}

s32 main_020501f4_usa_m2c(void) {
    return M2C_FIELD(&gLastSocketError, s32 *, 4);
}

void main_02050538_usa_m2c(void) {
    OS_UnlockMutex();
}

s32 main_020501d8_usa_m2c(M2C_UNK arg0) {
    s32 sp0;

    if (SOC_InetAtoN(arg0, &sp0) == 0) {
        return -1;
    }
    return sp0;
}

void main_0205052c_usa_m2c(void) {
    OS_LockMutex();
}

void main_020505c4_usa_m2c(void) {
    gsifree();
}

