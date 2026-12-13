/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferProfileNameIfIdle ov005_021e4db0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gMpMgr target_021a2b34
#define GetTransferChannelMode target_0201dc78
#define GetChannelCurrentState target_0201e16c
#define IsTransferWidgetActive target_02202b54
#define QueueTransferProfileName target_021ff878
#define ResetTransferPromptState target_021ff934
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205fa0;
extern void *gMpMgr;
s32 GetTransferChannelMode(void *);
s32 GetChannelCurrentState(void *);
s32 IsTransferWidgetActive(void *);
void QueueTransferProfileName(void *);
void ResetTransferPromptState(void *);

void QueueTransferProfileNameIfIdle(void *arg0) {
    s32 temp_r0;
    s32 var_r4;
    void *temp_r5;

    if (IsTransferWidgetActive(arg0) == 0) {
        return;
    }
    var_r4 = 0;
    temp_r5 = gMpMgr;
    temp_r0 = GetTransferChannelMode(temp_r5);
    if ((temp_r0 != 2) && (temp_r0 != 3) && (temp_r0 != 4)) {

    } else {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        ResetTransferPromptState(arg0);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x5a0);
        return;
    }
    if (GetChannelCurrentState(temp_r5) == 0) {
        return;
    }
    QueueTransferProfileName(arg0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x178);
}

