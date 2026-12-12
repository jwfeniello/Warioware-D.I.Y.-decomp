/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetObjectAndPlaySound_A ov027_021dfc3c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetObjectAndPlaySound_B ov027_021dfee8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetObjectAndPlaySound_C ov027_021e00e8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ClearCallbacksAndSceneFlag ov027_021e08ec_usa_m2c_consensus_sweep_sp2p4_aggregate
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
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
void PlaySoundEffect(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

void ResetObjectAndPlaySound_A(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 0, 0);
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    PlaySoundEffect(arg0 + 0xD154, 0x39);
}

void ResetObjectAndPlaySound_B(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 0, 0);
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    PlaySoundEffect(arg0 + 0xD154, 0x39);
}

void ResetObjectAndPlaySound_C(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 0, 0);
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    PlaySoundEffect(arg0 + 0xD154, 0x39);
}

void ClearCallbacksAndSceneFlag(void *arg0, void *arg1) {
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, s8 *, 0xD19C) = 0;
}

