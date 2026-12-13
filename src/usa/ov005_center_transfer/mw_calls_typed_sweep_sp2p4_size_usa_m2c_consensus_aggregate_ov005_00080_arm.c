/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferTransitionIfWidgetActive ov005_021e5418_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define StartTransferPromptOption1 ov005_021e546c_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define StartTransferPromptOption2 ov005_021e54cc_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define QueueTransferRecordBuffers target_022024a8
#define HandleTransferPromptChoiceState target_021fe940
#define IsTransferWidgetActive target_02202b54
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02205fa0;
s32 HandleTransferPromptChoiceState(void *, s32, s32, s32);
s32 IsTransferWidgetActive(void *);
void QueueTransferRecordBuffers(void *, s32, s32, s32, u8);

void StartTransferTransitionIfWidgetActive(void *arg0) {
    if (IsTransferWidgetActive(arg0) != 0) {
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0xf8);
        QueueTransferRecordBuffers(arg0, 0, 1, 1, 1U);
    }
}

void StartTransferPromptOption1(void *arg0) {
    if (HandleTransferPromptChoiceState(arg0, 0, 1, 1) != 0) {
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0xf0);
        QueueTransferRecordBuffers(arg0, 1, 1, 1, 1U);
    }
}

void StartTransferPromptOption2(void *arg0) {
    if (HandleTransferPromptChoiceState(arg0, 0, 1, 1) != 0) {
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0xe8);
        QueueTransferRecordBuffers(arg0, 2, 1, 1, 1U);
    }
}

