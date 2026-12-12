/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferRetryQueueState ov005_021e7bc4_usa_m2c_consensus_size_composed
#define CheckTransferSecondaryDoneAndFlag target_021fffd8
#define CheckTransferRetryLimit target_0220139c
#define GetTransferBuffer_02202904 target_02202904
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

typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_02204fa0;
s32 CheckTransferSecondaryDoneAndFlag();
s32 CheckTransferRetryLimit();
void * GetTransferBuffer_02202904();
void QueueTransferChannelItem();

void TransferRetryQueueState(void *arg0) {
    struct {
        s32 sp0;
    } frame;


    if ((CheckTransferSecondaryDoneAndFlag() == 0) && (M2C_FIELD(M2C_FIELD(arg0, void **, 0x28E7C), s32 *, 0x5C) == 3)) {
        if (CheckTransferRetryLimit(arg0) != 0) {
            frame.sp0 = 0;
            QueueTransferChannelItem(arg0, 0, GetTransferBuffer_02202904(arg0, M2C_FIELD(arg0, void ***, 0x25B8), &frame.sp0), frame.sp0);
            M2C_FIELD(arg0, s32 *, 0x2614) = frame.sp0;
            M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xee8);
        }
    }
}

