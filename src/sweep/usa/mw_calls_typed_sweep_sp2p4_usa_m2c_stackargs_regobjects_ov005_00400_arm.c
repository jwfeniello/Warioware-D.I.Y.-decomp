/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferPromptTransitionAlt_021f142c ov005_021f142c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenTransferPromptTransitionAlt_021f1768 ov005_021f1768_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenTransferPromptTransition_021f1aac ov005_021f1aac_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenTransferPromptTransition_021f1af8 ov005_021f1af8_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenTransferPromptTransitionAlt_021f1b44 ov005_021f1b44_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetTransferPromptCallback target_021fc004_a1051944562
#define ConfigureTransferTransition target_0220276c_a1051944562
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205258;
extern M2C_UNK target_02205548;
extern M2C_UNK target_02205730;
extern M2C_UNK target_02205738;

void OpenTransferPromptTransitionAlt_021f142c(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 1;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205258, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void OpenTransferPromptTransitionAlt_021f1768(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 1;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205258, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void OpenTransferPromptTransition_021f1aac(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 0;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205738, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void OpenTransferPromptTransition_021f1af8(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 0;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205730, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void OpenTransferPromptTransitionAlt_021f1b44(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 1;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205548, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

