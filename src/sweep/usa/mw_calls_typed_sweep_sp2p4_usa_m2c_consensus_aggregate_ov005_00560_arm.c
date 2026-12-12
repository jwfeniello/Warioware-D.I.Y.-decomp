/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferProfileData ov005_021f969c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define UpdateTransferButtonPosition ov005_021f9818_usa_m2c_consensus_sweep_sp2p4_aggregate
#define HandleTransferPromptChoiceState target_021fe940
#define CheckTransferStatusIdle target_02201498
#define QueueTransferChannelRequest target_021ff5e0
#define QueueTransferChannelItem target_021ff694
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
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

