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
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021ff8da;
extern M2C_UNK target_021ff8e4;
extern M2C_UNK target_02202600;
extern s16 target_021a2b78;
extern s32 *target_0219f040;
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2760;
extern s32 target_021a2c88;
extern s32 target_022052c4;
extern s32 target_022054fc;
extern s32 target_0220550c;
extern u32 target_021a2bb4;
extern u32 target_021a2c94;
s32 target_02001174(u8 *);
s32 target_02039dbc(void);
s32 target_0208dea0(s32, s32);
s32 target_020b3f68(s32, s32);
s32 target_020b6384(s32 *, M2C_UNK *, M2C_UNK *, s32);
s32 target_021f4ea4(void *);
s32 target_021f5de8(void *);
s32 target_021f5e64(void *);
s32 target_021f5f7c(void *);
s8 * target_0200c3cc(M2C_UNK *, s32);
u32 target_021f2d0c(void *);
void target_01ff8398(void *, s32);
void target_0200136c(M2C_UNK *);
void target_02005ba4(void *, s32);
void target_02005bbc(void *, s32);
void target_02005f30(void *, s32);
void target_02005f8c(void *, s32);
void target_0200aa2c(void *, s16);
void target_0200d730(void *, s32, s32);
void target_0200d814(void *);
void target_0200ea20(void *, s32);
void target_0200ee2c(void *, s32);
void target_02011960(void *, s32, s32);
void target_02011cc8(void *, s16);
void target_02011d3c(void **);
void target_020152f8(void *, s32, M2C_UNK *);
void target_02015bb4(void *, s32);
void target_020162e4(void *, s32);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_02037cf8(void *, void *, s32, s32);
void target_0203956c(void *, s32, s32);
void target_0208dd2c(s32 *, s32);
void target_021e4664(s32 *, s32, s32);
void target_021e6d18(void *);
void target_021e98b0(s32 *, s32, s32);
void target_021ef75c(void *);
void target_021f180c(void *);
void target_021f1a80(void *);
void target_021f1dd4(void *);
void target_021f20c4(void *);
void target_021f2358(void *);
void target_021f266c(void *);
void target_021f293c(void *, M2C_UNK *);
void target_021f311c(void *);
void target_021f33b0(void *);
void target_021f3434(void *);
void target_021f3518(void *);
void target_021f4250(void *);

void ov017_021ea388_usa_recovered_operand(void *arg0, void *arg1) {
    s32 temp_r2;
    s32 temp_r4;
    u32 temp_r0;

    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x1DD74) = -1;
    M2C_FIELD(arg0, s8 *, 0x1CDA0) = 0;
    target_02037bd4(arg0, arg1, 0U, 1, 0);
    target_02005bbc(arg0 + 0x2B7C, 0xA7);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x1DD54);
    temp_r0 = (temp_r4 - M2C_FIELD(arg0, s32 *, 0x1DD5C)) + target_020b3f68(M2C_FIELD(arg0, s32 *, 0x1DDDC) << 0xC, M2C_FIELD(arg0, s32 *, 0x1DD98));
    temp_r2 = (s32)temp_r0 / 2;
    target_021e4664(arg0 + 0x1DD4C, temp_r2, temp_r4 - (temp_r2));
}
