/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsEditorRuleConditionSet ov019_02206654_usa_m2c
#define IsRuleValueTwo target_0202e58c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;
s32 IsRuleValueTwo();

s32 IsEditorRuleConditionSet(void) {
    if ((target_021a2c24 == 4) && (IsRuleValueTwo(M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xBB89) != 0)) {
        return 1;
    }
    return 0;
}

