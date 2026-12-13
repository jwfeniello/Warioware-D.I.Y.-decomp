/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferSceneState ov005_021fd308_usa_m2c_consensus_sweep_sp2p4_aggregate
#define StartTransferChannelSession ov005_021fdbf0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define gScreens target_020c94f4
#define gMpMgr target_021a2b34
#define StartMpParentSession target_0201dce8
#define CountActiveChannelsFrom1 target_0201ddec
#define GetTransferModeIndex target_021ff568
#define IsTransferWidgetActive target_02202b54
#define ResetTransferFlags target_0201de74
#define QueueTransferProfileName target_021ff878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK gScreens;
extern M2C_UNK target_02204fa0;
extern void *gMpMgr;
s32 StartMpParentSession(void *, s32, s8);
s32 CountActiveChannelsFrom1(void *);
s32 GetTransferModeIndex(void *);
s32 IsTransferWidgetActive(void *);
void ResetTransferFlags(void *);
void QueueTransferProfileName(void *);

void ResetTransferSceneState(void *arg0) {
    M2C_FIELD(&gScreens, s32 *, 0x23C) = 0;
    M2C_FIELD(arg0, Copy2 *, 0x22e90) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

void StartTransferChannelSession(void *arg0) {
    void *temp_r4;

    if (IsTransferWidgetActive(arg0) == 0) {
        return;
    }
    temp_r4 = gMpMgr;
    if (M2C_FIELD(temp_r4, u8 *, 0x23C3) == 0) {
        StartMpParentSession(temp_r4, GetTransferModeIndex(arg0), 1);
        return;
    }
    if (CountActiveChannelsFrom1(temp_r4) == 0) {
        return;
    }
    ResetTransferFlags(temp_r4);
    QueueTransferProfileName(arg0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x660);
}

