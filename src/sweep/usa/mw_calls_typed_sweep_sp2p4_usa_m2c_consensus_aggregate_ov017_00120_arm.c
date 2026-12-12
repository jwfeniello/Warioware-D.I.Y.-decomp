/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAnimationAndClearSceneFlag_021eec68 ov017_021eec68_usa_m2c_consensus_sweep_sp2p4_aggregate
#define OpenEditorSubPanelForMode ov017_021eeca0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define UpdateAnimationTimer target_0200d814
#define BuildRotatedStampImage target_021f0180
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
void UpdateAnimationTimer(void *);
void target_021efc38(void *, s32);
void BuildRotatedStampImage(void *, s32);
void target_021f0d50(void *, s32);

void ResetAnimationAndClearSceneFlag_021eec68(void *arg0, void *arg1) {
    M2C_FIELD(arg1, Copy2 *, 0xa4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    UpdateAnimationTimer(arg1 + 0x24);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

void OpenEditorSubPanelForMode(void *arg0, void *arg1) {
    s16 temp_r1;

    M2C_FIELD(arg1, Copy2 *, 0xa4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    temp_r1 = M2C_FIELD(arg0, s16 *, 0x2C62);
    switch (temp_r1) {
    case 6:
        BuildRotatedStampImage(arg0, 0x38);
        return;
    case 7:
        target_021f0d50(arg0, 0x38);
        return;
    default:
        target_021efc38(arg0, 0x38);
        return;
    }
}

