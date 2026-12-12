/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferWorkerCommands ov005_021f25d8_usa_pair_copy
#define GetTransferContext_020263b8 target_020263b8
#define GetCappedSceneCounter target_021f08d0
#define Call_QueueWorkerCommand1 target_02026814
#define Call_QueueWorkerCommand2 target_0202682c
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

struct Data_func_ov005_021f25d8_arg0 {
    u8 padding_0[9608];
    u32 field_2588;
    u32 field_258c;
};
M2C_UNK * GetTransferContext_020263b8(void);
extern M2C_UNK target_02203b08;
extern M2C_UNK target_02204fa0;
extern s32 target_02203b80;
extern void *target_021a2b90;
s32 Call_QueueWorkerCommand1(u32 *, M2C_UNK *, void *, s32, u8 *);
s32 Call_QueueWorkerCommand2(u32 *, M2C_UNK *, s32, void *, s32);
u32 GetCappedSceneCounter(s32);

void QueueTransferWorkerCommands(struct Data_func_ov005_021f25d8_arg0 *arg0) {
    s32 outgoing_0;
    volatile void *temp_r4;
    s32 *temp_r5;
    void *temp_r6;
    void *temp_r8;

    GetTransferContext_020263b8();
    M2C_FIELD(target_021a2b90, s8 *, 0x1D58) = 1;
    temp_r5 = GetTransferContext_020263b8();
    temp_r4 = target_021a2b90;
    temp_r6 = ((void *)temp_r4) + 0x1D74;
    M2C_FIELD(temp_r6, u32 *, 8) = GetCappedSceneCounter((s32) arg0);
    M2C_FIELD(target_021a2b90, M2C_UNK **, 0x8C0) = &target_02203b08;
    M2C_FIELD(target_021a2b90, s32 *, 0x8C4) = 0;
    temp_r8 = target_021a2b90;
    M2C_FIELD(temp_r8, s8 *, 0x8C8) = (s8) GetCappedSceneCounter((s32) arg0);
    if (M2C_FIELD(temp_r4, u8 *, 0x1D74) != 0) {
        outgoing_0 = 1;
        Call_QueueWorkerCommand2((u32 *) temp_r5, &target_02203b80, M2C_FIELD(temp_r6, s32 *, 4), target_021a2b90 + 0x8C0, outgoing_0);
    } else {
        outgoing_0 = ((void *)temp_r6) + 4;
        Call_QueueWorkerCommand1((u32 *) temp_r5, &target_02203b80, target_021a2b90 + 0x8C0, 1, (u8 *) outgoing_0);
    }
    {
        typedef struct { u32 x; u32 y; } Pair;
        *(Pair *)&(arg0->field_2588) = *(const Pair *)&(M2C_FIELD(&target_02204fa0, u32 *, 0x668));
    }
}
