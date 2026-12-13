/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndLevelStep main_02023524_usa_m2c_consensus_sweep_sp2p4_aggregate
#define TransferAssertFailed target_02020b8c
#define gNoCallback target_020bfc00
#define CommitQueuedStateTransitions target_02023464
#define MarkLevelCommit target_020234d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
void TransferAssertFailed(s32);
void CommitQueuedStateTransitions(u8 *);
void MarkLevelCommit(u8 *, s32, s32);

void EndLevelStep(u8 *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 0xF60) == 0) {
        TransferAssertFailed(0xEFC);
    }
    if (M2C_FIELD(arg0, s32 *, 0xF78) == 0) {
        TransferAssertFailed(0xEFD);
    }
    M2C_FIELD(arg0, Copy2 *, 0xf78) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg0, s8 *, 0xF65) = 0;
    MarkLevelCommit(arg0, arg1, 3);
    CommitQueuedStateTransitions(arg0);
}

