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
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_0220a244;
extern M2C_UNK target_0220ad1c;
extern M2C_UNK target_0220b5dc;
extern M2C_UNK target_0220b5de;
extern s32 *target_021a2c1c;
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2760;
extern s32 target_021a2c0c;
extern u32 target_021a2bfc;
extern u8 target_021a2b75;
s16 target_0200eed4(void *);
s16 target_0200eeec(void *);
s16 target_021f44b0(void *);
s32 target_020b6384(s32 *, M2C_UNK *, M2C_UNK *, s32);
s32 target_021f7958(void *);
s8 * target_0200c3cc(M2C_UNK *, s32);
u16 * target_020059b4(void *);
void target_02005ba4(void *, s32);
void target_0200aa2c(void *, s16);
void target_0200aa6c(void *, s32);
void target_0200e47c(void *);
void target_0200ea20(void *, s32);
void target_0200ee2c(void *, s32);
void target_0200ef44(void *, s16, s16);
void target_0200f084(void *, s16, s32, u16, u8);
void target_0200f274(void *, u16);
void target_0200f67c(void *, s32);
void target_02011960(void *, s32, s32);
void target_020346e8(void *, s32);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_02037cf8(void *, void *, s32, s32);
void target_02038290(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void target_020388fc(void *, void *, s32, s32, u8, s16, s16, s32);
void target_02039814(void *, s32);
void target_0203984c(void *);
void target_021f3460(void *, s32);
void target_021f3560(void *);
void target_021f374c(void *);
void target_021f38f0(void *);
void target_021f4464(void *, s32, s16, s16);
void target_021f4510(void *);
void target_021f4584(void *);
void target_021f46b4(void *);
void target_021f4ca0(s32, u8, u8);
void target_021f4ce0(s32, s8);
void target_021f5ba0(void);
void target_021f6550(void *, u32);
void target_021f66a4(void *, u32);
void target_021f6df4(void *, u32, s32);
void target_021f6f18(void *);
void target_021f719c(void *, M2C_UNK *);
void target_021f7238(void *, s32, s32);

void ov018_021f2a60_usa_object_fields(void *arg0, void *arg1) {
    s32 temp_r0;
    u8 temp_r6;

    temp_r6 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (M2C_FIELD(arg0, s32 *, 0x209F8) != temp_r6) {
        target_02037cf8(arg0, arg1, 0, 0);
        M2C_FIELD(arg0, s32 *, 0x209F8) = (s32) temp_r6;
        target_0200f084(arg0 + 0x1ABDC, M2C_FIELD(arg1, s16 *, 0x14), (s32) M2C_FIELD(arg1, s16 *, 0x16), 8U, 4U);
        target_0200aa2c(arg0 + 0x1AE14, (s16) (M2C_FIELD(arg0, s32 *, 0x209F8) + 0x6A));
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x209F8);
        if (temp_r0 != 0) {
            target_0200aa2c(arg0 + 0x1AF84, (s16) (temp_r0 + 0x6E));
            target_0200ea20(arg0 + 0x1AEBC, 1);
        } else {
            target_0200ea20(arg0 + 0x1AEBC, 0);
        }
{u8 *base=(u8*)arg0 + 0x20000;u32 x=*(s32 *)(base+(2540));u32 y=*(s32 *)(base+(2552));target_021f4ca0((s32)arg0,x,y);}
        target_02005ba4(arg0 + 0x25A0, 0xE);
    }
}
