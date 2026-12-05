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
extern M2C_UNK target_0224bc24;
extern M2C_UNK target_0224bc34;
extern M2C_UNK target_0224bc40;
extern M2C_UNK target_0224f1c0;
extern s32 target_0224bc2c;
s32 target_02084c60(void *, M2C_UNK *);
s32 target_020856c0(void);
s32 target_020ab684(s8 *, M2C_UNK *, s32);
s32 target_0220eba8(void *);
u32 target_0220ca70(void);
u8 target_0220cb6c(u32);
u8 target_0220dae0(s32);
u8 target_0220dd0c(void *);
u8 target_0220e204(void *);
u8 target_0220e254(void *);
u8 target_0220e2f8(void *);
u8 target_0220e340(void *);
u8 target_0220e468(void *);
u8 target_0220e64c(void *, u8);
u8 target_0220e710(void *);
void * target_0220c9b8(s32);
void target_0207a9a8(u32 *, u32 *);
void target_02084f54(M2C_UNK *, s32, s32);
void target_020956d8(void *, u32, u32);
void target_0220ca8c(s32);
void target_0220d1d0(void *);
void target_0220e124(u8);


u8 ov030_0220dbc0_usa_RecoveredRoutine(void *arg0) {
    s32 temp_r4;
    u32 temp_r0;
    u8 var_r5;

    var_r5 = target_0220dd0c(arg0);
    temp_r4 = (var_r5 * 0x24) + (s32) (arg0 + 0x300);
    temp_r0 = (u32) (M2C_FIELD(arg0, u8 *, 0xD0C) << 0x1C) >> 0x1C;
    if ((temp_r0 != 0) && (temp_r0 != 6)) {

    } else {
        target_020956d8(&target_0224bc2c, temp_r4 + 4, 8U);
        M2C_FIELD(temp_r4, s8 *, 3) = 8;
        M2C_FIELD(temp_r4, s8 *, 1) = 8;
        var_r5 += 1;
    }
    return var_r5;
}
