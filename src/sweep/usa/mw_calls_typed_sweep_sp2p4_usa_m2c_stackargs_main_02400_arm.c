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
extern u8 target_020c4500;
extern u8 target_020c4504;
extern u8 target_020c4518;
extern u8 target_020c455c;
extern u8 target_020c4568;
s32 target_020501f4(s32);
s32 target_02050204(s32, s32 *, s32 *, s32 *);
s32 target_020505d0(void *);
void target_020574bc(void *, u8 *, u8 *);

u8 * main_0205a75c_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0) {
    void *temp_r1;

    temp_r1 = M2C_FIELD(arg0, void **, 0x160);
    if (temp_r1 == NULL) {
        return &target_020c4500;
    }
    if (M2C_FIELD(temp_r1, s32 *, 0x14) != 0) {
        return &target_020c4504;
    }
    if (M2C_FIELD(temp_r1, s32 *, 0xC) != 0) {
        return &target_020c4518;
    }
    if (M2C_FIELD(temp_r1, s32 *, 0x10) != 0) {
        return &target_020c455c;
    }
    return &target_020c4568;
}

void main_0205bfe0_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0) {
    s32 temp_r0;

    temp_r0 = target_020505d0(M2C_FIELD(arg0, void **, 0x1B0));
    M2C_FIELD(arg0, s32 *, 0x1C) = temp_r0;
    if (temp_r0 == -1) {
        M2C_FIELD(arg0, void **, 0x1B0) = NULL;
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 4;
        return;
    }
    if (temp_r0 == 0) {
        M2C_FIELD(arg0, s32 *, 0x10) = 2;
        target_020574bc(arg0, NULL, NULL);
        return;
    }
    M2C_FIELD(arg0, void **, 0x1B0) = NULL;
    M2C_FIELD(arg0, s32 *, 0x10) = 3;
    target_020574bc(arg0, NULL, NULL);
}

void main_0205c7e8_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0) {
    s32 sp4;
    s32 sp0;
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = target_02050204(M2C_FIELD(arg0, s32 *, 0x4C), &sp4, NULL, &sp0);
    if ((temp_r0 == -1) || ((temp_r0 == 1) && (sp0 != 0))) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 5;
        if (temp_r0 != -1) {
            var_r0 = 0;
        } else {
            var_r0 = target_020501f4(M2C_FIELD(arg0, s32 *, 0x4C));
        }
        M2C_FIELD(arg0, s32 *, 0x50) = var_r0;
        return;
    }
    if (temp_r0 != 1) {
        return;
    }
    if (sp4 == 0) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 8;
    target_020574bc(arg0, NULL, NULL);
}

