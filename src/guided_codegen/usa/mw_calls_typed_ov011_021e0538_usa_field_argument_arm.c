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


M2C_UNK target_02002298();
M2C_UNK target_02005ba4();
M2C_UNK target_02005bb0();
M2C_UNK target_0200aa2c();
M2C_UNK target_0200ea20();
M2C_UNK target_0200ee2c();
M2C_UNK target_0200f084();
M2C_UNK target_0200f274();
M2C_UNK target_0202a3dc();
M2C_UNK target_020378f8();
M2C_UNK target_02037bd4();
M2C_UNK target_02038ca0();
M2C_UNK target_02038cf0();
M2C_UNK target_02038d04();
M2C_UNK target_0208c2dc();
M2C_UNK target_020955c4();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_0219f0f0;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e5540;
extern M2C_UNK target_021ecd00;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2bec;
extern s32 target_021a2c34;
extern s32 target_021a2c60;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
s32 target_0200c3cc();
s32 target_0202d410();
u16 target_0202a3f0();
u32 target_02039d4c();
void target_0200d814(void *);
void target_021e3190(void *, u8);

void ov011_021e0538_usa_field_argument(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x150BC) = 0;
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    target_0200d814(arg1 + 0x24);
    M2C_FIELD(arg0, s8 *, 0x14948) = 0;
    target_021e3190(arg0, M2C_FIELD(arg0, s8 *, 0x14948));
}
