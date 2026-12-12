/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
#define ClearQuad_02093bcc target_02093bcc
#define MemFill32_0209561c target_0209561c
#define strcpy target_020ab428
#define WriteBasicHeader target_02211a28
#define Strlen_020ab40c target_020ab40c
#define DecodeBase64 target_022141e4
/* NAMES END */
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
M2C_UNK ClearQuad_02093bcc();
M2C_UNK MemFill32_0209561c();
M2C_UNK MemCopyAsm();
M2C_UNK strcpy();
extern M2C_UNK target_0224f4b8;
extern M2C_UNK target_0224f4d0;
extern M2C_UNK target_0224f530;
extern M2C_UNK target_0224f548;
extern M2C_UNK target_0224f5f0;
extern M2C_UNK target_0224f604;
extern M2C_UNK target_0224f618;
extern M2C_UNK target_0224f644;
extern M2C_UNK target_0224f664;
extern M2C_UNK target_0224f684;
extern M2C_UNK target_0224f6a0;
extern M2C_UNK target_0224f73c;
extern M2C_UNK target_0224f750;
extern s8 *target_02252768;
extern s8 target_0224f560;
extern s8 target_0224f5b4;
s32 target_02092cfc();
s32 WriteBasicHeader();
s32 target_02211d64();
s32 target_02211ea4();
s8 * target_022123ec();
u32 Strlen_020ab40c();
u32 DecodeBase64();
void target_02211dbc();
void target_022124d8();
void target_022127f8();

s32 ov030_02211dfc_usa_field_widths(s8 *arg0, void *arg1, s32 arg2) {
    M2C_UNK (*temp_r7)(M2C_UNK *, s8 *, M2C_UNK);
    s8 *temp_r0;

    temp_r7 = M2C_FIELD(arg0, M2C_UNK (**)(M2C_UNK *, s8 *, M2C_UNK), 0x1014);
    s8 *(*allocate)(M2C_UNK *,s32) = M2C_FIELD(arg0, s8 *(**)(M2C_UNK *, s32), 0x1010);
    if (arg2 <= 0) {
        return 0;
    }
    temp_r0 = allocate(&target_0224f618, M2C_FIELD(arg1, u32 *, 0xC) + arg2);
    if (temp_r0 == NULL) {
        return 0;
    }
    MemCopyAsm(M2C_FIELD(arg1, s8 **, 0), temp_r0, M2C_FIELD(arg1, u32 *, 0xC));
    temp_r7(&target_0224f604, M2C_FIELD(arg1, s8 **, 0), 0);
    if (temp_r0 == NULL) {
        return 0;
    }
    M2C_FIELD(arg1, s32 *, 4) = (s32) (M2C_FIELD(arg1, s32 *, 4) + (temp_r0 - M2C_FIELD(arg1, s8 **, 0)));
    M2C_FIELD(arg1, u32 *, 0xC) = (u32) (M2C_FIELD(arg1, u32 *, 0xC) + arg2);
    M2C_FIELD(arg1, s8 **, 0) = temp_r0;
    M2C_FIELD(arg1, s8 **, 8) = &temp_r0[M2C_FIELD(arg1, u32 *, 0xC)];
    return 1;
}
