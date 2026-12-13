/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferControlCallback_021f6774 ov005_021f6774_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define BeginTransferSelectionTransition target_021ef9ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_022063a0;
void BeginTransferSelectionTransition();

void SetTransferControlCallback_021f6774(s32 arg0) {
    BeginTransferSelectionTransition((void *) arg0, M2C_FIELD(&target_022063a0, const Copy2 *, 0x0));
}

