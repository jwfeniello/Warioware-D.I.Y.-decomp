/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitTransferPanelTransitionStateB ov005_021e8e5c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ShowTransferStatusMessage ov005_021e915c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define QueueTransferBufferAndPrompt ov005_021e91b0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define AdvanceWhenTransferPanelTransitioned ov005_021e9290_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ClearCallbackWhenTransferChoiceDone ov005_021e92d0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetTransferPositionAndUpdate ov005_021e9338_usa_m2c_consensus_sweep_sp2p4_aggregate
#define QueueTransferRequestIfModeAllows_021e9b08 ov005_021e9b08_usa_m2c_consensus_sweep_sp2p4_aggregate
#define QueueTransferRequestIfReady ov005_021e9b50_usa_m2c_consensus_sweep_sp2p4_aggregate
#define HandleTransferChannelChoiceState target_021ffa80
#define RequestTransferChannelItem target_021ff748
#define IsTransferPanelTransitionComplete target_021fafc0
#define QueueTransferChannelRequest target_021ff5e0
#define IsTransferModeNot1Or2 target_021e8a3c
#define IsTransferWidgetActive target_02202b54
#define ResetTransferSelectionPreview_StoredMode target_021f9f98
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021c5d28;
extern M2C_UNK target_02204fa0;
s32 IsTransferModeNot1Or2(void *);
s32 IsTransferPanelTransitionComplete(void);
s32 HandleTransferChannelChoiceState(void *, s32, s32, s32);
s32 IsTransferWidgetActive(void *);
void ResetTransferSelectionPreview_StoredMode(void *, s32);
void QueueTransferChannelRequest(void *, s32, void *, s32);
void RequestTransferChannelItem(void *, s8);

void WaitTransferPanelTransitionStateB(void *arg0) {
    if (IsTransferPanelTransitionComplete() == 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void ShowTransferStatusMessage(void *arg0) {
    s8 var_r1;

    var_r1 = 9;
    if (M2C_FIELD(arg0, u8 *, 0x25B5) == 0) {
        var_r1 = 7;
    } else if (M2C_FIELD(arg0, s32 *, 0x25C4) == 0) {
        var_r1 = 8;
    }
    RequestTransferChannelItem(arg0, var_r1);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xd60);
}

void QueueTransferBufferAndPrompt(void *arg0) {
    if (IsTransferWidgetActive(arg0) == 0) {
        return;
    }
    if (HandleTransferChannelChoiceState(arg0, 1, 0, 1) == 0) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x25B5) != 0) {
        QueueTransferChannelRequest(arg0, 0, &target_021c5d28, 0x5B00);
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xd58);
}

void AdvanceWhenTransferPanelTransitioned(void *arg0) {
    if (IsTransferPanelTransitionComplete() == 0) {
        return;
    }
    RequestTransferChannelItem(arg0, 3);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xd48);
}

void ClearCallbackWhenTransferChoiceDone(void *arg0) {
    if (HandleTransferChannelChoiceState(arg0, 1, 0, 1) == 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void ResetTransferPositionAndUpdate(void *arg0) {
    M2C_FIELD(arg0, Copy2 *, 0x2560) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xd38);
    ResetTransferSelectionPreview_StoredMode(arg0, 0);
}

void QueueTransferRequestIfModeAllows_021e9b08(void *arg0) {
    if (IsTransferModeNot1Or2(M2C_FIELD(arg0, void **, 0x28E7C)) == 0) {
        return;
    }
    RequestTransferChannelItem(arg0, 1);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xca8);
}

void QueueTransferRequestIfReady(void *arg0) {
    if (HandleTransferChannelChoiceState(arg0, 1, 0, 1) == 0) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x25B8) = (s32) M2C_FIELD(arg0, s32 *, 0x25CC);
    QueueTransferChannelRequest(arg0, 0, arg0 + 0x25B8, 4);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xca0);
}

