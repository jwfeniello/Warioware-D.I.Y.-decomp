/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CycleGraphicsSubModeButton ov017_021ea8ec_usa_m2c_consensus_abi_sweep_sp2p4_byte
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define WrapValueToRange target_021e98b0
#define _s32_div_f target_020b3f68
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
extern u64 target_020b3f68_pair();
s32 _s32_div_f(s32, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, void *, s32, s32);
void WrapValueToRange(s32 *, s32, s32);
void target_021f0d50(void *, s32);

void CycleGraphicsSubModeButton(void *arg0, s32 arg1) {
    s32 temp_r6;

    M2C_FIELD(arg0, s32 *, 0x1DE38) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DE38) + 1);
    WrapValueToRange(((void *)arg0) + 0x1DE38, 0, 2);
    target_021f0d50(arg0, 0x38);
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x1DE38);
    ActivateButtonAndPlaySound(arg0, (void *) arg1, 0U, (SECOND_REG(target_020b3f68_pair(temp_r6 + 2, 3)) * 2) + 1, temp_r6);
    AnimatePromptTextFromTable(arg0, (void *) arg1, M2C_FIELD(arg0, s32 *, 0x1DE38), 0);
}

