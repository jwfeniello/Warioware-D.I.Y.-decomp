/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneWidgetMotion_ov022 ov022_021ea73c_usa_m2c_sweep_sp2p4_natural_o2p
#define StartWidgetMotionDefault target_0200d75c
#define SetControlVisibility target_0200ea20
#define ApplySpriteIfEnabled target_02005b84
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK ApplySpriteIfEnabled();
M2C_UNK StartWidgetMotionDefault();
M2C_UNK UpdateAnimationTimer();
M2C_UNK SetControlVisibility();

void UpdateSceneWidgetMotion_ov022(void *arg0) {
    s32 var_r8;

    var_r8 = 0;
    M2C_FIELD(arg0, s32 *, 0x44448) = 0;
    M2C_FIELD(arg0, s32 *, 0x4444C) = 0;
    do {
        SetControlVisibility((void *) ((var_r8 * 0x170) + (s32) (arg0 + 0x43744)), 0);
        var_r8 += 1;
    } while (var_r8 < 4);
    M2C_FIELD(arg0, s16 *, 0x442EC) = 0;
    M2C_FIELD(arg0, s16 *, 0x442EE) = 0;
    UpdateAnimationTimer(arg0 + 0x442FC);
    StartWidgetMotionDefault(arg0 + 0x442FC, 0U, 0xC, 0x140, 0x7F, 0);
    StartWidgetMotionDefault(arg0 + 0x442FC, 0xBU, 0xC, 0x140, 0x7F, 1);
    StartWidgetMotionDefault(arg0 + 0x442FC, 0x1EU, 0xC, 0xB4, 0x7F, 1);
    M2C_FIELD(arg0, u8 *, 0x44304) = (u8) (M2C_FIELD(arg0, u8 *, 0x44304) & ~2);
    SetControlVisibility(arg0 + 0x442D8, 1);
    ApplySpriteIfEnabled(arg0 + 0x411C8, 0x1B6);
}

