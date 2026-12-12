/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsEditorFeatureUnlocked_AnyRuleSet ov019_02206430_usa_m2c_context_sweep_sp2p4_natural
#define IsEditorFeatureUnlocked_ObjectRuleBits ov019_02206530_usa_m2c_context_sweep_sp2p4_natural
#define HasAnyRuleSet target_0202e370
#define IsObjectRuleBitsNonZero target_0202e4c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021cad24;
extern s32 HasAnyRuleSet();
extern s32 IsObjectRuleBitsNonZero();
extern s32 target_021a2c24;

s32 IsEditorFeatureUnlocked_AnyRuleSet(s32 arg0, s32 arg1) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD(M2C_FIELD(&target_021cad24, void **, 0xB2C), u8 *, 0xE615) != 0) {
        return 1;
    }
    if ((target_021a2c24 == 4) && (HasAnyRuleSet((s32) (M2C_FIELD(&target_021cad24, void **, 0xB2C) + 0xBB89), arg1) == 0)) {
        return 1;
    }
    return 0;
}

s32 IsEditorFeatureUnlocked_ObjectRuleBits(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD(M2C_FIELD(&target_021cad24, void **, 0xB2C), u8 *, 0xE615) != 0) {
        return 1;
    }
    if ((target_021a2c24 == 4) && (IsObjectRuleBitsNonZero((s32) (M2C_FIELD(&target_021cad24, void **, 0xB2C) + 0xBB89), arg1, arg2, arg3) == 0)) {
        return 1;
    }
    return 0;
}

