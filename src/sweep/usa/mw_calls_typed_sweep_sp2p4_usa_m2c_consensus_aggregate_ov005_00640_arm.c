/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferSceneState ov005_021fd308_usa_m2c_consensus_sweep_sp2p4_aggregate
#define StartTransferChannelSession ov005_021fdbf0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define StartChannelSession target_0201dce8
#define CountActiveChannelsFrom1 target_0201ddec
#define GetTransferModeIndex target_021ff568
#define IsTransferWidgetActive target_02202b54
#define ResetTransferFlags target_0201de74
#define QueueTransferProfileName target_021ff878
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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_02204fa0;
extern void *target_021a2b34;
s32 StartChannelSession(void *, s32, s8);
s32 CountActiveChannelsFrom1(void *);
s32 GetTransferModeIndex(void *);
s32 IsTransferWidgetActive(void *);
void ResetTransferFlags(void *);
void QueueTransferProfileName(void *);

void ResetTransferSceneState(void *arg0) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x23C) = 0;
    M2C_FIELD(arg0, Copy2 *, 0x22e90) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void StartTransferChannelSession(void *arg0) {
    void *temp_r4;

    if (IsTransferWidgetActive(arg0) == 0) {
        return;
    }
    temp_r4 = target_021a2b34;
    if (M2C_FIELD(temp_r4, u8 *, 0x23C3) == 0) {
        StartChannelSession(temp_r4, GetTransferModeIndex(arg0), 1);
        return;
    }
    if (CountActiveChannelsFrom1(temp_r4) == 0) {
        return;
    }
    ResetTransferFlags(temp_r4);
    QueueTransferProfileName(arg0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x660);
}

