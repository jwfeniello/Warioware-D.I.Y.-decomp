/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScriptEditorCursor main_02047a08_usa_recovered_operand
#define SetControlVisibility target_0200ea20
#define ReadScriptBoolean target_0204c52c
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define ShowEditorCursorAt target_02044cb0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK target_021cc998;
u8 ReadScriptBoolean(void **, u8 *, u32 *);
u8 ResolveScriptVariableOperandU8(void **, u8 *, u32 *);
void SetControlVisibility(void *, s32);
void ShowEditorCursorAt(void *, s16, s16);

u8 UpdateScriptEditorCursor(void *arg0) {
    u8 sp1;
    u8 sp0;
    s32 var_r1;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    void *temp_r1;

    if (M2C_FIELD(arg0, void **, 0x11C) == NULL) {
        return 1U;
    }
    u8 *table = (u8 *)&target_021cc998; sp1 = 0;
    sp0 = 0;
    ReadScriptBoolean((void **) arg0, &sp1, table + 4);
    ResolveScriptVariableOperandU8((void **) arg0, &sp0, table + 0xC);
    var_r1 = 0;
    var_r4 = 0;
    var_r5 = 0;
    var_r6 = 0;
    var_r7 = 0;
    switch (sp0) {
    default:
        break;
    case 0:
        var_r1 = 1;
        var_r4 = 1;
        var_r5 = 1;
        var_r6 = 1;
        var_r7 = 1;
        break;
    case 1:
        var_r1 = 1;
        break;
    case 2:
        var_r4 = 1;
        var_r5 = 1;
        break;
    case 3:
        var_r5 = 1;
        break;
    case 4:
        var_r6 = 1;
        break;
    case 5:
        var_r7 = 1;
        break;
    }
    if (var_r1 != 0) {
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x7A8, (s32) sp1);
    }
    if (var_r4 != 0) {
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x918, (s32) sp1);
    }
    if (var_r7 != 0) {
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x638, (s32) sp1);
    }
    if (var_r5 != 0) {
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0xA88, (s32) sp1);
    }
    if ((var_r6 != 0) && (sp1 != 0) && (temp_r1 = M2C_FIELD(arg0, void **, 0x120), (temp_r1 != NULL))) {
        ShowEditorCursorAt(M2C_FIELD(arg0, void **, 0x11C), (s16) ((s16) (M2C_FIELD(temp_r1, s16 *, 0x14) + M2C_FIELD(temp_r1, s16 *, 0x38)) + 0x10), (s16) ((s16) (M2C_FIELD(temp_r1, s16 *, 0x16) + M2C_FIELD(temp_r1, s16 *, 0x3A)) - 0x10));
    }
    return 1U;
}
