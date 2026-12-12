/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JumpToScriptChoiceLabel main_0204995c_usa_m2c
#define JumpToScriptLabel target_02034f04
#define ResolveScriptVariableOperandU8 target_0204c6d4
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


 JumpToScriptLabel();
 ResolveScriptVariableOperandU8();
extern M2C_UNK target_021cc990;
extern M2C_UNK target_021cc99c;

s32 JumpToScriptChoiceLabel(void *arg0) {
    u8 sp0;

    sp0 = 0;
    ResolveScriptVariableOperandU8(arg0, &sp0, &target_021cc99c);
    if (sp0 == 0xFF) {
        return 1;
    }
    JumpToScriptLabel(&target_021cc990, sp0, 0);
    return 0;
}

