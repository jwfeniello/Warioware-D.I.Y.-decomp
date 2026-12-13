/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshTransferRecordList ov005_021f43c0_usa_m2c_bulk_sweep_sp2p4_value_0_init_17_4_s
#define SetTransferSelectionPreview target_02201e48
#define SetTransferSlotEnabled target_0220185c
#define CheckFlag20Condition target_02202898
#define SelectTransferRecordIndex target_021f5b2c
#define DecodeClampedDate target_021eff84
#define RefreshTransferPanelEntrySprites target_02201b00
#define OpenTransferRecordEntryPreview target_022021d4
#define RequestTransferPreviewRefresh target_022022b0
#define HideTransferPanelControls4 target_02202574
#define SetTransferDigitEditCursor target_02202e78
#define UpdateTransferNumberWidgets target_02202f1c
#define GetTransferColumn0BBC target_021f0bbc
#define GetTransferRecordSlotAtOffset target_021f5b68
#define GetTransferRecordActionValue target_021f5cd0
#define FindTransferRecordSlot target_02202ae0
#define GetTransferRecordByte target_021f5c58
#define GetTransferRecordData target_021f5bb4
#define gNoCallback target_020bfc00_a902
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK DecodeClampedDate();
M2C_UNK SetTransferSlotEnabled();
M2C_UNK RefreshTransferPanelEntrySprites();
M2C_UNK SetTransferSelectionPreview();
M2C_UNK OpenTransferRecordEntryPreview();
M2C_UNK RequestTransferPreviewRefresh();
M2C_UNK HideTransferPanelControls4();
M2C_UNK SetTransferDigitEditCursor();
M2C_UNK UpdateTransferNumberWidgets();
extern s8 *target_021a2b90;
s32 GetTransferColumn0BBC();
s32 GetTransferRecordSlotAtOffset();
s32 GetTransferRecordActionValue();
s32 CheckFlag20Condition();
s32 FindTransferRecordSlot();
u8 GetTransferRecordByte();
void * GetTransferRecordData();
void SelectTransferRecordIndex();

void RefreshTransferRecordList(void *arg0, s32 arg1) {
    extern const Copy2 gNoCallback;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 sp4;
    M2C_UNK var_r3;
    M2C_UNK var_r3_2;
    s32 var_r0;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    s32 var_r9;
    s32 var_r9_2;

    if ((arg1 != M2C_FIELD(target_021a2b90, s32 *, 0xF84)) || (arg1 == -1)) {
        var_r4 = -1;
        var_r5 = 0;
        var_r6 = 0;
        if (arg1 < 0) {
            SelectTransferRecordIndex(arg0, -1);
            HideTransferPanelControls4(arg0);
            M2C_FIELD(arg0, s32 *, 0x255C) = 0;
            goto block_13;
        }
        var_r4 = GetTransferRecordSlotAtOffset(arg0, arg1);
        if (var_r4 < (s32) M2C_FIELD(target_021a2b90, s32 *, 0xF9C)) {
            if (GetTransferRecordByte(arg0, var_r4) == 1) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            if (var_r0 != 0) {
                SelectTransferRecordIndex(arg0, arg1);
                RefreshTransferPanelEntrySprites(arg0, (arg1 * 0x170) + (s32) (arg0 + 0x14694), gNoCallback);
                if (M2C_FIELD(target_021a2b90, s32 *, 0xF64) == 1) {
                    sp10 = 0;
                    spC = 1;
                    sp8 = 1;
                    DecodeClampedDate(arg0, &sp10, &spC, &sp8, GetTransferColumn0BBC(arg0, var_r4));
                    if (sp10 != 0x7D0) {
                        var_r6 = 1;
                        SetTransferDigitEditCursor(arg0, (u8) spC, (u8) sp8);
                    }
                }
                var_r5 = GetTransferRecordActionValue(arg0, var_r4);
block_13:
                if ((s32) M2C_FIELD(target_021a2b90, s32 *, 0xF84) >= 0) {
                    var_r7 = 1;
                } else {
                    var_r7 = 0;
                }
                if ((var_r7 != 0) && (var_r5 == 0)) {
                    var_r9 = 1;
                } else {
                    var_r9 = 0;
                }
                if (CheckFlag20Condition(arg0) == 0) {
                    var_r3 = 1;
                } else {
                    var_r3 = 0;
                }
                SetTransferSlotEnabled(arg0, 0x10, var_r9, var_r3);
                if ((M2C_FIELD(target_021a2b90, s32 *, 0xF64) == 1) && (var_r7 != 0)) {
                    var_r9_2 = 1;
                } else {
                    var_r9_2 = 0;
                }
                if (CheckFlag20Condition(arg0) == 0) {
                    var_r3_2 = 1;
                } else {
                    var_r3_2 = 0;
                }
                SetTransferSlotEnabled(arg0, 0x11, var_r9_2, var_r3_2);
                M2C_FIELD(arg0, s32 *, 0x25CC) = 0;
                M2C_FIELD(arg0, s8 *, 0x25AB) = 0;
                RequestTransferPreviewRefresh(arg0);
                sp4 = 0;
                if ((var_r5 != 0) && (var_r4 >= 0) && (FindTransferRecordSlot(arg0, 0, GetTransferRecordData(arg0, var_r4), &sp4) != 0)) {
                    SetTransferSelectionPreview(arg0, 0, 1, 0);
                    OpenTransferRecordEntryPreview(arg0, 0, sp4, 4);
                } else {
                    if (var_r7 != 0) {
                        SetTransferSelectionPreview(arg0, 0, 1, 0);
                    }
                    SetTransferSelectionPreview(arg0, var_r7, 0, 3);
                }
                if ((M2C_FIELD(target_021a2b90, s32 *, 0xF64) == 1) && (var_r7 != 0) && (var_r6 != 0)) {
                    return;
                }
                UpdateTransferNumberWidgets(arg0, 0);
            }
        }
    }
}

