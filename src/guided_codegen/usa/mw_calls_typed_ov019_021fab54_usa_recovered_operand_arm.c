/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectSlotEditButtons ov019_021fab54_usa_recovered_operand
#define SetAnimationActive target_0200ee2c
#define IsObjectRuleSlotUsed target_02030a34
#define IsEditorFeatureUnlocked target_022063dc
#define IsEditorFeatureUnlocked_RuleBitsSet target_022064a0
#define SetEntryAnimation target_02011960
#define CloseControlIfOpen target_0200e4a4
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

struct Data_CloseControlIfOpen_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[27];
    u32 field_48;
};
struct Data_SetAnimationActive_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov019_021fab54_arg0 {
    u8 padding_0[11732];
    u8 field_2dd4;
    u8 padding_2dd5[166291];
    u32 field_2b768;
    s32 field_2b76c;
};
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;
s32 IsObjectRuleSlotUsed(void *, s32, s32);
s32 IsEditorFeatureUnlocked(void *);
s32 IsEditorFeatureUnlocked_RuleBitsSet(void *, s32, s32);
void CloseControlIfOpen(struct Data_CloseControlIfOpen_arg0 *);
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);

void RefreshObjectSlotEditButtons(struct Data_func_ov019_021fab54_arg0 *arg0) {
    void *temp_r4;
    s32 var_r6;
    s32 var_r5_2;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r5;
    s32 var_r1_6;
    s32 var_r1_5;
    s32 var_r1_4;
    s32 var_r1_2;
    s32 var_r1_3;
    s32 var_r1;
    s32 var_r0_2;
    s32 var_r0;
    s32 temp_r2_3;
    s32 temp_r2_2;
    s32 temp_r2;

    arg0->field_2dd4 = (arg0->field_2dd4 & ~1) | 1;
    temp_r4 = M2C_FIELD(&target_021cad24, void **, 0xB2C);
    if (IsObjectRuleSlotUsed(temp_r4, (s32) arg0->field_2b768, arg0->field_2b76c) == 0) {
        var_r5 = 1;
    } else {
        var_r5 = 0;
    }
    if (var_r5 == 0) {
        var_r6 = 1;
    } else {
        var_r6 = 0;
    }
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x318] + 0x2C00), var_r6);
    if ((var_r6 != 0) && (IsEditorFeatureUnlocked_RuleBitsSet(arg0, (s32) arg0->field_2b768, arg0->field_2b76c) == 0)) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x368] + 0x3000), var_r1);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0xD8] + 0x3400), IsEditorFeatureUnlocked_RuleBitsSet(arg0, (s32) arg0->field_2b768, arg0->field_2b76c));
    if ((var_r5 != 0) && (IsEditorFeatureUnlocked(arg0) == 0)) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x248] + 0x3400), var_r1_2);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x3B8] + 0x3400), 0);
    if ((var_r6 != 0) && (arg0->field_2b76c != 0)) {
        if ((IsEditorFeatureUnlocked(arg0) == 0) && (target_021a2c24 != 4)) {
            var_r1_3 = 1;
        } else {
            goto block_21;
        }
    } else {
block_21:
        var_r1_3 = 0;
    }
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x218] + 0x4400), var_r1_3);
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *) (&arg0->padding_0[0x218] + 0x4400), 0, 0);
    temp_r2 = arg0->field_2b76c;
    var_r5_2 = 0;
    if ((temp_r2 >= 2) && ((IsObjectRuleSlotUsed(temp_r4, (s32) arg0->field_2b768, temp_r2) != 0) || (IsObjectRuleSlotUsed(temp_r4, (s32) arg0->field_2b768, arg0->field_2b76c - 1) != 0))) {
        var_r5_2 = 1;
    }
    
var_r6_2 = 0; var_r0 = 0; temp_r2_2 = arg0->field_2b76c;if ((temp_r2_2 >= 1) && (temp_r2_2 <= 4)) {
        var_r0 = 1;
    }
    if ((var_r0 != 0) && ((IsObjectRuleSlotUsed(temp_r4, (s32) arg0->field_2b768, temp_r2_2) != 0) || (IsObjectRuleSlotUsed(temp_r4, (s32) arg0->field_2b768, arg0->field_2b76c + 1) != 0))) {
        var_r6_2 = 1;
    }
    
var_r7 = 0; var_r0_2 = 0; temp_r2_3 = arg0->field_2b76c;if ((temp_r2_3 >= 1) && (temp_r2_3 <= 4)) {
        var_r0_2 = 1;
    }
    if ((var_r0_2 != 0) && (IsObjectRuleSlotUsed(temp_r4, (s32) arg0->field_2b768, temp_r2_3) != 0) && (IsObjectRuleSlotUsed(temp_r4, (s32) arg0->field_2b768, arg0->field_2b76c + 1) == 0)) {
        var_r7 = 1;
    }
    if ((IsEditorFeatureUnlocked(arg0) == 0) && (var_r5_2 != 0)) {
        var_r1_4 = 1;
    } else {
        var_r1_4 = 0;
    }
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x388] + 0x4400), var_r1_4);
    if ((IsEditorFeatureUnlocked(arg0) == 0) && (var_r6_2 != 0)) {
        var_r1_5 = 1;
    } else {
        var_r1_5 = 0;
    }
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0xF8] + 0x4800), var_r1_5);
    if ((IsEditorFeatureUnlocked(arg0) == 0) && (var_r7 != 0)) {
        var_r1_6 = 1;
    } else {
        var_r1_6 = 0;
    }
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x268] + 0x4800), var_r1_6);
    CloseControlIfOpen((struct Data_CloseControlIfOpen_arg0 *) (&arg0->padding_0[0x3B8] + 0x3400));
    SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *) (&arg0->padding_0[0x158] + 0x15000), 0, 0);
}
