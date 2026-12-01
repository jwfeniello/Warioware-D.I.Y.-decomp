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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021e419c;
extern M2C_UNK target_021e41a0;
extern M2C_UNK target_021e41ec;
extern M2C_UNK target_021e421c;
extern M2C_UNK target_021e53f0;
extern s32 target_020c0544;
extern s32 target_020c0570;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2c24;
extern s32 target_021a2c90;
extern s32 target_021a2ca0;
extern s32 target_021e6108;
s32 target_02007eb0(s32);
s32 target_020b6384(s32 *, M2C_UNK *, M2C_UNK *, s32);
s32 target_021e3890(void *);
s8 * target_0200c3cc(M2C_UNK *, s32);
u16 target_021e38b8(void *);
u32 target_0200e360(void *);
void target_0200136c(M2C_UNK *);
void target_02005f8c(void *, s32);
void target_020088e0(s32, M2C_UNK *, s32, s32);
void target_02009380(void *, M2C_UNK *, s32, s32);
void target_02009770(void *, u32, s32, u16, u32, u32);
void target_02009b8c(M2C_UNK *);
void target_0200e4a4(void *);
void target_0200ea20(void *, s32);
void target_0200ee2c(void *, s32);
void target_0200f144(void *, void *, u16, s32);
void target_0200f274(void *, u16);
void target_020116a4(void *, s32);
void target_02011960(void *, s32, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_02038bbc(M2C_UNK *, void *, s8 *);
void target_02038c68(void *);
void target_021e296c(void *);
void target_021e2a0c(void *, void *);
void target_021e2abc(s32);
void target_021e2cb0(void *);
void target_021e2d30(void *, void *);
void target_021e2e78(void *);
void target_021e2ffc(void *);
void target_021e3268(void *, s32);
void target_021e3358(void *, s32);
void target_021e3470(void *);
void target_021e3684(void *, s32);
void target_021e37c4(void *, s32);
void target_021e390c(void *);
void target_021e3aa0(void *, s32);
void target_021e3bec(void *, s8 *);
void target_021e3dec(void *);
void target_021e4064(void *, u32);

void ov016_021e2f24_usa_value_layout(void *arg0, u8 arg1) {
    s32 var_r7;

    switch (target_021a2ca0) {
    case 0:
        if (arg1 != 0) {
            target_021e296c(arg0);
            return;
        }
        int v=4;M2C_FIELD(arg0, s32 *, 0xC6C0) = v;
        target_021e4064(arg0, M2C_FIELD(arg0, s32 *, 0xC6C0));
        target_021e3268(arg0, M2C_FIELD(arg0, s32 *, 0xC6C8));
        target_021e3358(arg0, M2C_FIELD(arg0, s32 *, 0xC6CC));
        target_021e3684(arg0, M2C_FIELD(arg0, s32 *, 0xC6D0));
        target_021e37c4(arg0, M2C_FIELD(arg0, s32 *, 0xC6D4));
        target_021e3dec(arg0);
        var_r7 = 0;
        do {
            target_0200e360((void *) ((var_r7 * 0x170) + (s32) (arg0 + 0x56F0)));
            var_r7 += 1;
        } while (var_r7 < 3);
        target_0200e360(arg0 + 0xC84);
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 0xC6C0) = 5;
        target_021e2abc((s32) arg0);
        return;
    }
}
