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
s32 * target_02066524(void **, s32, s16);

void main_02066b30_usa_m2c_stackargs_sweep_sp2p4_natural(s32 arg0, s16 arg1, s32 arg2, void **arg3, void **arg4) {
    s32 *temp_r0;

    temp_r0 = target_02066524(arg4, arg0, arg1);
    if ((temp_r0 != NULL) && (arg3 != NULL)) {
        *temp_r0 = 0x6A;
    }
}

void main_02066b64_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0, void *arg1) {
    void *temp_r2;
    void *temp_r3;

    if ((arg0 != NULL) && (arg1 != NULL)) {
        if (M2C_FIELD(arg0, void **, 0x40) == NULL) {
            M2C_FIELD(arg0, void **, 0x44) = arg1;
            M2C_FIELD(arg0, void **, 0x48) = arg1;
            M2C_FIELD(arg0, void **, 0x40) = arg1;
            return;
        }
        temp_r3 = M2C_FIELD(arg0, void **, 0x48);
        temp_r2 = M2C_FIELD(arg0, void **, 0x44);
        if (temp_r2 == temp_r3) {
            M2C_FIELD(temp_r2, void **, 0xC) = arg1;
            M2C_FIELD(arg0, void **, 0x48) = arg1;
            return;
        }
        M2C_FIELD(temp_r3, void **, 0xC) = arg1;
        M2C_FIELD(arg0, void **, 0x48) = arg1;
    }
}

