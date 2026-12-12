/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveHashTableEntry target_0204fdb0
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


 RemoveHashTableEntry();
s32 target_020648a0();
s32 target_020655d0();
s32 target_02066fe0();

void main_0206712c_usa_m2c(void **arg0, s32 arg1) {
    void *sp0;
    void *temp_r4;

    temp_r4 = *arg0;
    if (target_02066fe0(arg0, arg1, &sp0) == 0) {
        return;
    }
    RemoveHashTableEntry(M2C_FIELD(temp_r4, s32 *, 0x5C8), sp0);
}

s32 main_02066614_usa_m2c(void **arg0, void *arg1) {
    void *spC;
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = target_020655d0(arg0, 2, 0, &spC, 0, 0, 0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    var_r0 = target_020648a0(arg0, M2C_FIELD(arg1, s32 *, 0x10), M2C_FIELD(spC, s32 *, 0x18));
    if (var_r0 == 0) {
        M2C_FIELD(arg1, s32 *, 0) = 0x65;
        var_r0 = 0;
    }
    return var_r0;
}

void main_02067160_usa_m2c(void **arg0) {
    RemoveHashTableEntry(M2C_FIELD(*arg0, s32 *, 0x5C8));
}

