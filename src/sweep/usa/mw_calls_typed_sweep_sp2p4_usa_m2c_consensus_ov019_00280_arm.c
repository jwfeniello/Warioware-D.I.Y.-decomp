/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginEditorPanelReturnTransition ov019_02204da0_usa_m2c_consensus_sweep_sp2p4_byte
#define IsObjectFollowChainClear ov019_02206288_usa_m2c_consensus_sweep_sp2p4_natural
#define IsEditorFeatureUnlocked_RuleBitsSet ov019_022064a0_usa_m2c_consensus_sweep_sp2p4_natural
#define IsEditorFeatureUnlocked_RuleValue ov019_022065a0_usa_m2c_consensus_sweep_sp2p4_natural
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define CountActiveRuleEntries target_0202de40
#define CheckRuleBitsSet target_0202e3b4
#define IsRuleValueNonZero target_0202e504
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define InvalidateEditorListItems target_021fc764
#define StartEditorHeaderMotionShort target_02204e44
#define StartEditorHeaderMotionLong target_02204f40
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;
s32 CountActiveRuleEntries(s32);
s32 CheckRuleBitsSet(s32, s32, s32);
s32 IsRuleValueNonZero(s32, s32, s32, s32);
s32 target_02206288(void *, s32, s32);
u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void InvalidateEditorListItems(void *);
void StartEditorHeaderMotionShort(void *);
void StartEditorHeaderMotionLong(void *);

void BeginEditorPanelReturnTransition(void *arg0) {
    s32 temp_r0;
    s32 var_r5;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B730);
    var_r5 = 1;
    if (temp_r0 == 0) {
        var_r5 = 0;
    }
    if (temp_r0 == 1) {
        var_r5 = 0;
    }
    if (temp_r0 == 2) {
        var_r5 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
    StopSoundHandle_02005be0(((void *)arg0) + 0x29E0, 0);
    InvalidateEditorListItems(arg0);
    if (var_r5 != 0) {
        StartEditorHeaderMotionLong(arg0);
    } else {
        StartEditorHeaderMotionShort(arg0);
    }
    M2C_FIELD(arg0, u8 *, 0xED04) = (u8) ((M2C_FIELD(arg0, u8 *, 0xED04) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x2F44) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2F44) & ~1) | 1);
    PlaySoundEffect(((void *)arg0) + 0x29D8, 0xE0);
}

s32 IsObjectFollowChainClear(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r4;
    u32 temp_r0;

    temp_r4 = (arg2 * 0x2D0) + (M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xBB89);
    if (CountActiveRuleEntries(temp_r4) == 0) {
        return 0;
    }
    if (ClampUnsigned_021e389c(ReadRuleBits(temp_r4 + 0x3C, 4, 3), 0U, 1U) != 1) {
        return 1;
    }
    temp_r0 = ClampUnsigned_021e389c(ReadRuleBits(temp_r4 + 0x3C, 0xD, 4), 0U, 0xEU);
    if (temp_r0 == arg1) {
        return 0;
    }
    return target_02206288(arg0, arg1, (s32) temp_r0);
}

s32 IsEditorFeatureUnlocked_RuleBitsSet(void *arg0, s32 arg1, s32 arg2) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD(M2C_FIELD(&target_021cad24, void **, 0xB2C), u8 *, 0xE615) != 0) {
        return 1;
    }
    if ((target_021a2c24 == 4) && (CheckRuleBitsSet((s32) (M2C_FIELD(&target_021cad24, void **, 0xB2C) + 0xBB89), arg1, arg2) == 0)) {
        return 1;
    }
    return 0;
}

s32 IsEditorFeatureUnlocked_RuleValue(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD(M2C_FIELD(&target_021cad24, void **, 0xB2C), u8 *, 0xE615) != 0) {
        return 1;
    }
    if ((target_021a2c24 == 4) && (IsRuleValueNonZero((s32) (M2C_FIELD(&target_021cad24, void **, 0xB2C) + 0xBB89), arg1, arg2, arg3) == 0)) {
        return 1;
    }
    return 0;
}

