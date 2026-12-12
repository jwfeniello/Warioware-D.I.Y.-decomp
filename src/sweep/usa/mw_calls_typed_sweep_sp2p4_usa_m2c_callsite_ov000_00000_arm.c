/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideControlsIfIndexBelowLimit ov000_021e13bc_usa_m2c_callsite_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void  SetControlVisibility(void *, s32, s32, s32);
void target_0200ea20(void *, s32);

void HideControlsIfIndexBelowLimit(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r3;

    temp_r3 = (s32) M2C_FIELD(arg0, s32 *, 0x9808) >> 0xC;
    if (M2C_FIELD(arg0, s32 *, 0x9810) != arg1) {
        return;
    }
    if (temp_r3 <= arg2) {
        return;
    }
    SetControlVisibility(((void *)arg0) + 0x9644, 0, arg2, temp_r3);
    target_0200ea20(((void *)arg0) + 0x9720, 0);
}

