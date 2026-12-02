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
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_0220b5e0;
extern s32 target_021a0a6c;
extern s32 target_021a2760;
extern s32 target_0220f170;
extern s32 target_0220f31c;
extern s32 target_0220f328;
extern s32 target_0220f444;
s16 target_02203634(void *);
s32 target_0202d6f8(s32, s32, s32);
s32 target_02030ad8(s32, s32);
s32 target_020310a4(s32, s32, s32);
s32 target_020313b4(s32);
s32 target_02031458(s32, s32, s32);
s32 target_02039dbc(void);
s32 target_021f1b0c(void *, s32, s32, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
u32 target_0200e360(void *);
u32 target_0202d690(s32, s32, s32);
u32 target_021e389c(u32, u32, u32);
void target_0200136c(M2C_UNK *);
void target_02005b84(void *, s32);
void target_02007f08(M2C_UNK *, s32, M2C_UNK *, s32);
void target_02008e20(void *, u16);
void target_02009380(void *, M2C_UNK *, s32, s32);
void target_0200ea20(void *, s32);
void target_0200ee2c(void *, s32);
void target_0200ee5c(void *, s32, s32, s32);
void target_0200ef44(void *, s16, s16);
void target_0200ef78(void *, void *);
void target_0200f084(void *, s16, s32, u16, u8);
void target_020168f8(void *);
void target_02032fd8(void *, s32, s32);
void target_02034430(void *, s32);
void target_02034460(s32, s16);
void target_02038ca0(void *, void *, s32);
void target_0208c368(void **, s8);
void target_021e9ca4(void *);
void target_021f168c(void *, s32);
void target_021f1790(void *, s32, u32);
void target_021f33e4(void *, s32, s32, s32);
void target_021f697c(void *, s32, s32, s32, s32);
void target_021f6c60(s32, s32, s32);
void target_021f6d74(s32, s32, s32);
void target_021f6e88(void *);
void target_021f6f14(void *);
void target_021f7084(void *);
void target_021f7188(void *);
void target_021f7734(void *);
void target_021f77a8(void *);
void target_021f7950(void *, s32);
void target_021f7dc0(void *, s32, M2C_UNK *);
void target_021f7e8c(void);
void target_021f7f14(void);
void target_021f7f9c(void *, s32, M2C_UNK *);
void target_021f80b0(void *);
void target_021f80f8(void *);
void target_021f82e4(void);
void target_021f840c(void *);
void target_021f8464(void *);
void target_021f84ec(void *);
void target_021f8a94(void *, s32, s32, s32, s32, s32, s32);
void target_021f908c(void *);
void target_021f9654(void *);
void target_021fae68(void *);
void target_021fb330(void *);
void target_021fbc8c(void *, s32, s32);
void target_021fc9c0(void *);
void target_021fccf0(void *);
void target_021fd060(void *);
void target_021fe774(void *);
void target_021fe924(void *, s32);
void target_021ffb18(void *, s32);
void target_022032e4(void *, void *, s32);
void target_022033b4(void *, void *, s32, s32);
void target_02203498(void *, void *, s32, s32);
void target_02203568(void *);
void target_02203818(void *);
void target_02203a44(void *);
void target_02203c30(void *);
void target_02203dd0(void *);
void target_02203ea0(void *);
void target_02204164(void *);
void target_0220421c(void *, s32, s32);
void target_022043bc();
void target_02204418(void);

void ov019_02202c3c_usa_object_argument(void *arg0, s32 arg1) {
    s32 temp_r2;

    M2C_FIELD(arg0, s32 *, 0x2B808) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B850) = 0;
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
    target_022043bc(arg0);
    target_0200ea20(arg0 + 0x15158, 1);
    temp_r2 = (M2C_FIELD(arg0, s32 *, 0x2B76C) * 0x170) + (s32) (arg0 + 0x148B8);
    target_0200ef44(arg0 + 0x15158, M2C_FIELD(temp_r2, s16 *, 0x14), M2C_FIELD(temp_r2, s16 *, 0x16));
    target_02203498(arg0, arg0 + 0x147E0, arg1, 1);
    target_0200ee2c(arg0 + 0x2DA8, 1);
    target_0200ee2c(arg0 + 0x2F18, target_02030ad8(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), M2C_FIELD(arg0, s32 *, 0x2B76C)));
    target_0200ee2c(arg0 + 0x3088, 0);
    target_0200ee2c(arg0 + 0x37B8, 0);
    target_0200ee2c(arg0 + 0x3A98, 0);
    target_0200ee2c(arg0 + 0x4058, 0);
    target_0200ee2c(arg0 + 0x41C8, 0);
    target_0200ee2c(arg0 + 0x4338, 0);
    target_0200ee2c(arg0 + 0x44A8, 0);
    target_0200ee2c(arg0 + 0x5308, 0);
    target_0200ee2c(arg0 + 0x5478, 0);
    target_0200e360(arg0 + 0x4058);
    target_0200ee2c(arg0 + 0x4BD8, 0);
    target_0200ee2c(arg0 + 0x4D48, 0);
    target_0200ee2c(arg0 + 0x4EB8, 0);
    target_0200136c(&target_0220f170);
    target_02007f08(&target_021a0a6c, 0x34, &target_0220f31c, 0);
    target_02007f08(&target_021a0a6c, 0x18, &target_0220f328, 0);
    target_021f7188(arg0);
    target_021f7734(arg0);
    target_021f77a8(arg0);
    target_021f84ec(arg0);
    target_021fccf0(arg0);
}
