/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptAction_021e9730 ov005_021e9730_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open_s
#define gNoCallback target_020bfc00
#define CheckTransferModeValid target_021ff718
#define ResetTransferPromptFields target_021fff00
#define SetTransferSelectionPreview target_02201e48
#define SetTransferPromptCallback target_021fc004_a1051944562
#define StartTransferPromptAction target_021fc26c_a1051944562
#define ConfigureTransferTransition target_0220276c_a1051944562
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205c90;
s32 CheckTransferModeValid(void *);
void ResetTransferPromptFields(void *);
void SetTransferSelectionPreview(void *, s32, s32, u32);

void StartTransferPromptAction_021e9730(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void StartTransferPromptAction();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    if (CheckTransferModeValid(arg0) != 0) {
        SetTransferSelectionPreview(arg0, 0, 0, 0U);
        outgoing_0 = 0;
        outgoing_4 = 1;
        ConfigureTransferTransition(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
        SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
        ResetTransferPromptFields(arg0);
        StartTransferPromptAction(arg0, M2C_FIELD(&target_02205c90, const Copy2 *, 0x0));
    }
}

