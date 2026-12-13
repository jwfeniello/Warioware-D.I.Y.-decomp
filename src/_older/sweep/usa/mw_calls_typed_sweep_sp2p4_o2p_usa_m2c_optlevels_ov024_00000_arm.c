/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScenePanelControlsVisibility ov024_021ef05c_usa_m2c_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK SetControlVisibility();

void SetScenePanelControlsVisibility(void *arg0) {
    s32 var_r7;

    SetControlVisibility(arg0 + 0x43048, 1);
    if (M2C_FIELD(arg0, s16 *, 0x42EA8) == 0xD) {
        SetControlVisibility(arg0 + 0x42D68, 0);
        if (M2C_FIELD(arg0, s16 *, 0x43018) == 0xD) {
            SetControlVisibility(arg0 + 0x42ED8, 0);
            return;
        }
        SetControlVisibility(arg0 + 0x42ED8, 1);
        return;
    }
    var_r7 = 0;
    do {
        SetControlVisibility((void *) ((var_r7 * 0x170) + (s32) (arg0 + 0x42D68)), 1);
        var_r7 += 1;
    } while (var_r7 < 3);
}

