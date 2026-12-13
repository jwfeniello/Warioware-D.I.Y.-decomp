/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExecuteScriptCommand main_0204700c_usa_recovered_types
#define ConfigureScriptSceneEntry target_0204c908
#define ShowScriptChoice target_0204cac4
#define EndTutorialScript target_02046dc0
#define PopScriptCallStack target_0203502c
#define ScriptCallSubroutine target_020499a0
#define RunScriptCallFrame target_020499f8
#define gTutorialScript target_021cc990
#define IsTutorialScriptDone target_02034e88
#define ScriptCmdPlayAnimation target_020474e0
#define ScriptCmdWait target_020475ac
#define UpdateScriptPanelGuide target_020476d8
#define ScriptCmdMoveBalloonPanel target_02047860
#define ScriptCmdSelectMessage target_0204796c
#define ScriptCmdShowBalloonParts target_02047a08
#define UpdateSoundEditorPanelAnimation target_02047bac
#define ScriptCmdMoveControl target_02047db4
#define ScriptCmdMask target_02047e20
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
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

M2C_UNK PopScriptCallStack();
M2C_UNK ScriptCallSubroutine();
M2C_UNK RunScriptCallFrame();
/* The tutorial script interpreter's state. */
extern M2C_UNK gTutorialScript;
s32 IsTutorialScriptDone();
u8 ScriptCmdPlayAnimation();
u8 ScriptCmdWait();
u8 UpdateScriptPanelGuide();
u8 ScriptCmdMoveBalloonPanel();
u8 ScriptCmdSelectMessage();
u8 ScriptCmdShowBalloonParts();
u8 UpdateSoundEditorPanelAnimation();
u8 ScriptCmdMoveControl();
u8 ScriptCmdMask();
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
void EndTutorialScript();

/* Runs one command of the tutorial script for the event processor: each
 * operation number calls its handler with the processor (the handlers
 * read their operands from the interpreter state) and returns its result;
 * 0x26-0x28 return from, call and run subroutines, 0x36 makes the
 * processor wait, 0x24 just returns 1, 0x4B does nothing. 0, 0x4A and
 * unknown operations end the script (EndTutorialScript) if the
 * interpreter has finished. */
