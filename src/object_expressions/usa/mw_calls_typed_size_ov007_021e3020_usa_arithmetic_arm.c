/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneControlsVisibility_021e3020 ov007_021e3020_usa_arithmetic
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK SetControlVisibility();

void SetSceneControlsVisibility_021e3020(s32 arg0) {
    s32 temp_r0_2;
    s32 temp_r1;
    s32 temp_r6;
    s32 var_r7;
    s32 var_r8;
    void *temp_r0;

    var_r7 = 0;
    do {
        temp_r0 = arg0 + (var_r7 * 4);
        var_r8 = 0;
loop_2:
        temp_r1 = var_r8 + (var_r7 * 4);
        if (var_r8 < (s32) (((s32) M2C_FIELD(temp_r0, s32 *, 0x11F40) >> 0xC) + 1)) {
            SetControlVisibility((temp_r1 * 0x170) + (arg0 + 0xCC14), 1);
        } else {
            SetControlVisibility((temp_r1 * 0x170) + (arg0 + 0xCC14), 0);
        }
        var_r8 += 1;
        if (var_r8 < 4) {
            goto loop_2;
        }
        var_r7 += 1;
        temp_r0_2 = M2C_FIELD(temp_r0, s32 *, 0x11F40) - 0x400;
        M2C_FIELD(temp_r0, s32 *, 0x11F40) = temp_r0_2;
        if (temp_r0_2 < 0) {
            M2C_FIELD(temp_r0, s32 *, 0x11F40) = 0;
        }
    } while (var_r7 < 5);
}

