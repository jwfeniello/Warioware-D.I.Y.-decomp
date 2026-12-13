/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptAndHideSlots ov005_021f17b0_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferPanelCallback target_021fbcd8
#define DisableAllTransferSlots target_0220193c
#define StartTransferPromptAnimation target_02202800
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK SetTransferPanelCallback();
M2C_UNK DisableAllTransferSlots();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205760;

void StartTransferPromptAndHideSlots(void *arg0) {
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    DisableAllTransferSlots(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205760, const Copy2 *, 0x0), 0);
}

