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
extern M2C_UNK target_0219f920;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a2d7a;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e5540;
extern M2C_UNK target_021e56e8;
extern M2C_UNK target_021e56f4;
extern M2C_UNK target_021e5b64;
extern M2C_UNK target_021e5c64;
extern M2C_UNK target_021e5da4;
extern M2C_UNK target_021e6064;
extern s32 target_021a2760;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2bec;
extern s32 target_021a2bf0;
extern s32 target_021a2c34;
extern s32 target_021a2c60;
extern s32 target_021a2d24;
extern s32 target_021e63a4;
extern s32 target_021e6538;
extern s32 target_021e654c;
extern s32 target_021e6560;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
s32  target_0202da58_a2(void *, s32);
s32  target_0202da58_a4(void *, s32, s32, s32);
s32 target_0202878c(void *, void *, s32);
s32 target_0202da58(void *);
s8 * target_0200c3cc(M2C_UNK *, s32);
void  target_020075e0_a3(void *, s32, s32);
void  target_02008c18_a3(void *, s32, s32);
void  target_0200d840_a3(void *, s32, s32);
void  target_0200ea20_a4(void *, s32, s32, s32);
void  target_02011960_a4(void *, s32, s32, s32);
void  target_020169b0_a7(void *, s32, s32, s32, u8, s32, s32);
void  target_0203029c_a2(s32, s32);
void  target_02031fa4_a2(M2C_UNK *, s32);
void  target_02032160_a2(void *, s32);
void  target_021e2464_a4(void *, s32, s32, s32);
void  target_021e2bc4_a3(void *, s32, s32);
void  target_021e2bc4_a4(void *, s32, s32, s32);
void *  target_02008c44_a6(void *, s32, s32, s32, s32, s32);
void * target_02008c44(void *);
void * target_021de7b8(void *);
void * target_021dea04(void *);
void target_0200136c(M2C_UNK *);
void target_02002298(void *, s32);
void target_02005ba4(void *, s32);
void target_02008c18(void *);
void target_02008e20(void *, u16);
void target_02008fe0(void *, s32, s32, void *);
void target_0200910c(void *, u32, u32, s32, s32, void *);
void target_02009380(void *, M2C_UNK *, s32, s32);
void target_0200aa2c(void *, s16);
void target_0200d814(void *);
void target_0200e560(void *, s16, s16);
void target_0200ee2c(void *, s32);
void target_0200f084(void *, s16, s32, u16, u8);
void target_0200f144(void *, void *, u16, s32);
void target_0200f274(void *, u16);
void target_02016854(void *, void *, s32, s16);
void target_0202a3dc(M2C_UNK *, s32, s32, s16);
void target_0202c25c(M2C_UNK *);
void target_020956d8(void *, u32, u32);
void target_021e2d8c(void *);
void target_021e2f18(void *);
void target_021e3118(void *);
void target_021e3244(void *);

void ov008_021e2610_usa_point_update(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;

    target_0200aa2c(arg0 + 0x25894, 0x7B);
    outgoing_0 = 1;
    target_0200f084(arg0 + 0x257CC, 0xC8, 0x68, 0x3CU, outgoing_0);
    target_0200f274(arg0 + 0x2593C, 0x3CU);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e5540, s32 *, 0x180);
        point.y = VOL_FIELD(&target_021e5540, s32 *, 0x184) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x259F0)) = point;
    }
}
