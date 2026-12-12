/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorOverlayControl ov017_021f7654_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetAnimationActive target_0200ee2c
#define StartSlideInFromLeft target_0200f3b4_a1051944562
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
void SetAnimationActive(void *, s32);

void ShowEditorOverlayControl(void *arg0) {
    extern void StartSlideInFromLeft();
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    void *var_r3;

    var_r3 = arg0;
    outgoing_0 = M2C_FIELD(&target_020bfc00, s32 *, 0);
    if (arg0 != NULL) {
        var_r3 = arg0 + 0x38;
    }
    outgoing_4 = M2C_FIELD(&target_020bfc00, s32 *, 4);
    StartSlideInFromLeft(arg0 + 0x99A0, 0x48, 8U, var_r3, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    SetAnimationActive(arg0 + 0x99A0, 0);
    M2C_FIELD(arg0, s8 *, 0x24C5) = 1;
}

