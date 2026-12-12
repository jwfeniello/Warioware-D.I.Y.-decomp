/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExecuteScriptCommand main_0204700c_usa_recovered_types
#define ConfigureScriptSceneEntry target_0204c908
#define ShowScriptChoice target_0204cac4
#define PopScriptCallStack target_0203502c
#define ScriptCallSubroutine target_020499a0
#define RunScriptCallFrame target_020499f8
#define IsMenuStateIdle target_02034e88
#define ConfigureScriptAnimation target_020474e0
#define WaitForScriptConditions target_020475ac
#define UpdateScriptPanelGuide target_020476d8
#define MoveSceneScriptObject target_02047860
#define ScriptCmdSelectMessage target_0204796c
#define UpdateScriptEditorCursor target_02047a08
#define UpdateSoundEditorPanelAnimation target_02047bac
#define MoveScriptPanel target_02047db4
#define RunWindowTransition target_02047e20
#define SetWindowCoordinates target_020480cc
#define SetScriptWindowParameters target_02048130
#define MoveScriptWindow target_02048200
#define SelectScriptObjectAtPoint target_02048254
#define SetScriptSlotFlags target_02048528
#define ClearScriptObjectSlotFromArg target_02048680
#define ReadEntryFlagByte target_02048c1c
#define ScriptCmdSetObjectVisibleFlag target_02048c54
#define ReadSlotCoordinates target_02048cbc
#define ScriptCmdWaitTouchInput target_02048dcc
#define ShowScriptMessage target_02048e68
#define ScriptCmdCastObject target_02049064
#define SetScriptFlag target_02049104
#define PlayRecordedInput target_02049148
#define PlayScriptedTouchGesture target_020492b8
#define ReadTouchSampleToScriptVariables target_020495b0
#define ReadSceneValuesToScriptVariables target_020496b4
#define ScriptResetVariableSlot target_02049868
#define InvokeScriptCallback target_020498c0
#define ScriptInvokeCallback target_02049904
#define JumpToScriptChoiceLabel target_0204995c
#define AssignScriptVariable target_02049a80
#define EvaluateIntegerCommand target_02049b74
#define BranchOnIntegerComparison target_02049d00
#define BranchOnInputState target_02049e64
#define BranchOnSlotState target_02049f64
#define BranchOnPointInSlot target_0204a028
#define BranchOnSceneValue_0204a148 target_0204a148
#define BranchOnSceneValue_0204a1ec target_0204a1ec
#define BranchOnSceneValue_0204a290 target_0204a290
#define BranchOnSceneSelection target_0204a338
#define BranchOnSceneValue_0204a410 target_0204a410
#define BranchOnSceneValue_0204a4b8 target_0204a4b8
#define BranchOnSceneValue_0204a560 target_0204a560
#define ScriptCmdCallEditorHandler57ac target_0204a61c
#define ScriptCmdCallEditorHandler5800 target_0204a65c
#define PrepareScriptSceneData target_0204aebc
#define DispatchSceneSlotCommand target_0204b3d4
#define RunTimedSceneAction target_0204b594
#define SetSceneOption target_0204b69c
#define SetSceneScriptParameters target_0204b790
#define ApplyCommandAtPosition target_0204b83c
#define InitSoundEditorPanelControls target_0204b8f8
#define ScriptCmdCallSoundHandler target_0204bb98
#define ScriptCmdCloseSceneMeter target_0204bbd4
#define SetScriptSceneFlag target_0204bc70
#define ScriptCmdSetEditorFlag target_0204bce4
#define SetScriptControlVisibility target_0204bd54
#define GetScriptObjectMessage target_0204bdcc
#define RunTimedSceneCommand target_0204be90
#define ScriptCmdUpdateSceneControls target_0204bf48
#define ScriptCmdSetBooleanFlag target_0204bff0
#define ScriptCmdSetControlVisibility target_0204c4ec
#define ResetScriptSceneState target_02046dc0
#define ConstructWidget_0200dc94 target_0200dc94
#define SetControlVisibility target_0200ea20
#define ShowEditorCursorAt target_02044cb0
#define ReadScriptBoolean target_0204c52c
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define ClearTextRowBuffer target_0204645c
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
M2C_UNK ConstructWidget_0200dc94();
M2C_UNK SetControlVisibility();
M2C_UNK PopScriptCallStack();
M2C_UNK ShowEditorCursorAt();
M2C_UNK ScriptCallSubroutine();
M2C_UNK RunScriptCallFrame();
M2C_UNK ReadScriptBoolean();
M2C_UNK ResolveScriptVariableOperandU8();
extern M2C_UNK target_020c2244;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021cc990;
extern M2C_UNK target_021cc998;
s32 IsMenuStateIdle();
u8 ConfigureScriptAnimation();
u8 WaitForScriptConditions();
u8 UpdateScriptPanelGuide();
u8 MoveSceneScriptObject();
u8 ScriptCmdSelectMessage();
u8 UpdateScriptEditorCursor();
u8 UpdateSoundEditorPanelAnimation();
u8 MoveScriptPanel();
u8 RunWindowTransition();
u8 SetWindowCoordinates();
u8 SetScriptWindowParameters();
u8 MoveScriptWindow();
u8 SelectScriptObjectAtPoint();
u8 SetScriptSlotFlags();
u8 ClearScriptObjectSlotFromArg();
u8 target_020486d4();
u8 ReadEntryFlagByte();
u8 ScriptCmdSetObjectVisibleFlag();
u8 ReadSlotCoordinates();
u8 ScriptCmdWaitTouchInput();
u8 ShowScriptMessage();
u8 ScriptCmdCastObject();
u8 SetScriptFlag();
u8 PlayRecordedInput();
u8 PlayScriptedTouchGesture();
u8 ReadTouchSampleToScriptVariables();
u8 ReadSceneValuesToScriptVariables();
u8 ScriptResetVariableSlot();
u8 InvokeScriptCallback();
u8 ScriptInvokeCallback();
u8 JumpToScriptChoiceLabel();
u8 AssignScriptVariable();
u8 EvaluateIntegerCommand();
u8 BranchOnIntegerComparison();
u8 BranchOnInputState();
u8 BranchOnSlotState();
u8 BranchOnPointInSlot();
u8 BranchOnSceneValue_0204a148();
u8 BranchOnSceneValue_0204a1ec();
u8 BranchOnSceneValue_0204a290();
u8 BranchOnSceneSelection();
u8 BranchOnSceneValue_0204a410();
u8 BranchOnSceneValue_0204a4b8();
u8 BranchOnSceneValue_0204a560();
u8 ScriptCmdCallEditorHandler57ac();
u8 ScriptCmdCallEditorHandler5800();
u8 target_0204a69c();
u8 PrepareScriptSceneData();
u8 DispatchSceneSlotCommand();
u8 RunTimedSceneAction();
u8 SetSceneOption();
u8 SetSceneScriptParameters();
u8 ApplyCommandAtPosition();
u8 InitSoundEditorPanelControls();
u8 ScriptCmdCallSoundHandler();
u8 ScriptCmdCloseSceneMeter();
u8 SetScriptSceneFlag();
u8 ScriptCmdSetEditorFlag();
u8 SetScriptControlVisibility();
u8 GetScriptObjectMessage();
u8 RunTimedSceneCommand();
u8 ScriptCmdUpdateSceneControls();
u8 ScriptCmdSetBooleanFlag();
u8 ScriptCmdSetControlVisibility();
u8 ConfigureScriptSceneEntry();
u8 ShowScriptChoice();
void ClearTextRowBuffer();
void ResetScriptSceneState();

