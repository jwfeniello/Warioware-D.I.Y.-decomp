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

