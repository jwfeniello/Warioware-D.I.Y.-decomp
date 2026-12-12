/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScriptPanelGuide main_020476d8_usa_m2c_abi_sweep_sp2p4_natural
#define SetControlVisibility target_0200ea20
#define SetPanelGuideModes target_02044d28
#define ClearFlag4AndUpdate target_02044c94
#define ResolveScriptVariableOperandU8 target_0204c6d4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK SetControlVisibility();
M2C_UNK ClearFlag4AndUpdate();
M2C_UNK SetPanelGuideModes();
M2C_UNK ResolveScriptVariableOperandU8();
extern M2C_UNK target_021cc99c;

u8 UpdateScriptPanelGuide(void *arg0) {
    u8 sp0;

    if (M2C_FIELD(arg0, void **, 0x11C) != NULL) {
        sp0 = 0;
        ResolveScriptVariableOperandU8(arg0, &sp0, &target_021cc99c);
        switch (sp0) {
        default:
            break;
        case 0:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 0U);
            ClearFlag4AndUpdate(M2C_FIELD(arg0, void **, 0x11C));
            break;
        case 1:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1U);
            break;
        case 2:
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 1, 1, 1);
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1U);
            break;
        case 3:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1U);
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 0, 1, 1);
            break;
        case 4:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1U);
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 1, 1, 0);
            break;
        case 5:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1U);
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 0, 1, 0);
            break;
        case 6:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1U);
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 1, 0, 1);
            break;
        case 7:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1U);
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 0, 0, 1);
            break;
        }
    }
    return 1U;
}

