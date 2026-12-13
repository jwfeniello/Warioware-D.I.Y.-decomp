/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferPromptTransition_021f6c4c ov005_021f6c4c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SaveTransferSlotSettings ov005_021f7f50_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetTransferSlotEnabled target_0220185c
#define gNoCallback target_020bfc00
#define SaveTransferChanges target_021f8284
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferPromptCallback target_021fc004_a1051944562
#define ConfigureTransferTransition target_0220276c_a1051944562
#define HideTransferPromptAndRestart target_021fbd50_a1051944562
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205460;
extern M2C_UNK target_02205500;
void SaveTransferChanges(void *);
void ShowTransferModePanelLayout(void *, u32);
void SetTransferSlotEnabled(void *, s32, s32, s32);

void OpenTransferPromptTransition_021f6c4c(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 0;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205500, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void SaveTransferSlotSettings(void *arg0, s32 arg1) {
    extern void HideTransferPromptAndRestart();
    s32 outgoing_0;

    SaveTransferChanges(arg0);
    ShowTransferModePanelLayout(arg0, 7U);
    SetTransferSlotEnabled(arg0, 7, 0, 0);
    SetTransferSlotEnabled(arg0, 8, 0, 0);
    SetTransferSlotEnabled(arg0, 0xA, 0, 0);
    SetTransferSlotEnabled(arg0, 9, 0, 0);
    M2C_FIELD(arg0, u8 *, 0x3218) = (u8) (M2C_FIELD(arg0, u8 *, 0x3218) & ~1);
    outgoing_0 = 0;
    HideTransferPromptAndRestart(arg0, arg1, M2C_FIELD(&target_02205460, const Copy2 *, 0x0), outgoing_0);
}