u8 ExecuteScriptCommand(EventProc *proc, u32 operation) {
    void *state = &gTutorialScript;
    u8 result;

    result = 0;
    switch (operation) {
    case 0x1:
        result = ScriptCmdPlayAnimation(proc);
        break;
    case 0x2:
        result = ScriptCmdWait(proc);
        break;
    case 0x3:
        result = UpdateScriptPanelGuide(proc);
        break;
    case 0x4:
        result = ScriptCmdMoveBalloonPanel(proc);
        break;
    case 0x5:
        result = ScriptCmdSelectMessage(proc);
        break;
    case 0x6:
        result = ScriptCmdShowBalloonParts(proc);
        break;
    case 0x7:
        result = UpdateSoundEditorPanelAnimation(proc);
        break;
    case 0x8:
        result = ScriptCmdMoveControl(proc);
        break;
    case 0x9:
        result = ScriptCmdMask(proc);
        break;
    case 0xA:
        result = ScriptCmdSetControlVisibility(proc, proc->mask);
        break;
    case 0xB:
        result = SetWindowCoordinates(proc);
        break;
    case 0xC:
        result = SetScriptWindowParameters(proc);
        break;
    case 0xD:
        result = MoveScriptWindow(proc);
        break;
    case 0xE:
        result = SelectScriptObjectAtPoint(proc);
        break;
    case 0xF:
        result = SetScriptSlotFlags(proc);
        break;
    case 0x10:
        result = ClearScriptObjectSlotFromArg(proc);
        break;
    case 0x11:
        result = target_020486d4(proc);
        break;
    case 0x12:
        result = ReadEntryFlagByte(proc);
        break;
    case 0x13:
        result = ScriptCmdSetObjectVisibleFlag(proc);
        break;
    case 0x14:
        result = ReadSlotCoordinates(proc);
        break;
    case 0x15:
        result = ScriptCmdWaitTouchInput(proc);
        break;
    case 0x16:
        result = ShowScriptMessage(proc);
        break;
    case 0x17:
        result = ShowScriptChoice(proc);
        break;
    case 0x18:
        result = ShowScriptChoice(proc);
        break;
    case 0x19:
        result = ScriptCmdCastObject(proc);
        break;
    case 0x1A:
        result = SetScriptFlag(proc);
        break;
    case 0x1B:
        result = PlayRecordedInput(proc);
        break;
    case 0x1C:
        result = PlayScriptedTouchGesture(proc);
        break;
    case 0x1D:
        result = ReadTouchSampleToScriptVariables(proc);
        break;
    case 0x1E:
        result = ReadSceneValuesToScriptVariables(proc);
        break;
    case 0x1F:
        result = ScriptResetVariableSlot(proc);
        break;
    case 0x20:
        result = InvokeScriptCallback(proc);
        break;
    case 0x22:
        result = ConfigureScriptSceneEntry(proc);
        break;
    case 0x21:
        result = ScriptInvokeCallback(proc);
        break;
    case 0x23:
        result = ConfigureScriptSceneEntry(proc);
        break;
    case 0x24:
        result = 1;
        break;
    case 0x25:
        result = JumpToScriptChoiceLabel(proc);
        break;
    case 0x27:
        ScriptCallSubroutine(proc);
        break;
    case 0x26:
        PopScriptCallStack(state);
        break;
    case 0x28:
        RunScriptCallFrame(proc);
        break;
    case 0x29:
        result = AssignScriptVariable(proc);
        break;
    case 0x2A:
        result = EvaluateIntegerCommand(proc);
        break;
    case 0x2B:
        result = BranchOnIntegerComparison(proc);
        break;
    case 0x2C:
        result = BranchOnInputState(proc);
        break;
    case 0x2D:
        result = BranchOnSlotState(proc);
        break;
    case 0x2E:
        result = BranchOnPointInSlot(proc);
        break;
    case 0x2F:
        result = BranchOnSceneValue_0204a148(proc);
        break;
    case 0x30:
        result = BranchOnSceneValue_0204a1ec(proc);
        break;
    case 0x31:
        result = BranchOnSceneValue_0204a290(proc);
        break;
    case 0x32:
        result = BranchOnSceneSelection(proc);
        break;
    case 0x33:
        result = BranchOnSceneValue_0204a410(proc);
        break;
    case 0x34:
        result = BranchOnSceneValue_0204a4b8(proc);
        break;
    case 0x35:
        result = BranchOnSceneValue_0204a560(proc);
        break;
    case 0x36:
        proc->waiting = 1;
        break;
    case 0x37:
        result = ScriptCmdCallEditorHandler57ac(proc);
        break;
    case 0x38:
        result = ScriptCmdCallEditorHandler5800(proc);
        break;
    case 0x39:
        result = target_0204a69c(proc);
        break;
    case 0x3A:
        result = PrepareScriptSceneData(proc);
        break;
    case 0x3B:
        result = DispatchSceneSlotCommand(proc);
        break;
    case 0x3C:
        result = RunTimedSceneAction(proc);
        break;
    case 0x3D:
        result = SetSceneOption(proc);
        break;
    case 0x3E:
        result = SetSceneScriptParameters(proc);
        break;
    case 0x3F:
        result = ApplyCommandAtPosition(proc);
        break;
    case 0x40:
        result = InitSoundEditorPanelControls(proc);
        break;
    case 0x41:
        result = ScriptCmdCallSoundHandler(proc);
        break;
    case 0x42:
        result = ScriptCmdCloseSceneMeter(proc);
        break;
    case 0x43:
        result = SetScriptSceneFlag(proc);
        break;
    case 0x44:
        result = ScriptCmdSetEditorFlag(proc);
        break;
    case 0x45:
        result = SetScriptControlVisibility(proc);
        break;
    case 0x46:
        result = GetScriptObjectMessage(proc);
        break;
    case 0x47:
        result = RunTimedSceneCommand(proc);
        break;
    case 0x48:
        result = ScriptCmdUpdateSceneControls(proc);
        break;
    case 0x49:
        result = ScriptCmdSetBooleanFlag(proc);
        break;
    case 0x4B: break;
    default:
    case 0x0:
    case 0x4A:
        if (IsTutorialScriptDone(state) != 0) {
            EndTutorialScript(proc);
        }
        break;
    }
    return result;
}
