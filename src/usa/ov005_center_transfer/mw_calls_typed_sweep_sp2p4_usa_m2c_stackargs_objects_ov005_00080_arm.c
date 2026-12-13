/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferControlCallback_021e5400 ov005_021e5400_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetTransferControlCallback_021e5c5c ov005_021e5c5c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define StartPendingTransferPromptAction target_021fc0dc
#define StartTransferPromptAction target_021fc26c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02205590;
extern M2C_UNK target_02206040;
void StartPendingTransferPromptAction();
void StartTransferPromptAction();

void SetTransferControlCallback_021e5400(void *arg0) {
    StartTransferPromptAction(arg0, M2C_FIELD(&target_02205590, const Copy2 *, 0x0));
}

void SetTransferControlCallback_021e5c5c(s32 arg0) {
    StartPendingTransferPromptAction((void *) arg0, M2C_FIELD(&target_02206040, const Copy2 *, 0x0));
}

