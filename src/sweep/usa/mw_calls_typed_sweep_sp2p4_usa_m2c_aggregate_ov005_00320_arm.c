/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferRecordCommand ov005_021ee530_usa_m2c_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define Call_QueueWorkerCommand2 target_0202682c
#define Transfer_Call02022360 target_020267d0
#define GetTransferRecordInPair target_021ed528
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
M2C_UNK Call_QueueWorkerCommand2();
extern M2C_UNK target_02203b44;
extern M2C_UNK target_02203b5c;
extern M2C_UNK target_02203b68;
extern M2C_UNK target_02205fa0;
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
extern s8 *target_021a2b90;
s32 GetTransferContext_020263b8();
s32 Transfer_Call02022360();
void * GetTransferRecordInPair();

void QueueTransferRecordCommand(void *arg0) {
    s32 temp_r4;
    s32 var_r0;
    void *temp_r0;

    if (Transfer_Call02022360(GetTransferContext_020263b8(), 1) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x490);
    temp_r4 = GetTransferContext_020263b8();
    temp_r0 = GetTransferRecordInPair(arg0, target_021a2b80, target_021a2bd0);
    M2C_FIELD(target_021a2b90, M2C_UNK **, 0x8C0) = &target_02203b44;
    M2C_FIELD(target_021a2b90, s32 *, 0x8C4) = 6;
    M2C_FIELD(target_021a2b90, s32 *, 0x8C8) = 0;
    M2C_FIELD(target_021a2b90, M2C_UNK **, 0x8D0) = &target_02203b68;
    M2C_FIELD(target_021a2b90, s32 *, 0x8D4) = 2;
    M2C_FIELD(target_021a2b90, s32 *, 0x8D8) = 0;
    Call_QueueWorkerCommand2(temp_r4, &target_02203b5c, M2C_FIELD(temp_r0, s32 *, 4), target_021a2b90 + 0x8C0, 2);
}

