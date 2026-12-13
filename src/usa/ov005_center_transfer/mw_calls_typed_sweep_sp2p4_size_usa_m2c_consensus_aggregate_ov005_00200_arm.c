/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreTransferStateWhenReady ov005_021e9228_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define QueueTransferChannelRequestFromBuffer ov005_021e9c50_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define HandleTransferChannelChoiceState target_021ffa80
#define GetTransferBuffer_0220298c target_0220298c
#define RestoreTransferState target_021e6ec4
#define QueueTransferChannelRequest target_021ff5e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;
s32 HandleTransferChannelChoiceState(void *, s32, s32, s32);
void * GetTransferBuffer_0220298c(void *, void **, s32 *);
void RestoreTransferState(void *);
void QueueTransferChannelRequest(void *, s32, void *, s32);

void RestoreTransferStateWhenReady(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x25B5) != 0) {
        M2C_FIELD(arg0, s32 *, 0x2618) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x28E7C), s32 *, 0x18);
    }
    if (HandleTransferChannelChoiceState(arg0, 1, 0, 0) == 0) {
        return;
    }
    RestoreTransferState(arg0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xd50);
}

void QueueTransferChannelRequestFromBuffer(void *arg0) {
    s32 sp0;
    void *temp_r2;

    if (HandleTransferChannelChoiceState(arg0, 1, 0, 0) != 0) {
        sp0 = 0;
        temp_r2 = GetTransferBuffer_0220298c(arg0, M2C_FIELD(arg0, void ***, 0x25B8), &sp0);
        M2C_FIELD(arg0, s32 *, 0x2614) = sp0;
        QueueTransferChannelRequest(arg0, 0, temp_r2, sp0);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xc90);
    }
}

