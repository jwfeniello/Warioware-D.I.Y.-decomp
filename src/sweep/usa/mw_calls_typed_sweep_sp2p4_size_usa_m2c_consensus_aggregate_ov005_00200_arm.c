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

