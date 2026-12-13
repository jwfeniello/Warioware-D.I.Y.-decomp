/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectRadioButton main_02011cc8_usa_m2c_abi_sweep_sp2p4_byte
#define ResetRadioButtons target_02011d3c
#define ResetNodeAndUpdate target_02089b3c
#define SetEntryAnimation target_02011960
#define GetDisplayChild target_0201168c
#define DynamicCast target_020b6384
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK ResetRadioButtons();
M2C_UNK ResetNodeAndUpdate();
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c0594;
extern s32 SetEntryAnimation();
void * GetDisplayChild();
void * DynamicCast();

void SelectRadioButton(void *arg0, s16 arg1) {
    void *temp_r0;
    void *var_r4;

    ResetRadioButtons();
    M2C_FIELD(arg0, s16 *, 0xD8) = (s16) M2C_FIELD(arg0, s16 *, 0xD6);
    M2C_FIELD(arg0, s16 *, 0xD6) = arg1;
    if ((s32) M2C_FIELD(arg0, s16 *, 0xD6) < 0) {
        return;
    }
    temp_r0 = GetDisplayChild(arg0, (u32) arg1);
    var_r4 = temp_r0;
    if (var_r4 != NULL) {
        var_r4 = DynamicCast(temp_r0, &target_020c0544, &target_020c0594, -1);
    }
    SetEntryAnimation(var_r4, 0, 0);
    ResetNodeAndUpdate(((void *)var_r4) + 0xE8);
}

