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
M2C_UNK target_01ff8398();
M2C_UNK target_01ff89bc();
M2C_UNK target_0200274c();
M2C_UNK target_020086d8();
M2C_UNK target_02008e20();
M2C_UNK target_02009770();
M2C_UNK target_020097fc();
M2C_UNK target_020098a8();
M2C_UNK target_02009940();
M2C_UNK target_02012dc8();
M2C_UNK target_02012e3c();
M2C_UNK target_02095568();
M2C_UNK target_020955c4();
extern M2C_UNK target_021a0ad0;
extern s32 target_0201321c();
extern s32 target_02013320();
s32 target_02001304();
s32 target_02009c9c();
s32 target_0201567c();
s32 target_02016d7c();
s32 target_02016e48();
s32 target_02016ef8();
s32 target_020a7c54();
s32 target_020b3f68();
void * target_02002730();

void main_020162e4_usa_implicit_call_values(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r1;
    s32 var_r3;

    if (M2C_FIELD(arg0, s32 *, 0x6C) != 0) {
        target_0200274c(M2C_FIELD(arg0, s32 *, 0x6C));
        M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x70) != 0) {
        target_0200274c(M2C_FIELD(arg0, s32 *, 0x70));
        M2C_FIELD(arg0, s32 *, 0x70) = 0;
    }
    if (M2C_FIELD(arg0, void **, 0x64) != NULL) {
        target_0200274c(M2C_FIELD(arg0, void **, 0x64));
        M2C_FIELD(arg0, void **, 0x64) = NULL;
    }
    if (M2C_FIELD(arg0, void **, 0x68) != NULL) {
        target_0200274c(M2C_FIELD(arg0, void **, 0x68));
        M2C_FIELD(arg0, void **, 0x68) = NULL;
    }
    M2C_FIELD(arg0, s32 *, 0x78) = arg1;
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) - M2C_FIELD(arg0, s32 *, 0x18));
    var_r3 = 1;
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - M2C_FIELD(arg0, s32 *, 0x20));
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 1;
    temp_r1 = M2C_FIELD(arg0, s32 *, 0x40);
    temp_r0 = (s32) (temp_r1 + ((u32) (temp_r1 >> 3) >> 0x1C)) >> 4;
    if (temp_r0 > 1) {
        var_r3 = temp_r0;
    }
    temp_r0_2 = var_r3 * 8;
    M2C_FIELD(arg0, s32 *, 0x48) = temp_r0_2;
    M2C_FIELD(arg0, void **, 0x64) = target_02002730(temp_r0_2 * 4, 0);
    M2C_FIELD(arg0, void **, 0x68) = target_02002730(M2C_FIELD(arg0, s32 *, 0x48) * 4, 0);
    target_02095568(0, M2C_FIELD(arg0, void **, 0x64), M2C_FIELD(arg0, s32 *, 0x48) * 4);
    target_02095568(0, M2C_FIELD(arg0, void **, 0x68), M2C_FIELD(arg0, s32 *, 0x48) * 4);
}
