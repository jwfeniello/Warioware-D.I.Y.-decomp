/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferSaveRecord ov005_021e6d9c_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define QueueTransferRequestWhenReady ov005_021e7354_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define AdvanceIfTransferDoneState3 ov005_021e73bc_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define QueueTransferWhenReady ov005_021e7570_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define CheckTransferDoneAndFlag target_021fffb4
#define GetTransferBuffer_0220298c target_0220298c
#define QueueTransferChannelRequest target_021ff5e0
#define QueueTransferChannelItem target_021ff694
#define CheckTransferSecondaryDoneAndFlag target_021fffd8
#define IsTransferSlotIndexValid target_02201464
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;
s32 CheckTransferDoneAndFlag(void);
s32 CheckTransferSecondaryDoneAndFlag(void);
s32 IsTransferSlotIndexValid(void *);
void * GetTransferBuffer_0220298c(void *, void **, s32 *);
void ComputeRecordChecksum(void *);
void ComputeSaveRecordChecksum(void *);
void QueueTransferChannelRequest(void *, s32, void *, s32);
void QueueTransferChannelItem(void *, s32, void *, s32);

void QueueTransferSaveRecord(void *arg0) {
    s32 sp0;
    void *temp_r0;
    void *temp_r6;

    if ((CheckTransferDoneAndFlag() == 0) && (M2C_FIELD(M2C_FIELD(arg0, void **, 0x28E7C), s32 *, 0x10) == 3)) {
        sp0 = 0;
        temp_r6 = GetTransferBuffer_0220298c(arg0, M2C_FIELD(arg0, void ***, 0x25B8), &sp0);
        temp_r0 = GetTransferBuffer_0220298c(arg0, M2C_FIELD(arg0, void ***, 0x25B8), NULL);
        ComputeRecordChecksum(temp_r0);
        ComputeSaveRecordChecksum(temp_r0);
        QueueTransferChannelRequest(arg0, 0, temp_r6, sp0);
        M2C_FIELD(arg0, s32 *, 0x2614) = sp0;
        QueueTransferChannelItem(arg0, 0, arg0 + 0x25C4, 4);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x690);
    }
}

void QueueTransferRequestWhenReady(void *arg0) {
    if ((CheckTransferDoneAndFlag() == 0) && (M2C_FIELD(M2C_FIELD(arg0, void **, 0x28E7C), s32 *, 0x10) == 3)) {
        M2C_FIELD(arg0, s32 *, 0x25B8) = (s32) M2C_FIELD(arg0, s32 *, 0x25CC);
        QueueTransferChannelRequest(arg0, 0, arg0 + 0x25B8, 4);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xb48);
    }
}

void AdvanceIfTransferDoneState3(void *arg0) {
    if ((CheckTransferDoneAndFlag() == 0) && (M2C_FIELD(M2C_FIELD(arg0, void **, 0x28E7C), s32 *, 0x10) == 3)) {
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xf78);
    }
}

void QueueTransferWhenReady(void *arg0) {
    if ((CheckTransferSecondaryDoneAndFlag() == 0) && (M2C_FIELD(M2C_FIELD(arg0, void **, 0x28E7C), s32 *, 0x5C) == 3)) {
        if (IsTransferSlotIndexValid(arg0) == 0) {
            return;
        }
        QueueTransferChannelItem(arg0, 0, arg0 + 0x25B8, 4);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xf68);
    }
}

