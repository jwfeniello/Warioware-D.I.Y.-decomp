/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScrollY main_0200f4f8_usa_m2c_consensus_integers_sweep_sp2p4_cast_implicit
#define UpdateWidgetScrollYMotion target_0200f3f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;

void UpdateWidgetScrollYMotion(void *, s16, s32, s16, s16);

void SetScrollY(void *arg0, s32 arg1) {
    UpdateWidgetScrollYMotion(arg0, 0, 0, 0, (0 - arg1));
}

