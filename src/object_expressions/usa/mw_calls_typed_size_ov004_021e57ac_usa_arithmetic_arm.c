/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuEntryButtons ov004_021e57ac_usa_arithmetic
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK ActivateButtonAndPlaySound();

void UpdateMenuEntryButtons(void *arg0) {
    s32 temp_r7;
    s32 var_r8;
    u32 temp_r0;

    var_r8 = 0;
    do {
        temp_r0 = M2C_FIELD((arg0 + (var_r8 * 4)), u32 *, 0x2BB4);
        switch (temp_r0) {
        default:
            break;
        case 0:
            ActivateButtonAndPlaySound(arg0, (var_r8 * 0x170) + (arg0 + 0x1B430), 0, 9, 0);
            ActivateButtonAndPlaySound(arg0, ((var_r8 + 0x21) * 0x170) + (arg0 + 0x1B430), 0, 0x20, 0);
            break;
        case 1:
            ActivateButtonAndPlaySound(arg0, (var_r8 * 0x170) + (arg0 + 0x1B430), 0, ((s32) (var_r8 + ((u32) (var_r8 >> 2) >> 0x1D)) >> 3) + 4, 0);
            ActivateButtonAndPlaySound(arg0, ((var_r8 + 0x21) * 0x170) + (arg0 + 0x1B430), 0, 0, 0);
            break;
        case 2:
            ActivateButtonAndPlaySound(arg0, (var_r8 * 0x170) + (arg0 + 0x1B430), 0, (s32) (var_r8 + ((u32) (var_r8 >> 2) >> 0x1D)) >> 3, 0);
            ActivateButtonAndPlaySound(arg0, ((var_r8 + 0x21) * 0x170) + (arg0 + 0x1B430), 0, 0, 0);
            break;
        case 3:
            ActivateButtonAndPlaySound(arg0, (var_r8 * 0x170) + (arg0 + 0x1B430), 0, 8, 0);
            ActivateButtonAndPlaySound(arg0, ((var_r8 + 0x21) * 0x170) + (arg0 + 0x1B430), 0, 0, 0);
            break;
        }
        var_r8 += 1;
    } while (var_r8 < 0x20);
}

