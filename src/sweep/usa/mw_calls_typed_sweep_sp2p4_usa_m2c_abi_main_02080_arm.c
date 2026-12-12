/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneEntryChildVisibility main_0204f500_usa_m2c_abi_sweep_sp2p4_natural
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK SetControlVisibility();

void SetSceneEntryChildVisibility(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r0;

    if (arg1 < 0) {
        return;
    }
    if (arg1 >= 3) {
        return;
    }
    temp_r0 = M2C_FIELD((arg0 + (arg1 * 4)), void **, 0x10);
    if (temp_r0 == NULL) {
        return;
    }
    SetControlVisibility(temp_r0, arg2);
}

