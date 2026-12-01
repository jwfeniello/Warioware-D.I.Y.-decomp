/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK target_02002878();
M2C_UNK target_0201d754();
M2C_UNK target_02026318();
M2C_UNK target_02087f34();
extern s32 target_021a2b9c;
extern s32 target_021a2bb0;
extern s32 target_021deb3c();
extern s32 target_021ded54();
extern s32 target_021dfb78();
extern void *target_021a2b90;
extern void *target_021a2bb8;
s32 target_02002730();
s32 target_02087e84();
void * target_02002840();

void ov005_021dfba8_usa_m2c_abi_sweep_sp2p4_natural(void **arg0, void *arg1) {
    void *temp_r4;

    temp_r4 = *arg0;
    if (temp_r4 == arg1) {
        return;
    }
    if (temp_r4 != NULL) {
        target_021dfb78(temp_r4);
        target_02002878(temp_r4);
    }
    *arg0 = arg1;
}

void ov005_021e09f0_usa_m2c_abi_sweep_sp2p4_natural(void) {
    s32 temp_r0;
    s32 temp_r0_2;
    void *var_r0;

    target_021deb3c();
    target_0201d754();
    target_02026318();
    if (target_021a2b90 == NULL) {
        var_r0 = target_02002840(0x15DCC);
        if (var_r0 != NULL) {
            var_r0 = target_021ded54();
        }
        target_021a2b90 = var_r0;
    }
    if (target_021a2bb8 == NULL) {
        target_021a2bb8 = target_02002840(0x600);
    }
    if (target_021a2bb0 == 0) {
        temp_r0 = target_02002730(0x4B000, 0);
        target_021a2bb0 = temp_r0;
        temp_r0_2 = target_02087e84(temp_r0, 0x4B000, 0);
        target_021a2b9c = temp_r0_2;
        target_02087f34(temp_r0_2, 1);
    }
    target_021deb3c();
}

