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


extern s32 target_0206fcb0();
u32 target_02050664();
void target_02070544();

void main_0206fe04_usa_refined(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    u32 var_ip;
    u8 temp_r0;
    u8 temp_r2;
    void *var_lr;
    void *var_r3;

    var_r3 = arg3;
    M2C_FIELD(arg0, s32 *, 0x44) = arg1;
    M2C_FIELD(arg0, s32 *, 0x48) = arg2;
    if (var_r3 != NULL) {
        var_lr = arg0 + 0x4C;
        var_ip = 4;
        do {
            temp_r2 = M2C_FIELD(var_r3, u8 *, 0);
            temp_r0 = M2C_FIELD(var_r3, u8 *, 1);
            var_r3 += 2;
            var_ip -= 1;
            M2C_FIELD(var_lr, u8 *, 0) = temp_r2;
            M2C_FIELD(var_lr, u8 *, 1) = temp_r0;
            var_lr += 2;
        } while (var_ip != 0);
    }
    if ((u32) (arg1 - 1) <= 1U) {
        M2C_FIELD(arg0, s32 *, 0x10) = 3;
        M2C_FIELD(arg0, M2C_UNK (**)(s32, s32, void *, s32), 0x3C)(M2C_FIELD(arg0, s32 *, 0x44), M2C_FIELD(arg0, s32 *, 0x48), arg0 + 0x4C, M2C_FIELD(arg0, s32 *, 0x40));
        target_02070544(M2C_FIELD(arg0, s32 *, 8));
        return;
    }
    target_0206fcb0(arg0);
    M2C_FIELD(arg0, s32 *, 0x10) = 5;
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) (target_02050664() + 0x3E8);
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 5;
}

