/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScrollXY main_0200f558_usa_linear
#define UpdateWidgetScrollYMotion target_0200f3f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

extern void UpdateWidgetScrollYMotion(u32, u32, u32, u32, u32);

void SetScrollXY(void * arg0, s32 arg1) {
    UpdateWidgetScrollYMotion(((u32)arg0), 0, 0, ((s32)(((0 - arg1) << 0x10u)) >> 0x10u), arg1);
}

