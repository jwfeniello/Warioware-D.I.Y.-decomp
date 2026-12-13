/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferPromptControls ov005_021e527c_usa_m2c_stackargs_objects_sweep_sp2p4_both_s
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferSlotEnabled target_0220185c
#define SetControlVisibility target_0200ea20
#define DrawTransferPanelText target_021fc768
#define ShowTransferModeTilemap target_021fd338
#define CloseTransferDialog target_021ff514
#define SetTransferPromptEnabled target_02201bec
#define SetTransferWidgetAnimations target_022025a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205fa0;
void SetControlVisibility();
void ShowTransferModePanelLayout();
void DrawTransferPanelText();
void ShowTransferModeTilemap();
void CloseTransferDialog();
void SetTransferSlotEnabled();
void SetTransferPromptEnabled();
void SetTransferWidgetAnimations();

void SetTransferPromptControls(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 outgoing_24;
    s32 outgoing_20;
    s32 outgoing_1c;
    s32 outgoing_18;
    s32 outgoing_14;
    s32 outgoing_10;
    u8 outgoing_c;
    s32 outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;

    if (arg3 == 0) {
        if (arg1 != 0) {
            SetTransferPromptEnabled(arg0, 1, 0);
            M2C_FIELD(arg0, Copy2 *, 0x28d5c) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x128);
            SetTransferSlotEnabled(arg0, 1, 1, 0);
            M2C_FIELD(arg0, Copy2 *, 0x28d64) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x120);
            SetTransferSlotEnabled(arg0, 2, 1, 0);
            outgoing_0 = 0x70051;
            outgoing_4 = -1;
            outgoing_8 = 0x70050;
            outgoing_c = 1;
            outgoing_10 = M2C_FIELD(&target_02205fa0, s32 *, 0x118);
            outgoing_14 = M2C_FIELD(&target_02205fa0, s32 *, 0x11C);
            outgoing_18 = M2C_FIELD(&target_02205fa0, s32 *, 0x110);
            outgoing_1c = M2C_FIELD(&target_02205fa0, s32 *, 0x114);
            outgoing_20 = M2C_FIELD(&target_02204fa0, s32 *, 0x748);
            outgoing_24 = M2C_FIELD(&target_02204fa0, s32 *, 0x74C);
            ShowTransferModeTilemap(arg0, 0x70010, 0x7009F, 0x7004F, outgoing_0, outgoing_4, outgoing_8, outgoing_c, M2C_FIELD(&target_02205fa0, const Copy2 *, 0x118), M2C_FIELD(&target_02205fa0, const Copy2 *, 0x110), M2C_FIELD(&target_02204fa0, const Copy2 *, 0x748));
            if (arg2 != 0) {
                ShowTransferModePanelLayout(arg0, 4U);
            }
        } else if (arg2 == 0) {
            SetTransferWidgetAnimations(arg0, 0U);
            ShowTransferModePanelLayout(arg0, 2U);
            DrawTransferPanelText(arg0, 0);
            CloseTransferDialog(arg0, 0);
        }
        SetControlVisibility(arg0 + 0x93D4, arg1);
    }
}

