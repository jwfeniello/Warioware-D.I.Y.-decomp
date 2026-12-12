/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuSlotVisibility ov002_021e72a0_usa_field_access
#define SetControlVisibility target_0200ea20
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK target_0203f134();
extern M2C_UNK target_021ed24c;
extern s32 target_021a2be0;
extern s32 target_021a2c04;
extern s32 target_021a2c60;
extern s32 target_021a2c7c;
extern s32 target_021a2cc4;
u32 SetControlVisibility();

void RefreshMenuSlotVisibility(void *arg0, s32 arg1, u32 arg2, s32 arg3) {
    struct {
        s32 sp10;
        s32 sp14;
    } frame;


    s8 var_r2;

    if (((s32) target_021a2be0 < 0) || ((s32) target_021a2be0 >= 2)) {
        target_021a2be0 = 0;
    }
    frame.sp10 = M2C_FIELD(&target_021ed24c, s32 *, 0x4C);
    frame.sp14 = M2C_FIELD(&target_021ed24c, s32 *, 0x50);
    M2C_FIELD(arg0, u8 *, 0x21AC6) = arg2;
    SetControlVisibility(arg0 + 0x2165C, M2C_FIELD(arg0, u8 *, 0x21AC6));
    if ((target_021a2be0 == 0) && (target_021a2c60 != 2)) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    M2C_FIELD(arg0, s8 *, 0x21AC7) = var_r2;
    M2C_FIELD(arg0, s32 *, 0x21AAC) = (s32) target_021a2c04;
    target_0203f134(arg0 + 0x18128, (&frame.sp10)[target_021a2be0], target_021a2cc4, target_021a2c7c, arg0 + 0x2714, arg3, arg1, 0);
}
