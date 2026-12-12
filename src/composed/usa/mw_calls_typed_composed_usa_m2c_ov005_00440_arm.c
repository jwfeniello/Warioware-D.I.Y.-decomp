/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeTransferRecordChecksums ov005_021f2424_usa_m2c_composed
#define GetTransferBuffer_0220298c target_0220298c
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define ResetTransferStreamState target_0220348c
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_Call02022360 target_020267d0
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
M2C_UNK ComputeRecordChecksum();
M2C_UNK ComputeSaveRecordChecksum();
M2C_UNK ResetTransferStreamState();
extern M2C_UNK target_02204fa0;
s32 GetTransferContext_020263b8();
s32 Transfer_Call02022360();
s32 GetTransferBuffer_0220298c();

void ComputeTransferRecordChecksums(void *arg0) {
    struct {
        s32 sp0;
    } frame;

    s32 temp_r4;
    s32 var_r0;

    if (Transfer_Call02022360(GetTransferContext_020263b8(), 1) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    temp_r4 = GetTransferBuffer_0220298c(arg0, 0, NULL);
    ComputeRecordChecksum();
    ComputeSaveRecordChecksum(temp_r4);
    frame.sp0 = 0;
    ResetTransferStreamState(arg0, GetTransferBuffer_0220298c(arg0, 0, &frame.sp0), frame.sp0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x6e0);
}

