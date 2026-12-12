/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateEditorPanelForMode ov019_02205014_usa_m2c_objects_sweep_sp2p4_args
#define PositionEditorList target_02203818
#define SetControlPositionAndRefresh target_0200ef44
#define ShowEditorItemList target_022036f0
#define ConfigureEditorCursor target_02203a44
#define ActivateEditorPanel_02203c30 target_02203c30
#define ActivateEditorPanel_02203d00 target_02203d00
#define ActivateEditorPanel_02203dd0 target_02203dd0
#define ActivateEditorPanel_02203ea0 target_02203ea0
#define PositionEditorSelectionList target_02203fc4
#define PositionEditorPanel_022041c0 target_022041c0
#define RestoreEditorModeControls target_022051d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK SetControlPositionAndRefresh();
M2C_UNK ShowEditorItemList();
M2C_UNK PositionEditorList();
M2C_UNK ConfigureEditorCursor();
extern M2C_UNK target_020bfc00;
extern s32 ActivateEditorPanel_02203c30();
extern s32 ActivateEditorPanel_02203d00();
extern s32 ActivateEditorPanel_02203dd0();
extern s32 ActivateEditorPanel_02203ea0();
extern s32 PositionEditorSelectionList();
extern s32 PositionEditorPanel_022041c0();
void RestoreEditorModeControls();

void ActivateEditorPanelForMode(void *arg0) {
    u32 temp_r0;

    SetControlPositionAndRefresh(arg0 + 0xEC00, 0, 0x93);
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x2B730);
    switch (temp_r0) {
    default:
        break;
    case 0x0:
        ShowEditorItemList(arg0);
        break;
    case 0x1:
    case 0x2:
        PositionEditorList(arg0);
        PositionEditorPanel_022041c0(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
        break;
    case 0x8:
    case 0x9:
    case 0xB:
    case 0x16:
    case 0x22:
    case 0x24:
    case 0x26:
    case 0x2C:
    case 0x2D:
    case 0x2F:
    case 0x33:
    case 0x34:
    case 0x36:
        ConfigureEditorCursor(arg0);
        break;
    case 0x3:
    case 0x4:
    case 0x1A:
    case 0x3A:
    case 0x3B:
        ActivateEditorPanel_02203dd0(arg0);
        break;
    case 0x5:
    case 0x6:
    case 0x7:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x19:
    case 0x1B:
    case 0x1E:
    case 0x20:
    case 0x21:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x32:
    case 0x39:
    case 0x3C:
    case 0x3D:
    case 0x3E:
        PositionEditorList(arg0);
        break;
    case 0x40:
        PositionEditorSelectionList(arg0);
        break;
    case 0x27:
    case 0x28:
    case 0x37:
        ActivateEditorPanel_02203c30(arg0);
        break;
    case 0x18:
    case 0x38:
    case 0x43:
        ActivateEditorPanel_02203d00(arg0);
        break;
    case 0x1F:
    case 0x25:
    case 0x31:
        ActivateEditorPanel_02203ea0(arg0);
        break;
    }
    RestoreEditorModeControls(arg0);
}

