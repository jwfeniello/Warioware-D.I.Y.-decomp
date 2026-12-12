/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuTransitionMessage ov004_021e4cbc_usa_recovered_types
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetMenuMessageTextExpanded target_02043ae4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 gMessageBank;
extern u8 target_021a2b5c;
extern u8 target_021a2b73;
s8 * GetMessageString(M2C_UNK *, s32);
void SetMenuMessageTextExpanded(void *, s32);

void ShowMenuTransitionMessage(void *arg0, u32 arg1) {
    s32 var_r1;
    s32 var_r2;

    switch (arg1) {
    case 0:
        switch (target_021a2b5c) {
        case 0:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x8016C));
            return;
        case 1:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x80167));
            return;
        case 2:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x80168));
            return;
        }
        break;
    case 1:
        SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x80000));
        return;
    case 2:
        switch (target_021a2b73) {
        case 0:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x80190));
            return;
        case 1:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x80192));
            return;
        case 2:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x80191));
            return;
        }
        break;
    case 5:
        var_r1 = 0;
        var_r2 = 0;
while (var_r2 < 0x20) { if (M2C_FIELD((arg0 + (var_r2 * 4)), s32 *, 0x2BB4) == 1) { var_r1 = 1; break; } var_r2++; }
        if (var_r1 != 0) {
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x800E6));
            return;
        }
        SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x800E5));
        return;
        return;
    default:
        return;
    }
}