u8 ExecuteScriptCommand(void *arg0, u32 arg1) {
    void *menu_state = &target_021cc990;
    u8 var_r4;

    var_r4 = 0;
    switch (arg1) {
    case 0x1:
        var_r4 = ConfigureScriptAnimation();
        break;
    case 0x2:
        var_r4 = WaitForScriptConditions();
        break;
    case 0x3:
        var_r4 = UpdateScriptPanelGuide();
        break;
    case 0x4:
        var_r4 = MoveSceneScriptObject();
        break;
    case 0x5:
        var_r4 = ScriptCmdSelectMessage();
        break;
    case 0x6:
        var_r4 = UpdateScriptEditorCursor();
        break;
    case 0x7:
        var_r4 = UpdateSoundEditorPanelAnimation();
        break;
    case 0x8:
        var_r4 = MoveScriptPanel();
        break;
    case 0x9:
        var_r4 = RunWindowTransition();
        break;
    case 0xA:
        var_r4 = ScriptCmdSetControlVisibility(arg0, M2C_FIELD(arg0, s32 *, 0x124));
        break;
    case 0xB:
        var_r4 = SetWindowCoordinates();
        break;
    case 0xC:
        var_r4 = SetScriptWindowParameters();
        break;
    case 0xD:
        var_r4 = MoveScriptWindow();
        break;
    case 0xE:
        var_r4 = SelectScriptObjectAtPoint();
        break;
    case 0xF:
        var_r4 = SetScriptSlotFlags();
        break;
    case 0x10:
        var_r4 = ClearScriptObjectSlotFromArg();
        break;
    case 0x11:
        var_r4 = target_020486d4();
        break;
    case 0x12:
        var_r4 = ReadEntryFlagByte();
        break;
    case 0x13:
        var_r4 = ScriptCmdSetObjectVisibleFlag();
        break;
    case 0x14:
        var_r4 = ReadSlotCoordinates();
        break;
    case 0x15:
        var_r4 = ScriptCmdWaitTouchInput();
        break;
    case 0x16:
        var_r4 = ShowScriptMessage();
        break;
    case 0x17:
        var_r4 = ShowScriptChoice();
        break;
    case 0x18:
        var_r4 = ShowScriptChoice();
        break;
    case 0x19:
        var_r4 = ScriptCmdCastObject();
        break;
    case 0x1A:
        var_r4 = SetScriptFlag();
        break;
    case 0x1B:
        var_r4 = PlayRecordedInput();
        break;
    case 0x1C:
        var_r4 = PlayScriptedTouchGesture();
        break;
    case 0x1D:
        var_r4 = ReadTouchSampleToScriptVariables();
        break;
    case 0x1E:
        var_r4 = ReadSceneValuesToScriptVariables();
        break;
    case 0x1F:
        var_r4 = ScriptResetVariableSlot();
        break;
    case 0x20:
        var_r4 = InvokeScriptCallback();
        break;
    case 0x22:
        var_r4 = ConfigureScriptSceneEntry();
        break;
    case 0x21:
        var_r4 = ScriptInvokeCallback();
        break;
    case 0x23:
        var_r4 = ConfigureScriptSceneEntry();
        break;
    case 0x24:
        var_r4 = 1;
        break;
    case 0x25:
        var_r4 = JumpToScriptChoiceLabel();
        break;
    case 0x27:
        ScriptCallSubroutine();
        break;
    case 0x26:
        PopScriptCallStack(menu_state);
        break;
    case 0x28:
        RunScriptCallFrame();
        break;
    case 0x29:
        var_r4 = AssignScriptVariable();
        break;
    case 0x2A:
        var_r4 = EvaluateIntegerCommand();
        break;
    case 0x2B:
        var_r4 = BranchOnIntegerComparison();
        break;
    case 0x2C:
        var_r4 = BranchOnInputState();
        break;
    case 0x2D:
        var_r4 = BranchOnSlotState();
        break;
    case 0x2E:
        var_r4 = BranchOnPointInSlot();
        break;
    case 0x2F:
        var_r4 = BranchOnSceneValue_0204a148();
        break;
    case 0x30:
        var_r4 = BranchOnSceneValue_0204a1ec();
        break;
    case 0x31:
        var_r4 = BranchOnSceneValue_0204a290();
        break;
    case 0x32:
        var_r4 = BranchOnSceneSelection();
        break;
    case 0x33:
        var_r4 = BranchOnSceneValue_0204a410();
        break;
    case 0x34:
        var_r4 = BranchOnSceneValue_0204a4b8();
        break;
    case 0x35:
        var_r4 = BranchOnSceneValue_0204a560();
        break;
    case 0x36:
        M2C_FIELD(arg0, s8 *, 0xD5) = 1;
        break;
    case 0x37:
        var_r4 = ScriptCmdCallEditorHandler57ac();
        break;
    case 0x38:
        var_r4 = ScriptCmdCallEditorHandler5800();
        break;
    case 0x39:
        var_r4 = target_0204a69c();
        break;
    case 0x3A:
        var_r4 = PrepareScriptSceneData();
        break;
    case 0x3B:
        var_r4 = DispatchSceneSlotCommand();
        break;
    case 0x3C:
        var_r4 = RunTimedSceneAction();
        break;
    case 0x3D:
        var_r4 = SetSceneOption();
        break;
    case 0x3E:
        var_r4 = SetSceneScriptParameters();
        break;
    case 0x3F:
        var_r4 = ApplyCommandAtPosition();
        break;
    case 0x40:
        var_r4 = InitSoundEditorPanelControls();
        break;
    case 0x41:
        var_r4 = ScriptCmdCallSoundHandler();
        break;
    case 0x42:
        var_r4 = ScriptCmdCloseSceneMeter();
        break;
    case 0x43:
        var_r4 = SetScriptSceneFlag();
        break;
    case 0x44:
        var_r4 = ScriptCmdSetEditorFlag();
        break;
    case 0x45:
        var_r4 = SetScriptControlVisibility();
        break;
    case 0x46:
        var_r4 = GetScriptObjectMessage();
        break;
    case 0x47:
        var_r4 = RunTimedSceneCommand();
        break;
    case 0x48:
        var_r4 = ScriptCmdUpdateSceneControls();
        break;
    case 0x49:
        var_r4 = ScriptCmdSetBooleanFlag();
        break;
    case 0x4B: break;
    default:
    case 0x0:
    case 0x4A:
        if (IsMenuStateIdle(menu_state) != 0) {
            ResetScriptSceneState(arg0);
        }
        break;
    }
    return var_r4;
}
