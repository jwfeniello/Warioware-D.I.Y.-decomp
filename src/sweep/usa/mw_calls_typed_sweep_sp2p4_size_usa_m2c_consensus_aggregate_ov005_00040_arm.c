/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptOption0 ov005_021e4ed4_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define StartTransferTransitionMode1 ov005_021e4f30_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define StartTransferTransitionMode2 ov005_021e4f84_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define HandleTransferChannelRefresh target_021e4e54
#define QueueTransferRecordBuffers target_022024a8
#define SetTransferChannelByte target_0220137c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02205fa0;
s32 HandleTransferChannelRefresh(void *);
s32 SetTransferChannelByte(void *);
void QueueTransferRecordBuffers(void *, s32, s32, s32, u8);

void StartTransferPromptOption0(void *arg0) {
    if (HandleTransferChannelRefresh(arg0) == 0) {
        SetTransferChannelByte(arg0);
        QueueTransferRecordBuffers(arg0, 0, 1, 1, 1U);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x168);
    }
}

void StartTransferTransitionMode1(void *arg0) {
    if (HandleTransferChannelRefresh(arg0) == 0) {
        QueueTransferRecordBuffers(arg0, 1, 1, 1, 1U);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x160);
    }
}

void StartTransferTransitionMode2(void *arg0) {
    if (HandleTransferChannelRefresh(arg0) == 0) {
        QueueTransferRecordBuffers(arg0, 2, 1, 1, 1U);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x158);
    }
}

