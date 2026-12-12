/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptAnim5840 ov005_021eef4c_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferRecordPromptAnimation ov005_021ef838_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
#define LoadTransferRecordData target_02202a90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK SetTransferPanelCallback();
M2C_UNK StartTransferPromptAnimation();
M2C_UNK LoadTransferRecordData();
extern M2C_UNK target_02205840;
extern M2C_UNK target_02206278;
extern M2C_UNK target_02206280;
extern M2C_UNK target_02206340;
extern s32 target_021a2b80;

void StartTransferPromptAnim5840(void *arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205840, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_02206340, const Copy2 *, 0x0));
}

void StartTransferRecordPromptAnimation(void *arg0) {
    LoadTransferRecordData(arg0, target_021a2b80, 1);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02206280, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_02206278, const Copy2 *, 0x0));
}

