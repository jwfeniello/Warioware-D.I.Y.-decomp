/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetWidgetAnimationForEditorMode ov017_021eef00_usa_m2c_stackargs_sweep_sp2p4_natural
#define SetEntryAnimation target_02011960
#define DynamicCast target_020b6384
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 target_020c0544;
extern s32 target_020c0588;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void SetEntryAnimation(void *, s32, s32);

void SetWidgetAnimationForEditorMode(void *arg0, void *arg1) {
    s16 temp_r0;
    void *var_r1;

    var_r1 = arg1;
    M2C_FIELD(var_r1, u8 *, 0x2C) = (u8) ((M2C_FIELD(var_r1, u8 *, 0x2C) & ~1) | 1);
    if (var_r1 != NULL) {
        var_r1 = (void *) DynamicCast((s32 *) var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 == NULL) {
        return;
    }
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x2C62);
    switch (temp_r0) {
    case 6:
        SetEntryAnimation(var_r1, 0, 1);
        return;
    case 7:
        SetEntryAnimation(var_r1, 0, 2);
        return;
    default:
        SetEntryAnimation(var_r1, 0, 0);
        return;
    }
}

