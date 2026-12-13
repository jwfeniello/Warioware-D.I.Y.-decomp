/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JumpToScriptChoiceLabel main_0204995c_usa_m2c
#define JumpToScriptLabel target_02034f04
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define gTutorialScript target_021cc990
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

 JumpToScriptLabel();
 ResolveScriptVariableOperandU8();
extern M2C_UNK gTutorialScript;
extern M2C_UNK target_021cc99c;

s32 JumpToScriptChoiceLabel(void *arg0) {
    u8 sp0;

    sp0 = 0;
    ResolveScriptVariableOperandU8(arg0, &sp0, &target_021cc99c);
    if (sp0 == 0xFF) {
        return 1;
    }
    JumpToScriptLabel(&gTutorialScript, sp0, 0);
    return 0;
}

