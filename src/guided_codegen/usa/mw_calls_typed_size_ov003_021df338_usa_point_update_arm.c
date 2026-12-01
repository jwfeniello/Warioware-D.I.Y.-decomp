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
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021dfa00;
extern M2C_UNK target_021dfdaa;
extern M2C_UNK target_021dfdac;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2cbc;
extern s32 target_021a2d24;
extern s32 target_021a5850;
extern s32 target_021df570;
extern s32 target_021dfda8;
extern s32 target_021dffe8;
extern s32 target_021dfff4;
extern s32 target_021e0004;
extern s32 target_021e0010;
extern s32 target_021e0020;
extern s32 target_021e0030;
extern s32 target_021e0040;
extern s32 target_021e0050;
extern s32 target_021e0068;
extern s32 target_021e007c;
extern s32 target_021e0088;
extern u64 target_020b4174_pair();
s32 target_0200604c(void *, s32);
s32 target_02007eb0(s32);
s32 target_020b4174(s32, s32);
s8 *  target_0200c3cc_a6(M2C_UNK *, s32, s32, s32, s32, s32);
u32 * target_0200b288(void *, M2C_UNK *, s32);
u32 * target_0200b360(void *, M2C_UNK *, s32);
u32 target_0202d3c4(void);
u8 target_020437b0(void *);
void  target_02003e9c_a3(s32, s32, s32);
void  target_02005ba4_a4(void *, s32, s32, s32);
void  target_0200ea20_a3(void *, s32, s32);
void  target_02010eb0_a4(void *, void *, s32, s32);
void  target_02011960_a4(void *, s32, s32, s32);
void  target_02039948_a3(void *, s32, s32);
void  target_02043688_a3(void *, s32, s32);
void  target_02043ae4_a3(void *, s32, s32);
void  target_021def6c_a3(void *, s32, s32);
void  target_021defdc_a4(void *, s32, s32, s32);
void * target_021de5d8(void *);
void * target_021de694(void *);
void target_0200131c(s32, s32 *, s32 *, s32 *, s32 *);
void target_0200136c(M2C_UNK *);
void target_0200274c(void);
void target_02003b50(void *);
void target_02005f30(void *, s32);
void target_02005f8c(void *, s32);
void target_02007a58(s32, M2C_UNK *, s32);
void target_020088e0(s32, M2C_UNK *, s32, s32);
void target_02008e20(void *, u16);
void target_02009380(void *, M2C_UNK *, s32, s32);
void target_02009b20(M2C_UNK *);
void target_02009b8c(M2C_UNK *);
void target_0200aa2c(void *, s16);
void target_0200aff0(s32, M2C_UNK *, s32, s32);
void target_0200c2e0(M2C_UNK *, s32);
void target_0200c390(M2C_UNK *, s32);
void target_0200ea20(void *, s32);
void target_0200f084(void *, s16, s32, u16, u8);
void target_02010eb0(void *, void *);
void target_020114b0(void *, void *, M2C_UNK *, s32, void *, s32, s32, s32);
void target_02011960(void *, s32, s32);
void target_02012198(void *, s32, s32, s32, u8);
void target_0202c25c(M2C_UNK *);
void target_02035678(void *);
void target_02035ad4(void);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_02043aa0(void *, s32);
void target_02045e50(void *);
void target_020463c0(void *, s8, s16, s16);
void target_021df3c0(void *);

void ov003_021df338_usa_point_update(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    outgoing_0 = 0;
    target_02037bd4(arg0, (void *) arg1, 0U, 1, outgoing_0);
    target_02005f8c(&target_020ca010, 0x10);
    outgoing_0 = 1;
    target_02012198(arg0 + 0x4798, 2, 0x10, 1, (u8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021dfa00, s32 *, 0x18);
        point.y = VOL_FIELD(&target_021dfa00, s32 *, 0x1C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x484C)) = point;
    }
}
