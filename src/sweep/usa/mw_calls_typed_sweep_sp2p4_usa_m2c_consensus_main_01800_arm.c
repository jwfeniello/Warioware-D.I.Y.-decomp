/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateKeyboardPageArrows main_0203fe00_usa_m2c_consensus_sweep_sp2p4_natural
#define GetAbsoluteX target_0200eed4
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s16 GetAbsoluteX(void *);
void SetControlVisibility(void *, s32);

void UpdateKeyboardPageArrows(void *arg0) {
    s32 var_r1;
    s32 var_r1_2;

    if (GetAbsoluteX(arg0 + 0x8804) != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility(arg0 + 0x9254, var_r1);
    if (((M2C_FIELD(arg0, s32 *, 0x9998) - 1) * -0xD8) != GetAbsoluteX(arg0 + 0x8804)) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    SetControlVisibility(arg0 + 0x93C4, var_r1_2);
}

