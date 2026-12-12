/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTransferScreenLayout ov005_021e51f0_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define CloseTransferPromptAndTransition ov005_021e5c08_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenTransferPromptTransitionNoFlag ov005_021e5d38_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define StartTransferTransitionWithFlag ov005_021e61b4_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define ResetTransferSelectionPreview_Mode0 ov005_021e62a4_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetTransferPromptCallback target_021fc004_a1051944562
#define ConfigureTransferTransition target_0220276c_a1051944562
#define gNoCallback target_020bfc00
#define SetTransferSlotEnabled target_0220185c
#define ShowTransferModePanelLayout target_021fa784
#define CloseTransferDialog target_021ff514
#define ResetTransferPromptFields target_021fff00
#define SetTransferSelectionPreview target_02201e48
#define HideTransferPromptAndRestart target_021fbd50_a1051944562
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_022056a8;
extern M2C_UNK target_02205fe8;
extern M2C_UNK target_02205ff8;
extern M2C_UNK target_02206048;
extern M2C_UNK target_022060d0;
void ShowTransferModePanelLayout(void *, u32);
void CloseTransferDialog(void *, s32);
void ResetTransferPromptFields(void *);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void SetTransferSelectionPreview(void *, s32, s32, u32);

void InitTransferScreenLayout(void *arg0) {
    extern void HideTransferPromptAndRestart();
    s32 outgoing_0;

    ResetTransferPromptFields(arg0);
    ShowTransferModePanelLayout(arg0, 2U);
    SetTransferSlotEnabled(arg0, 0, 0, 0);
    SetTransferSlotEnabled(arg0, 0xC, 0, 0);
    outgoing_0 = 1;
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_022060d0, const Copy2 *, 0x0), outgoing_0);
}

void CloseTransferPromptAndTransition(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    CloseTransferDialog(arg0, 0);
    outgoing_0 = 1;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02206048, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void OpenTransferPromptTransitionNoFlag(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 0;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_022056a8, const Copy2 *, 0x0), 0U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void StartTransferTransitionWithFlag(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    M2C_FIELD(arg0, s8 *, 0x25DE) = 1;
    outgoing_0 = 1;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205ff8, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void ResetTransferSelectionPreview_Mode0(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    SetTransferSelectionPreview(arg0, 0, 0, 0U);
    outgoing_0 = 0;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205fe8, const Copy2 *, 0x0), 0U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

