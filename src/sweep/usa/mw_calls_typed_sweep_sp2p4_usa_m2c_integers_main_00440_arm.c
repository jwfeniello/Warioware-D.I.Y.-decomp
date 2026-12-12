/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveSpriteToObjectPos main_0200f144_usa_m2c_integers_sweep_sp2p4_args_implicit
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;

extern s32 MoveWidgetToAbsolutePositionAlt();
s16 GetAbsoluteX();
s16 GetAbsoluteY();

void MoveSpriteToObjectPos(void *arg0, void *arg1, u16 arg2, s32 arg3) {
    s16 temp_r4;

    temp_r4 = GetAbsoluteX(arg1);
    MoveWidgetToAbsolutePositionAlt(arg0, temp_r4, GetAbsoluteY(arg1), arg2, arg3);
}

