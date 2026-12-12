/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StrToLongBase10 target_020ad0a4
#define MemMove target_020a8c64
#define GetArrayElement target_0204f808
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


 target_0206ab2c();
 target_0206b064();
 MemMove();
extern M2C_UNK target_020c5a7c;
extern M2C_UNK target_020c5a88;
extern M2C_UNK target_020c5a98;
extern M2C_UNK target_020c5a9c;
extern M2C_UNK target_020c5ab0;
extern M2C_UNK target_021ccda4;
extern s32 GetArrayElement();
extern s32 target_0206abb8();
extern s32 StrToLongBase10();

void main_0206acec_usa_context(s8 *arg0) {
    s32 temp_r0;
    s32 temp_r4;
    s32 var_r1;

    target_0206ab2c((s32) arg0, (s32) &target_020c5a88);
    temp_r4 = StrToLongBase10();
    target_0206ab2c((s32) arg0, (s32) &target_020c5a7c);
    temp_r0 = target_0206abb8(3, StrToLongBase10(), 0);
    if (temp_r0 == -1) {
        return;
    }
    M2C_FIELD((void *) GetArrayElement(M2C_FIELD(&target_021ccda4, s32 **, 0x14), temp_r0), s32 *, 8) = temp_r4;
    if (temp_r4 > 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_0206b064(temp_r0, var_r1, 0, 0, 0);
}

void main_0206b9cc_usa_context(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r1;
    u32 temp_r0;

    var_r1 = arg1;
    if (var_r1 == -1) {
        var_r1 = M2C_FIELD(arg0, s32 *, 8) - arg2;
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0) + var_r1;
    MemMove(temp_r0, temp_r0 + arg2, (M2C_FIELD(arg0, s32 *, 8) - var_r1) - arg2);
    M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) - arg2);
}

void main_0206ae5c_usa_context(s8 *arg0) {
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 temp_r6;

    target_0206ab2c((s32) arg0, (s32) &target_020c5ab0);
    temp_r6 = StrToLongBase10();
    target_0206ab2c((s32) arg0, (s32) &target_020c5a98);
    temp_r5 = StrToLongBase10();
    target_0206ab2c((s32) arg0, (s32) &target_020c5a7c);
    temp_r4 = StrToLongBase10();
    target_0206ab2c((s32) arg0, (s32) &target_020c5a9c);
    temp_r4_2 = StrToLongBase10();
    temp_r0 = target_0206abb8(2, temp_r4, temp_r5);
    if (temp_r0 == -1) {
        return;
    }
    target_0206b064(temp_r0, temp_r6, temp_r4_2, 0, 0);
}

