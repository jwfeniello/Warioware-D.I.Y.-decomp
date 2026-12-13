/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferProfileData ov005_021f969c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define UpdateTransferButtonPosition ov005_021f9818_usa_m2c_consensus_sweep_sp2p4_aggregate
#define HandleTransferPromptChoiceState target_021fe940
#define gNoCallback target_020bfc00
#define CheckTransferStatusIdle target_02201498
#define QueueTransferChannelRequest target_021ff5e0
#define QueueTransferChannelItem target_021ff694
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02204fa0;
extern void *target_021a2b90;
s32 HandleTransferPromptChoiceState(void *, s32, s32, s32);
s32 CheckTransferStatusIdle(void *);
void QueueTransferChannelRequest(void *, s32, void *, s32);
void QueueTransferChannelItem(void *, s32, void *, s32);

void QueueTransferProfileData(void *arg0) {
    if (HandleTransferPromptChoiceState(arg0, 0, 1, 1) == 0) {
        return;
    }
    QueueTransferChannelRequest(arg0, 0, target_021a2b90 + 0x68, 0xC);
    QueueTransferChannelItem(arg0, 0, target_021a2b90 + 0x80, 0xC);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x9c8);
}

void UpdateTransferButtonPosition(void *arg0) {
    if (HandleTransferPromptChoiceState(arg0, 0, 1, 1) == 0) {
        return;
    }
    if (CheckTransferStatusIdle(arg0) == 0) {
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x1b8);
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

