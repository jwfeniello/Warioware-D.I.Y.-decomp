/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateSoundCursorTowardSlot ov018_021f2be4_usa_switch_mode
#define SetAnimationIfChanged target_0200aa6c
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
void SetAnimationIfChanged(void *, s32);

void AnimateSoundCursorTowardSlot(void *arg0, void *arg1) {
    s16 temp_r1;
    s16 temp_r1_2;
    u32 temp_r1_3;
    u32 temp_r1_4;
    void *temp_r0;
    void *temp_r0_2;
    void *var_r0;
    s16 temp_r2;

    var_r0 = arg1;
    if (arg1 != NULL) {
        var_r0 = (void *) DynamicCast((s32 *) var_r0, &target_020c0544, &target_020c0588, -1);
    }
    temp_r2 = M2C_FIELD(arg1, s16 *, 0x14);
    temp_r1 = M2C_FIELD(((M2C_FIELD(arg0, s32 *, 0x209FC) * 0x170) + (s32) arg0), s16 *, 0x1B118);
    if (temp_r1 == temp_r2) {
        if (M2C_FIELD(arg0, s32 *, 0x1C5CC) == 1) {
            temp_r1_2 = M2C_FIELD(var_r0, s16 *, 0x140);
            temp_r1_3 = temp_r1_2 - 0x62;
            switch (temp_r1_3) {
            case 0:
            case 4:
            case 6:
                SetAnimationIfChanged(var_r0 + 0xC8, 0x64);
                break;
            case 1:
            case 5:
            case 7:
                SetAnimationIfChanged(var_r0 + 0xC8, 0x65);
                break;
                break;
            }
        } else {
            temp_r1_2 = M2C_FIELD(var_r0, s16 *, 0x140);
            temp_r1_4 = temp_r1_2 - 0x64;
            switch (temp_r1_4) {
            default:
                break;
            case 0:
            case 2:
            case 4:
                SetAnimationIfChanged(var_r0 + 0xC8, 0x62);
                return;
            case 1:
            case 3:
            case 5:
                SetAnimationIfChanged(var_r0 + 0xC8, 0x63);
                return;
            }
        }
    } else {
        if ((s32) temp_r2 < (s32) temp_r1) {
            M2C_FIELD(arg1, s16 *, 0x14) = (s16) (temp_r2 + 2);
            temp_r0 = var_r0 + 0xC8;
            if (M2C_FIELD(arg0, s32 *, 0x1C5CC) == 1) {
                SetAnimationIfChanged(temp_r0, 0x69);
                return;
            }
            SetAnimationIfChanged(temp_r0, 0x67);
            return;
        }
        if ((s32) temp_r2 <= (s32) temp_r1) {
            return;
        }
        M2C_FIELD(arg1, s16 *, 0x14) = (s16) (temp_r2 - 2);
        temp_r0_2 = var_r0 + 0xC8;
        if (M2C_FIELD(arg0, s32 *, 0x1C5CC) == 1) {
            SetAnimationIfChanged(temp_r0_2, 0x68);
            return;
        }
        SetAnimationIfChanged(temp_r0_2, 0x66);
    }
}
