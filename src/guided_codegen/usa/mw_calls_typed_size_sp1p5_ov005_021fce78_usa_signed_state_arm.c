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


M2C_UNK target_0200ac00();
M2C_UNK target_02011960();
M2C_UNK target_02037bd4();
M2C_UNK target_02201a5c();
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e2c00;
extern M2C_UNK target_021e53f0;
extern M2C_UNK target_021edb50;
extern s32 target_021a2bec;
extern s32 target_021a2c24;
extern s32 target_021a2c34;
extern s32 target_021a2c90;
extern s32 target_021a2ca0;
extern s32 target_021a2d24;
extern s32 target_021b5d24;
extern s8 *target_021a2b90;
extern u8 target_021b5d40;
s32  target_0202da58_a2(void *, s32);
s32  target_020b3f68_a3(s32, s32, s32);
s32 target_0200aa84(void *);
s32 target_0202da58(void *);
s32 target_0202daa4(void *, void *);
s32 target_02093140(void *, M2C_UNK *, s32, void *, s32, s32);
s32 target_020934dc(void *);
s32 target_020b3f68(s32, s32);
s32 target_02203400(void *);
u32 target_0200e360(void *);
void  target_01ff81c4_a4(void *, s32, s32, s32);
void  target_0200ea20_a6(void *, s32, s32, s32, s32, s32);
void  target_0200ee2c_a6(void *, s32, s32, s32, s32, s32);
void  target_020169b0_a7(void *, s32, s32, s32, u8, s32, s32);
void  target_0202b318_a2(s32, s32);
void  target_0202b380_a2(s32, s32);
void  target_0203b55c_a4(void *, u8 *, s32, s32);
void  target_021e16e8_a8(void *, void *, s32, s32, s32, s32, s32, s32);
void  target_021e2abc_a3(s32, s32, s32);
void  target_021e4064_a3(void *, u32, s32);
void * target_01ff81fc(void *);
void target_01ff82f0(void *, s32, u32);
void target_01ff8398(void *, s32);
void target_01ff8724(void *, s32, s32);
void target_02008e20(void *, u16);
void target_0200910c(void *, u32, u32, s32, s32, void *);
void target_0200ee2c(void *, s32);
void target_0200f274(void *, u16);
void target_02016854(void *, void *, s32, s16);
void target_0202b3e8(M2C_UNK *);
void target_0202ce24(s32, M2C_UNK *, s32, s32, s32, s32, s32, u32, u32, s32);
void target_0202d8dc(void *);
void target_0202d914(void *);
void target_021e07a8(void *);
void target_021e0810(void *);
void target_021e0984(void *);
void target_021e1dd8(void *);
void target_021e296c(void *);
void target_021e3268(void *, s32);
void target_021e3358(void *, s32);
void target_021e3684(void *, s32);
void target_021e37c4(void *, s32);
void target_021e3dec(void *);
void target_021f5310(void *, s32);
void target_021f5a68(void *, s32);
void target_022032f0(void *);
void target_02203438(void *);

void ov005_021fce78_usa_signed_state(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK var_r1;
    s32 temp_r1;
    s32 temp_r4;
    s32 var_r6;
    s32 var_r7;

    var_r6 = 0;
    switch (arg1) {
    case 0:
        break;
    case 2:
        var_r6 = 2;
        break;
    case 1:
        var_r6 = 1;
        break;
    }
    var_r7 = 0;
    do {
        if (arg3 != 0) {
            var_r1 = 2;
        } else {
            var_r1 = 0;
        }
        target_02011960((var_r7 * 0x170) + (arg0 + 0x1054C), var_r1, 0);
        var_r7 += 1;
    } while (var_r7 <= 2);
    temp_r1 = arg0 + 0x1054C;
    if (arg2 != 0) {
        target_02201a5c(arg0, (var_r6 * 0x170) + temp_r1, 1, 1);
    } else {
        temp_r4 = (var_r6 * 0x170) + temp_r1;
        target_02011960(temp_r4, 1, 0);
        target_0200ac00(temp_r4 + 0xC8);
    }
    M2C_FIELD(arg0, u8 *, 0x10494) = (u8) ((M2C_FIELD(arg0, u8 *, 0x10494) & ~0x80) | (((u32)arg3 << 31) >> 24));
}
