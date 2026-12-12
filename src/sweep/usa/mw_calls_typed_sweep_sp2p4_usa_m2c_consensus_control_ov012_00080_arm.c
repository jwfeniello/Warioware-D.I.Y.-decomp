/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectCreationModeTab ov012_021e7b80_usa_m2c_consensus_control_sweep_sp2p4_default_last_6
#define SetSelectionAndStopAnim target_021e7c18
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_021a2bd4;
extern s32 target_021a2ca4;
extern s32 target_021a2ca8;
void SetSelectionAndStopAnim(void *, s32);

void SelectCreationModeTab(void *arg0) {
    s16 temp_r1;
    s32 var_r1;
    s32 var_r1_2;

    temp_r1 = M2C_FIELD(arg0, s16 *, 0x296A);
    switch (temp_r1) {
    case 0:
        if (target_021a2ca8 == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 2;
        }
        SetSelectionAndStopAnim(arg0, var_r1);
        return;
    case 1:
        SetSelectionAndStopAnim(arg0, 3);
        return;
    case 2:
        SetSelectionAndStopAnim(arg0, target_021a2ca4 + 4);
        return;
    case 3:
        if (target_021a2bd4 == 0) {
            var_r1_2 = 7;
        } else {
            var_r1_2 = 8;
        }
        SetSelectionAndStopAnim(arg0, var_r1_2);
        return;
    default:
        SetSelectionAndStopAnim(arg0, 0);
        return;
    }
}

