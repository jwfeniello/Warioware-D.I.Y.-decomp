/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetScrollYMotionAlt main_0200f6b4_usa_m2c_sweep_sp2p4_byte
#define PushMotionKeyframe target_0200d78c
#define ClearMotion target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 PushMotionKeyframe();
 ClearMotion();

void UpdateWidgetScrollYMotionAlt(void *arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4) {
    ClearMotion(((void *)arg0) + 0x24);
    PushMotionKeyframe(((void *)arg0) + 0x24, 0, -1, arg1, arg2, 0, 1);
    PushMotionKeyframe(((void *)arg0) + 0x24, 1, -1, arg1, arg2, 2, 3);
    PushMotionKeyframe(((void *)arg0) + 0x24, 7, -1, arg3, (s32) arg4, 0, 2);
    PushMotionKeyframe(((void *)arg0) + 0x24, 8, -1, arg3, 0x3E8, 0, 2);
    M2C_FIELD(arg0, u8 *, 0x2C) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2C) & ~1) | 1);
}

