/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
#define strncmp target_020ab684
#define SearchAround target_0220e254
#define SearchDifferentChannel target_0220e340
#define SearchStealth target_0220e468
#define RestartSearch target_0220e124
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
M2C_UNK target_0207a9a8();
M2C_UNK target_02084f54();
M2C_UNK MemCopyAsm();
M2C_UNK target_0220ca8c();
extern M2C_UNK target_0220d1d0;
extern M2C_UNK target_0224bc24;
extern M2C_UNK target_0224bc2c;
extern M2C_UNK target_0224bc34;
extern M2C_UNK target_0224bc40;
extern M2C_UNK target_0224f1c0;
extern s32 target_0220dae0();
extern s32 target_0220e2f8();
s32 target_02084c60();
s32 strncmp();
s32 target_0220cb6c();
s32 target_0220eba8();
u32 target_020856c0();
u8 target_0220ca70();
u8 target_0220e204();
u8 SearchAround();
u8 SearchDifferentChannel();
u8 SearchStealth();
u8 target_0220e64c();
u8 target_0220e710();
void * target_0220c9b8();
void * target_0220dd0c();
void RestartSearch();

s32 ov030_0220dc20_usa_control_value(void *arg0) {
    u32 temp_r0;
    u32 temp_r0_3;
    void *var_r6;
    s32 var_r4;
    s32 var_r5;
    u32 temp_r0_2;

    var_r6 = arg0;
    var_r5 = var_r6 + 0x300;
    var_r4 = target_0220dd0c();
    var_r5 += (s32) var_r4 * 0x24;
    temp_r0 = (u32) (M2C_FIELD(var_r6, u8 *, 0xD0C) << 0x1C) >> 0x1C;
    if ((temp_r0 != 0) && (temp_r0 != 4)) {

    } else {
        MemCopyAsm(&target_0224f1c0, var_r5 + 4, 8);
        M2C_FIELD(var_r5, s8 *, 3) = 8;
        M2C_FIELD(var_r5, s8 *, 1) = 6;
        var_r4 = (u8) (var_r4 + 1);
        var_r5 += 0x24;
    }
    temp_r0_2 = (u32) (M2C_FIELD(var_r6, u8 *, 0xD0C) << 0x1C) >> 0x1C;
    if ((temp_r0_2 != 0) && (temp_r0_2 != 7)) {

    } else {
        MemCopyAsm(&target_0224bc24, var_r5 + 4, 8);
        M2C_FIELD(var_r5, s8 *, 3) = 8;
        M2C_FIELD(var_r5, s8 *, 1) = 9;
        var_r4 = (u8) (var_r4 + 1);
        var_r5 += 0x24;
    }
    temp_r0_3 = (u32) (M2C_FIELD(var_r6, u8 *, 0xD0C) << 0x1C) >> 0x1C;
    if ((temp_r0_3 != 0) && (temp_r0_3 != 8)) {

    } else {
        MemCopyAsm(&target_0224bc34, var_r5 + 4, 0xB);
        M2C_FIELD(var_r5, s8 *, 3) = 0xB;
        M2C_FIELD(var_r5, s8 *, 1) = 0xA;
        var_r4 = (u8) (var_r4 + 1);
    }
    return (s32)var_r4;
}
