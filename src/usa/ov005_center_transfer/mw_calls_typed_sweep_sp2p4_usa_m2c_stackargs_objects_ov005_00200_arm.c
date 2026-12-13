/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferControlCallback_021e8f1c ov005_021e8f1c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetTransferControlCallback_021e9320 ov005_021e9320_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define StartTransferTransitionWithSound target_021faf08
#define InitializeTransferPrompt target_021ffb5c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02205510;
extern M2C_UNK target_022063e8;
void StartTransferTransitionWithSound();
void InitializeTransferPrompt();

void SetTransferControlCallback_021e8f1c(s32 arg0) {
    StartTransferTransitionWithSound((void *) arg0, M2C_FIELD(&target_022063e8, const Copy2 *, 0x0));
}

void SetTransferControlCallback_021e9320(s32 arg0) {
    InitializeTransferPrompt((void *) arg0, M2C_FIELD(&target_02205510, const Copy2 *, 0x0));
}

