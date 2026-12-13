/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferSelectionPreview_StoredMode ov005_021f9f98_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenTransferPromptTransitionAlt_021fa3e0 ov005_021fa3e0_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetTransferPromptCallback target_021fc004_a1051944562
#define ConfigureTransferTransition target_0220276c_a1051944562
#define gNoCallback target_020bfc00
#define SetTransferSelectionPreview target_02201e48
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_022051e8;
extern M2C_UNK target_02205878;
void SetTransferSelectionPreview(void *, s32, s32, u32);

void ResetTransferSelectionPreview_StoredMode(void *arg0, s32 arg1) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    SetTransferSelectionPreview(arg0, 0, 0, 0U);
    outgoing_0 = (s32) M2C_FIELD(arg0, u8 *, 0x2620);
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_022051e8, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void OpenTransferPromptTransitionAlt_021fa3e0(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 1;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205878, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

