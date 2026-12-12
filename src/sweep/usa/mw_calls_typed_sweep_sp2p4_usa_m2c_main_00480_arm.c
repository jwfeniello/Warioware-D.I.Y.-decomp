/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetScrollYMotionAlt main_0200f6b4_usa_m2c_sweep_sp2p4_byte
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 StartWidgetMotion();
 UpdateAnimationTimer();

void UpdateWidgetScrollYMotionAlt(void *arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4) {
    UpdateAnimationTimer(((void *)arg0) + 0x24);
    StartWidgetMotion(((void *)arg0) + 0x24, 0, -1, arg1, arg2, 0, 1);
    StartWidgetMotion(((void *)arg0) + 0x24, 1, -1, arg1, arg2, 2, 3);
    StartWidgetMotion(((void *)arg0) + 0x24, 7, -1, arg3, (s32) arg4, 0, 2);
    StartWidgetMotion(((void *)arg0) + 0x24, 8, -1, arg3, 0x3E8, 0, 2);
    M2C_FIELD(arg0, u8 *, 0x2C) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2C) & ~1) | 1);
}

