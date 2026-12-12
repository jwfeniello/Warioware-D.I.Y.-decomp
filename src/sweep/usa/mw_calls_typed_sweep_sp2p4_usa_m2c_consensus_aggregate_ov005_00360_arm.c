/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferRecordWorkerCommand ov005_021ef158_usa_m2c_consensus_sweep_sp2p4_aggregate
#define QueueTransferRecordCommands ov005_021ef1e0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define GetTransferRecordInPair target_021ed528
#define Call_QueueWorkerCommand1 target_02026814
#define Call_QueueWorkerCommand2 target_0202682c
#define Call_QueueWorkerCommand8 target_0202686c
#define GetTransferBuffer_0220298c target_0220298c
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
M2C_UNK * GetTransferContext_020263b8(void);
extern M2C_UNK target_02203b44;
extern M2C_UNK target_02203b50;
extern M2C_UNK target_02203b68;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205fa0;
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
extern s32 target_02203b5c;
extern u8 target_02203b20;
extern u8 target_02203b28;
extern void *target_021a2b90;
s32 Call_QueueWorkerCommand1(s32, M2C_UNK *, void *, s32, u8 *);
s32 Call_QueueWorkerCommand2(s32, M2C_UNK *, s32, void *, s32);
s32 Call_QueueWorkerCommand8(s32, void *, s32, s32, u8 *);
void * GetTransferRecordInPair(void *, s32, s32);
void * GetTransferBuffer_0220298c(void *, void **, s32 *);

void QueueTransferRecordWorkerCommand(void *arg0) {
    s32 *temp_r5;
    s32 temp_r6;
    void *temp_r0;

    temp_r5 = GetTransferContext_020263b8();
    temp_r0 = GetTransferRecordInPair(arg0, target_021a2b80, target_021a2bd0);
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x4B1B8);
    M2C_FIELD(temp_r0, s32 *, 0x14) = temp_r6;
    Call_QueueWorkerCommand8((s32) temp_r5, arg0 + 0x39FB4, temp_r6, 0, temp_r0 + 0x10);
    M2C_FIELD(arg0, s32 *, 0x2614) = temp_r6;
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x350);
}

void QueueTransferRecordCommands(void *arg0) {
    s32 sp4;
    s32 *temp_r4;
    void *temp_r0;
    void *temp_r5;

    GetTransferContext_020263b8();
    temp_r5 = GetTransferRecordInPair(arg0, target_021a2b80, target_021a2bd0);
    temp_r4 = GetTransferContext_020263b8();
    M2C_FIELD(target_021a2b90, M2C_UNK **, 0x8C0) = &target_02203b44;
    M2C_FIELD(target_021a2b90, s32 *, 0x8C4) = 6;
    M2C_FIELD(target_021a2b90, s32 *, 0x8C8) = 1;
    M2C_FIELD(target_021a2b90, u8 **, 0x8D0) = &target_02203b20;
    M2C_FIELD(target_021a2b90, s32 *, 0x8D4) = 2;
    M2C_FIELD(target_021a2b90, s32 *, 0x8D8) = (s32) target_021a2b80;
    M2C_FIELD(target_021a2b90, u8 **, 0x8E0) = &target_02203b28;
    M2C_FIELD(target_021a2b90, s32 *, 0x8E4) = 2;
    M2C_FIELD(target_021a2b90, s32 *, 0x8E8) = (s32) target_021a2bd0;
    M2C_FIELD(target_021a2b90, M2C_UNK **, 0x8F0) = &target_02203b68;
    M2C_FIELD(target_021a2b90, s32 *, 0x8F4) = 2;
    M2C_FIELD(target_021a2b90, s32 *, 0x8F8) = (s32) M2C_FIELD(temp_r5, s32 *, 0x10);
    sp4 = 0;
    temp_r0 = GetTransferBuffer_0220298c(arg0, (void **) target_021a2b80, &sp4);
    M2C_FIELD(target_021a2b90, M2C_UNK **, 0x900) = &target_02203b50;
    M2C_FIELD(target_021a2b90, s32 *, 0x904) = 8;
    M2C_FIELD(target_021a2b90, void **, 0x908) = temp_r0;
    M2C_FIELD(target_021a2b90, s32 *, 0x90C) = 0x100;
    if (M2C_FIELD(temp_r5, u8 *, 0) != 0) {
        Call_QueueWorkerCommand2((s32) temp_r4, &target_02203b5c, M2C_FIELD(temp_r5, s32 *, 4), target_021a2b90 + 0x8C0, 5);
    } else {
        Call_QueueWorkerCommand1((s32) temp_r4, &target_02203b5c, target_021a2b90 + 0x8C0, 5, temp_r5 + 4);
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x868);
}

