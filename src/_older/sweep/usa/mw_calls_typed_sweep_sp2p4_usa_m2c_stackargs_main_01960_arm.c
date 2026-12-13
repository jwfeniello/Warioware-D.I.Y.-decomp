/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScriptPanelGuide main_020476d8_usa_m2c_stackargs_sweep_sp2p4_natural
#define SetControlVisibility target_0200ea20
#define SetPanelGuideModes target_02044d28
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define ClearFlag4AndUpdate target_02044c94
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern u32 target_021cc99c;
u8 ResolveScriptVariableOperandU8(void **, u8 *, u32 *);
void SetControlVisibility(void *, s32);
void ClearFlag4AndUpdate(void *);
void SetPanelGuideModes(void *, s32, s32, s32);

u8 UpdateScriptPanelGuide(void *arg0) {
    u8 sp0;

    if (M2C_FIELD(arg0, void **, 0x11C) != NULL) {
        sp0 = 0;
        ResolveScriptVariableOperandU8((void **) arg0, &sp0, &target_021cc99c);
        switch (sp0) {
        default:
            break;
        case 0:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 0);
            ClearFlag4AndUpdate(M2C_FIELD(arg0, void **, 0x11C));
            break;
        case 1:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            break;
        case 2:
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 1, 1, 1);
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            break;
        case 3:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 0, 1, 1);
            break;
        case 4:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 1, 1, 0);
            break;
        case 5:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 0, 1, 0);
            break;
        case 6:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 1, 0, 1);
            break;
        case 7:
            SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x1A8, 1);
            SetPanelGuideModes(M2C_FIELD(arg0, void **, 0x11C), 0, 0, 1);
            break;
        }
    }
    return 1U;
}

