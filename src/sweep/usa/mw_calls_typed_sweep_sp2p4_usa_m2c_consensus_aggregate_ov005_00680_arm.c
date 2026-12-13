/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceWhenTransferStepDone ov005_021fe778_usa_m2c_consensus_sweep_sp2p4_aggregate
#define InitializeTransferPromptLists ov005_021ffbb4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define gMpMgr target_021a2b34
#define IsChannelIdle target_0201dc28
#define HandleTransferPromptChoiceState target_021fe940
#define CloseTransferDialog target_021ff514
#define UpdateTransferChannelInfo target_021ff8f0
#define ResetTransferPromptState target_021ff934
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02204fa0;
extern void *gMpMgr;
s32 IsChannelIdle(void *);
s32 HandleTransferPromptChoiceState(void *, s32, s32, s32);
void CloseTransferDialog(void *, s32);
void UpdateTransferChannelInfo(void *);
void ResetTransferPromptState(void *);

void AdvanceWhenTransferStepDone(void *arg0) {
    if (HandleTransferPromptChoiceState(arg0, 1, 1, 0) == 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x168);
}

void InitializeTransferPromptLists(void *arg0) {
    ResetTransferPromptState(arg0);
    UpdateTransferChannelInfo(arg0);
    CloseTransferDialog(arg0, 0);
    if (IsChannelIdle(gMpMgr) == 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

