/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferOptionMessage_Flag0 ov005_021ebad8_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowTransferOptionMessage_Flag1 ov005_021ebb3c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetupTransferModePanelText ov005_021ebd38_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetTransferDialogText target_021fc71c
#define RefreshTransferPanelEntrySprites target_02201b00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02205a70;
extern s32 gMessageBank;
extern s32 target_021a2bd8;
s8 * GetMessageString();
void SetTransferDialogText();
void RefreshTransferPanelEntrySprites();

void ShowTransferOptionMessage_Flag0(void *arg0, s32 arg1) {
    s32 var_r1;

    target_021a2bd8 = 0;
    RefreshTransferPanelEntrySprites(arg0, (void *) arg1, M2C_FIELD(&target_02205a70, const Copy2 *, 0x0));
    if (target_021a2bd8 == 0) {
        var_r1 = 0x70002;
    } else {
        var_r1 = 0x70003;
    }
    SetTransferDialogText(arg0, GetMessageString(&gMessageBank, var_r1), 0);
}

void ShowTransferOptionMessage_Flag1(void *arg0, s32 arg1) {
    s32 var_r1;

    target_021a2bd8 = 1;
    RefreshTransferPanelEntrySprites(arg0, (void *) arg1, M2C_FIELD(&target_02205a70, const Copy2 *, 0x0));
    if (target_021a2bd8 == 0) {
        var_r1 = 0x70002;
    } else {
        var_r1 = 0x70003;
    }
    SetTransferDialogText(arg0, GetMessageString(&gMessageBank, var_r1), 0);
}

void SetupTransferModePanelText(void *arg0, s32 arg1) {
    s32 var_r1;

    RefreshTransferPanelEntrySprites(arg0, (void *) arg1, M2C_FIELD(&target_02205a70, const Copy2 *, 0x0));
    if (target_021a2bd8 == 0) {
        var_r1 = 0x70002;
    } else {
        var_r1 = 0x70003;
    }
    SetTransferDialogText(arg0, GetMessageString(&gMessageBank, var_r1), 0);
}

