/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecordErrorCode target_0204ffe8
#define gsifree target_0205122c
#define OS_Sleep target_020936b0
#define ClearQuad_02093bcc target_02093bcc
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 RecordErrorCode();
 gsifree();
 OS_Sleep();
 ClearQuad_02093bcc();
 OS_LockMutex();
 OS_UnlockMutex();
extern M2C_UNK target_021cca7c;
extern u32 target_020c415c;
s32 target_0207aa14();
s32 target_0207ac6c();

void main_02050198_usa_m2c(void) {
    RecordErrorCode(0, -1);
}

s32 main_020502fc_usa_m2c(M2C_UNK arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r2;

    temp_r0 = target_0207aa14(arg0, 3, 0);
    if (arg1 != 0) {
        var_r2 = temp_r0 & ~4;
    } else {
        var_r2 = temp_r0 | 4;
    }
    if (target_0207aa14(arg0, 4, var_r2) == 0) {
        return 1;
    }
    return 0;
}

void main_02050bc4_usa_m2c(s32 arg0) {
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

void main_020506bc_usa_m2c(void) {
    OS_Sleep();
}

s32 main_020501f4_usa_m2c(void) {
    return M2C_FIELD(&target_021cca7c, s32 *, 4);
}

void main_02050538_usa_m2c(void) {
    OS_UnlockMutex();
}

s32 main_020501d8_usa_m2c(M2C_UNK arg0) {
    s32 sp0;

    if (target_0207ac6c(arg0, &sp0) == 0) {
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

