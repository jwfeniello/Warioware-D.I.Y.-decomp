/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferWorkerThread ov005_02203284_usa_nested
#define OS_CreateThread target_02093140
#define WakeThreadLocked target_020934dc
#define IsTransferPromptFinished target_02203400
#define ProcessTransferCompressionBuffer target_022032f0
#define ReleaseTransferBufferLock target_02203438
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

struct Data_OS_CreateThread_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[52];
    u32 field_3c;
    u8 padding_40[36];
    u32 field_64;
    u8 padding_68[4];
    u32 field_6c;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    u32 field_7c;
    u32 field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8c;
    u32 field_90;
    u32 field_94;
    u32 field_98;
    u32 field_9c;
    u32 field_a0;
    u8 padding_a4[12];
    u32 field_b0;
};
struct Data_WakeThreadLocked_arg0 {
    u8 padding_0[100];
    u32 field_64;
};
s32 OS_CreateThread(struct Data_OS_CreateThread_arg0 *, M2C_UNK *, s32, void *, s32, s32);
s32 WakeThreadLocked(struct Data_WakeThreadLocked_arg0 *);
s32 IsTransferPromptFinished(void *);
void ProcessTransferCompressionBuffer(void *);
void ReleaseTransferBufferLock(void *);

void StartTransferWorkerThread(void *arg0) {
    struct Node_4b27c { u8 prefix[2048]; u8 value; };
    struct Parent_4b27c { u8 prefix[307836]; struct Node_4b27c node; };

    s32 outgoing_4;
    s32 outgoing_0;

    IsTransferPromptFinished(arg0);
    ReleaseTransferBufferLock(arg0);
    M2C_FIELD(arg0, s8 *, 0x4BA7C) = 1;
    outgoing_0 = 0x800;
    outgoing_4 = 0x1E;
    OS_CreateThread(arg0 + 0x4B1BC, (s32 *) ProcessTransferCompressionBuffer, (s32) arg0, ((u8 *)((u8 *)&((struct Parent_4b27c *)arg0)->node + 2048)), outgoing_0, outgoing_4);
    WakeThreadLocked(arg0 + 0x4B1BC);
}

