/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectRadioButton main_02011cc8_usa_m2c_stackargs_sweep_sp2p4_byte
#define gTypeInfoCDisplayObject target_020c0544
#define typeinfo_CDisplayButton target_020c0594
#define NNS_G2dRestartCellAnimation target_02089b3c
#define __dynamic_cast target_020b6384
#define GetDisplayChild target_0201168c
#define SetEntryAnimation target_02011960
#define ResetRadioButtons target_02011d3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 gTypeInfoCDisplayObject;
extern s32 typeinfo_CDisplayButton;
s32 NNS_G2dRestartCellAnimation(void *);
s32 __dynamic_cast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void * GetDisplayChild(void *, u32);
void SetEntryAnimation(void *, s32, s32);
void ResetRadioButtons(void **);

void SelectRadioButton(void *arg0, s16 arg1) {
    s32 *temp_r0;
    s32 *var_r4;

    ResetRadioButtons((void **) arg0);
    M2C_FIELD(arg0, s16 *, 0xD8) = (s16) M2C_FIELD(arg0, s16 *, 0xD6);
    M2C_FIELD(arg0, s16 *, 0xD6) = arg1;
    if ((s32) M2C_FIELD(arg0, s16 *, 0xD6) < 0) {
        return;
    }
    temp_r0 = GetDisplayChild(arg0, (u32) arg1);
    var_r4 = temp_r0;
    if (var_r4 != NULL) {
        var_r4 = (s32 *) __dynamic_cast(temp_r0, &gTypeInfoCDisplayObject, &typeinfo_CDisplayButton, -1);
    }
    SetEntryAnimation(var_r4, 0, 0);
    NNS_G2dRestartCellAnimation(((void *)var_r4) + 0xE8);
}

