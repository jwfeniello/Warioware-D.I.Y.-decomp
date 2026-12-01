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
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021a57a6;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021cc990;
extern M2C_UNK target_021ed24c;
extern M2C_UNK target_021ed2dc;
extern M2C_UNK target_021ed2e8;
extern M2C_UNK target_021ed2f4;
extern M2C_UNK target_021ed300;
extern M2C_UNK target_021ed30c;
extern M2C_UNK target_021ed32c;
extern M2C_UNK target_021ed34c;
extern M2C_UNK target_021ed35c;
extern M2C_UNK target_021ed3ac;
extern M2C_UNK target_021ef7c0;
extern s32 target_021a0a38;
extern s32 target_021a0a6c;
extern s32 target_021a2760;
extern s32 target_021a2bdc;
extern s32 target_021a2be0;
extern s32 target_021a2c04;
extern s32 target_021a2c60;
extern s32 target_021a2c7c;
extern s32 target_021a2cc0;
extern s32 target_021a2cc4;
extern s32 target_021a2d24;
extern s32 target_021ed2d0;
extern s32 target_021f2414;
extern s32 target_021f2420;
extern s32 target_021f257c;
extern s32 target_021f2590;
extern s32 target_021f25a0;
extern s32 target_021f25b0;
extern s32 target_021f25c0;
extern s32 target_021f25d4;
extern s32 target_021f25e8;
extern s32 target_021f25f8;
extern s32 target_021f260c;
extern s32 target_021f261c;
extern s32 target_021f262c;
extern s32 target_021f263c;
extern s32 target_021f264c;
extern s32 target_021f2660;
extern s32 target_021f2678;
extern u32 target_020c0b64;
s32  target_02009c9c_a3(s32, s32, s32);
s32  target_021ec6dc_a2(s32, s32);
s32 target_02007eb0(s32);
s32 target_02009c9c(s32);
s32 target_02034e88(void *);
s32 target_0204020c(void *);
s32 target_021de4e0(s32);
s32 target_021eb42c(void *, s32, s32, s32);
s32 target_021eb9d4(void *);
s8 *  target_0200c3cc_a4(M2C_UNK *, s32, s32, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
u32  target_021e97a4_a2(s32, s32);
u32 target_0200e360(void *);
u32 target_0203f134(void *, s32, s32, s32, void *, u8, u8, u8);
u32 target_021e96a8(void *);
void  target_02003e9c_a1(s32);
void  target_02008fac_a4(void *, s32, void *, s32);
void  target_0200d814_a2(void *, s32);
void  target_0200d840_a3(void *, s32, s32);
void  target_0200ea20_a3(void *, s32, s32);
void  target_0200ea20_a4(void *, s32, s32, s32);
void  target_0200ea20_a6(void *, s32, s32, s32, s32, s32);
void  target_0200ee2c_a4(void *, s32, s32, s32);
void  target_0200ef78_a3(void *, void *, s32);
void  target_0200ef78_a4(void *, void *, s32, s32);
void  target_020176ac_a3(void *, s32, s32);
void  target_020176ac_a4(void *, s32, s32, s32);
void  target_02043ae4_a3(void *, s32, s32);
void  target_021e6690_a2(void *, s32);
void  target_021e751c_a2(void *, s32);
void  target_021e78b4_a3(void *, s32, s32);
void  target_021e8bb0_a6(void *, void *, void *, void *, void *, s32);
void  target_021e9b38_a3(void *, u32, s32);
void target_01ff87cc(void *, s32, s32);
void target_01ff87fc(void *, s32, s32, s32, s32);
void target_0200131c(s32, s32 *, s32 *, s32 *, s32 *);
void target_0200136c(M2C_UNK *);
void target_02007a08(void *, s32, s32, s32, u32);
void target_02007f08(M2C_UNK *, s32, M2C_UNK *, s32);
void target_02008154(s32);
void target_020084d0(s32, s32, s32);
void target_020088e0(s32, M2C_UNK *, s32, s32);
void target_02008dec(void *);
void target_02008e20(void *, u16);
void target_02008fac(void *, s32, void *);
void target_0200906c(void *, s32, s32, u32, u32, void *, s32, s32);
void target_02009380(void *, M2C_UNK *, s32, s32);
void target_02009718(void *, s32);
void target_02009770(void *, u32, s32, u16, u32, u32);
void target_0200ea20(void *, s32);
void target_0200ee2c(void *, s32);
void target_0200f144(void *, void *, u16, s32);
void target_0200f274(void *, u16);
void target_02011960(void *, s32, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_02016fe4(void *, s32, s32, M2C_UNK *, s32, s32);
void target_020176ac(void *, s32);
void target_02040bd0(void *);
void target_02040c04(void *);
void target_020422a8(void *, s32);
void target_0204263c(void *);
void target_020463c0(void *, s8, s16, s16);
void target_021dfe10(void *, s32, s32);
void target_021e5e4c(void *, s32);
void target_021e65b4(void *);
void target_021e751c(void *);
void target_021e77a8(void *);
void target_021e832c(void *, s32);
void target_021e8550(void *);
void target_021e8b3c(void *, u16, void *, M2C_UNK *);
void target_021e8d14(void *);
void target_021ea6d4(void *, void *);
void target_021eb284(void *, s32);
void target_021eb2c8(void *, s32, s32, s32);
void target_021eb5e4(void *, void *, s32);

void ov002_021e96a8_usa_point_update(void *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    if (((s32) target_021a2cc4 >= 0) && ((s32) target_021a2cc4 < 0x16)) {
        if (((u32) (VOL_FIELD(arg0, u8 *, 0x2DC52) << 0x18) >> 0x1F) == 0) {
            target_021e65b4(arg0);
        } else {
            target_021e5e4c(arg0, 1);
            target_0200f274(arg0 + 0xAF6C, 1U);
            {
                struct Point { s32 x, y; } point;
                point.x = VOL_FIELD(&target_021ef7c0, s32 *, 0x48);
                point.y = VOL_FIELD(&target_021ef7c0, s32 *, 0x4C) - 0x70;
                *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xB020)) = point;
            }
        }
        target_0204263c(arg0 + 0x170E8);
        target_0200ea20(arg0 + 0x161B0, 0);
        return;
    }
    if (((u32) (VOL_FIELD(arg0, u8 *, 0x2DC52) << 0x18) >> 0x1F) != 0) {
        target_021e5e4c(arg0, 0);
    }
}
