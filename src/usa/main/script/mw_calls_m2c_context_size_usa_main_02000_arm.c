/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunScriptCallFrame main_020499f8_usa_context
#define ScriptCallSubroutine main_020499a0_usa_context
#define ClearScriptObjectSlotFromArg main_02048680_usa_context
#define ScriptCmdWaitTouchInput main_02048dcc_usa_context
#define gTutorialScript target_021cc990
#define ResolveScriptVariableOperandS32 target_0204ce94
#define PushScriptCallFrame target_02034fbc
#define ClearScriptObjectSlot target_0204ca2c
#define gTouchInput target_020c97d8
#define GetInputStateByte811 target_020059e0
#define StartTutorialFile target_02034c58
#define StopTutorialScript target_02034e08
#define PopScriptCallStack target_0203502c
#define GetTouchPosition target_020059b4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 GetInputStateByte811();
 StartTutorialFile();
 StopTutorialScript();
 PushScriptCallFrame();
 PopScriptCallStack();
 ClearScriptObjectSlot();
 ResolveScriptVariableOperandS32();
extern M2C_UNK gTouchInput;
extern s32 GetTouchPosition();
extern s32 gTutorialScript;
extern u32 target_021cc99c;

s32 RunScriptCallFrame(void *arg0) {
    s32 sp0;

    sp0 = 0;
    ResolveScriptVariableOperandS32((void **) arg0, &sp0, &target_021cc99c);
    if (sp0 < 0x56) {
        if ((s32) M2C_FIELD(&gTutorialScript, s32 *, 0xCC) > 0) {
            PopScriptCallStack(&gTutorialScript);
            PushScriptCallFrame(&gTutorialScript, sp0);
        } else {
            StopTutorialScript(&gTutorialScript);
            StartTutorialFile(&gTutorialScript, sp0);
        }
        M2C_FIELD(arg0, u8 *, 0xE4) = (u8) (M2C_FIELD(arg0, u8 *, 0xE4) | 0x10);
        return 1;
    }
    return 0;
}

s32 ScriptCallSubroutine(void *arg0) {
    s32 sp0;

    sp0 = 0;
    ResolveScriptVariableOperandS32((void **) arg0, &sp0, &target_021cc99c);
    if (sp0 >= 0x56) {
        return 0;
    }
    PushScriptCallFrame(&gTutorialScript, sp0);
    M2C_FIELD(arg0, u8 *, 0xE4) = (u8) (M2C_FIELD(arg0, u8 *, 0xE4) | 0x10);
    return 1;
}

s32 ClearScriptObjectSlotFromArg(void *arg0) {
    s32 sp0;

    sp0 = 0;
    ResolveScriptVariableOperandS32((void **) arg0, &sp0, &target_021cc99c);
    if ((sp0 < 0) || (sp0 >= 5)) {
        return 1;
    }
    ClearScriptObjectSlot((s32) arg0, sp0);
    return 1;
}

s32 ScriptCmdWaitTouchInput(void *arg0) {
    s32 sp0;
    s32 var_r0;

    M2C_FIELD(arg0, s8 *, 0xD5) = 1;
    if (M2C_FIELD(GetTouchPosition(&gTouchInput), u16 *, 4) != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return 0;
    }
    sp0 = 0;
    ResolveScriptVariableOperandS32((void **) arg0, &sp0, &target_021cc99c);
    if ((sp0 >= 0) && (sp0 < 4)) {
        ClearScriptObjectSlot((s32) arg0, sp0);
        if (GetInputStateByte811(&gTouchInput) != 0) {
            M2C_FIELD(arg0, u8 *, 0x21) = (u8) (M2C_FIELD(arg0, u8 *, 0x21) & ~1);
        }
    }
    M2C_FIELD(arg0, s8 *, 0xD5) = 0;
    return 0;
}

