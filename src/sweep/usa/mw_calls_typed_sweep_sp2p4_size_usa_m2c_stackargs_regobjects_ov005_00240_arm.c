/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTransferPromptChoice ov005_021ea75c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open_s
#define gNoCallback target_020bfc00
#define ClearTransferMenuRecords target_021ea880
#define SetTransferPromptCallback target_021fc004_a1051944562
#define ConfigureTransferTransition target_0220276c_a1051944562
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205ba0;
void ClearTransferMenuRecords(void *);

void HandleTransferPromptChoice(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x25EC);
    switch (temp_r1) {
    case 0:
        outgoing_0 = 1;
        outgoing_4 = 1;
        ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205ba0, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
        SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
        return;
    case 1:
        ClearTransferMenuRecords(arg0);
        return;
    }
}

