/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorBlendMode2 ov019_02204444_usa_m2c
#define SetEditorBlendMode1 ov019_022043e8_usa_m2c
#define IsNextRuleSlotIndex ov019_02206380_usa_m2c
#define IsCurrentEditorCellType ov019_02206328_usa_m2c
#define IsEditorRuleValueTwo ov019_02206610_usa_m2c
#define SetEditorControlByIndex ov019_02206510_usa_m2c
#define IsEditorFeatureUnlocked_ObjectRuleBits target_02206530
#define IsEditorFeatureUnlocked_RuleValue target_022065a0
#define CountActiveRuleEntries_0202dde8 target_0202dde8
#define CountActiveRuleEntries target_0202de40
#define IsObjectRuleBitsTwo target_0202e54c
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


 IsEditorFeatureUnlocked_ObjectRuleBits();
 IsEditorFeatureUnlocked_RuleValue();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;
s32 CountActiveRuleEntries_0202dde8();
s32 CountActiveRuleEntries();
s32 IsObjectRuleBitsTwo();

void SetEditorBlendMode2(void) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x14) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x4C) = 2;
}

void SetEditorBlendMode1(void) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x14) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x4C) = 1;
}

s32 IsNextRuleSlotIndex(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = CountActiveRuleEntries((M2C_FIELD(arg0, s32 *, 0x2B76C) * 0x78) + ((M2C_FIELD(arg0, s32 *, 0x2B768) * 0x2D0) + (M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xBB89)));
    if ((temp_r0 <= 6) && (arg1 == (temp_r0 + 6))) {
        return 1;
    }
    return 0;
}

s32 IsCurrentEditorCellType(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = CountActiveRuleEntries_0202dde8((M2C_FIELD(arg0, s32 *, 0x2B76C) * 0x78) + ((M2C_FIELD(arg0, s32 *, 0x2B768) * 0x2D0) + (M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xBB89)));
    if ((temp_r0 < 6) && (arg1 == temp_r0)) {
        return 1;
    }
    return 0;
}

s32 IsEditorRuleValueTwo(void) {
    if ((target_021a2c24 == 4) && (IsObjectRuleBitsTwo(M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xBB89) != 0)) {
        return 1;
    }
    return 0;
}

void SetEditorControlByIndex(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 < 6) {
        IsEditorFeatureUnlocked_ObjectRuleBits();
        return;
    }
    IsEditorFeatureUnlocked_RuleValue(arg0, arg1, arg2, arg3 - 6);
}

