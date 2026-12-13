/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneEntrySlotPosition main_0204f5e0_usa_m2c
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetControlPositionAndRefresh();
 MoveWidgetToAbsolutePositionAlt();

void SetSceneEntrySlotPosition(s32 arg0, u16 arg1, M2C_UNK arg2, M2C_UNK arg3) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r7;
    s32 var_r8;

    if (arg1 == 0) {
        var_r7 = 0;
        do {
            temp_r0 = M2C_FIELD((arg0 + (var_r7 * 4)), s32 *, 0x10);
            if (temp_r0 != 0) {
                SetControlPositionAndRefresh(temp_r0, arg2, arg3);
            }
            var_r7 += 1;
        } while (var_r7 < 3);
        return;
    }
    var_r8 = 0;
    do {
        temp_r0_2 = M2C_FIELD((arg0 + (var_r8 * 4)), s32 *, 0x10);
        if (temp_r0_2 != 0) {
            MoveWidgetToAbsolutePositionAlt(temp_r0_2, arg2, arg3, arg1, 1);
        }
        var_r8 += 1;
    } while (var_r8 < 3);
}

