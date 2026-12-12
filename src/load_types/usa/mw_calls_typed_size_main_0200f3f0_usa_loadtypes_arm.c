/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetScrollYMotion main_0200f3f0_usa_loadtypes
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

extern void StartWidgetMotion(u32, u32, u32, u32, u32, u32, u32);
extern void UpdateAnimationTimer(u32);

void UpdateWidgetScrollYMotion(void * arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4) {
    UpdateAnimationTimer((((u32)arg0) + 0x24));
    StartWidgetMotion((((u32)arg0) + 0x24), 0, 0xffffffffu, arg1, arg2, 0, 1);
    StartWidgetMotion((((u32)arg0) + 0x24), 1, 0xffffffffu, arg1, arg2, 2, 3);
    StartWidgetMotion((((u32)arg0) + 0x24), 8, 0xffffffffu, arg3, (arg4), 0, 2);
    StartWidgetMotion((((u32)arg0) + 0x24), 0xfu, 0xffffffffu, arg3, (s16)(arg4), 0, 2);
    StartWidgetMotion((((u32)arg0) + 0x24), 0x10u, 0xffffffffu, arg3, 0x3e8u, 0, 2);
    u8 value0 = *(u8 *)((((u32)arg0) + 0x2c));
    *(u8 *)((((u32)arg0) + 0x2c)) = ((value0 & ~ 1) | 1);
}

