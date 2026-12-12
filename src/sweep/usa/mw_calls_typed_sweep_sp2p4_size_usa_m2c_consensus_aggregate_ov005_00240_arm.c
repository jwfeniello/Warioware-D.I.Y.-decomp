/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestMatchingTransferRecord ov005_021eae08_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define GetTransferContext_020263b8 target_020263b8
#define MatchTransferRecordFormat target_021deaa8
#define SetTransferRequest16C target_020267b0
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
extern M2C_UNK target_02204fa0;
extern s32 target_02203b74;
extern void *target_021a2b90;
s32 MatchTransferRecordFormat(void *, M2C_UNK *);
void SetTransferRequest16C(void **, s32, void *, s32);

void RequestMatchingTransferRecord(void *arg0) {
    s32 *temp_r4;
    void *temp_r5;

    temp_r4 = GetTransferContext_020263b8();
    temp_r5 = target_021a2b90 + 0x1BC8;
    if ((u32) M2C_FIELD(temp_r5, u32 *, 0xAC) > 0xD9U) {
        M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) = 0;
    } else if (MatchTransferRecordFormat(temp_r5, &target_02203b74) == 0) {
        M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) = 0;
    }
    if (M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) != 0) {
        SetTransferRequest16C((void **) temp_r4, (s32) temp_r5, target_021a2b90 + 0x1C78, 0xD9);
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xba8);
}

