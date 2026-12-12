/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferTransitionIfWidgetActive ov005_021e5418_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define StartTransferPromptOption1 ov005_021e546c_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define StartTransferPromptOption2 ov005_021e54cc_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define QueueTransferRecordBuffers target_022024a8
#define HandleTransferPromptChoiceState target_021fe940
#define IsTransferWidgetActive target_02202b54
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
extern M2C_UNK target_02205fa0;
s32 HandleTransferPromptChoiceState(void *, s32, s32, s32);
s32 IsTransferWidgetActive(void *);
void QueueTransferRecordBuffers(void *, s32, s32, s32, u8);

void StartTransferTransitionIfWidgetActive(void *arg0) {
    if (IsTransferWidgetActive(arg0) != 0) {
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0xf8);
        QueueTransferRecordBuffers(arg0, 0, 1, 1, 1U);
    }
}

void StartTransferPromptOption1(void *arg0) {
    if (HandleTransferPromptChoiceState(arg0, 0, 1, 1) != 0) {
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0xf0);
        QueueTransferRecordBuffers(arg0, 1, 1, 1, 1U);
    }
}

void StartTransferPromptOption2(void *arg0) {
    if (HandleTransferPromptChoiceState(arg0, 0, 1, 1) != 0) {
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0xe8);
        QueueTransferRecordBuffers(arg0, 2, 1, 1, 1U);
    }
}

