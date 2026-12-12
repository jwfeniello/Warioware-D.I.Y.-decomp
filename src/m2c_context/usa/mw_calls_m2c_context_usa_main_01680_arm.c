/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneFadeAnimation main_02039948_usa_context
#define SetGraphicsEditorPalette main_02039534_usa_context
#define StartWidgetMotionDefault target_0200d75c
#define SetControlPositionAndRefresh target_0200ef44
#define SetWidgetValueAndAnimate target_02039324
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


 StartWidgetMotionDefault();
 SetControlPositionAndRefresh();
 SetWidgetValueAndAnimate();

void InitSceneFadeAnimation(s32 arg0) {
    SetControlPositionAndRefresh((void *) arg0, 0x1E, 0xC0);
    StartWidgetMotionDefault(arg0 + 0x24, 0U, -1, 0, 0x58, 0);
    StartWidgetMotionDefault(arg0 + 0x24, 0xCU, -1, 0, 0x58, 7);
    StartWidgetMotionDefault(arg0 + 0x24, 0x18U, -1, 0, 0, 0);
}

void SetGraphicsEditorPalette(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x23D0) = arg1;
    SetWidgetValueAndAnimate(arg0, arg1);
}

