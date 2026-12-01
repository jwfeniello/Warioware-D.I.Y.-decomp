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
extern s32 target_020c0544;
extern s32 target_020c0594;
s32 target_02089b3c(void *);
s32 target_020b6384(s32 *, M2C_UNK *, M2C_UNK *, s32);
void * target_0201168c(void *, u32);
void target_02011960(void *, s32, s32);
void target_02011d3c(void **);

void main_02011cc8_usa_m2c_stackargs_sweep_sp2p4_byte(void *arg0, s16 arg1) {
    s32 *temp_r0;
    s32 *var_r4;

    target_02011d3c((void **) arg0);
    M2C_FIELD(arg0, s16 *, 0xD8) = (s16) M2C_FIELD(arg0, s16 *, 0xD6);
    M2C_FIELD(arg0, s16 *, 0xD6) = arg1;
    if ((s32) M2C_FIELD(arg0, s16 *, 0xD6) < 0) {
        return;
    }
    temp_r0 = target_0201168c(arg0, (u32) arg1);
    var_r4 = temp_r0;
    if (var_r4 != NULL) {
        var_r4 = (s32 *) target_020b6384(temp_r0, &target_020c0544, &target_020c0594, -1);
    }
    target_02011960(var_r4, 0, 0);
    target_02089b3c(((void *)var_r4) + 0xE8);
}

