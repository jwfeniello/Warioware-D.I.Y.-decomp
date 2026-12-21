#include "wwdiy/event_script.h"

typedef unsigned char u8;

int ReturnFromTutorialFile();
int ScriptCmdCall();
int ScriptCmdRunFile();
/* The tutorial script interpreter's state. */
extern int gTutorialScript;
int IsTutorialScriptDone();
u8 ScriptCmdFade();
u8 ScriptCmdWait();
u8 ScriptCmdPanel();
u8 ScriptCmdMoveBalloonPanel();
u8 ScriptCmdSelectMessage();
u8 ScriptCmdShowBalloonParts();
u8 ScriptCmdHand();
u8 ScriptCmdMoveHand();
u8 ScriptCmdMask();
u8 ScriptCmdMaskWindow();
u8 ScriptCmdMaskShape();
u8 ScriptCmdMoveMask();
u8 ScriptCmdHoldControl();
u8 ScriptCmdSlotFlags();
u8 ScriptCmdReleaseSlot();
u8 ScriptCmdWaitControl();
u8 ScriptCmdMissLabel();
u8 ScriptCmdBlockInput();
u8 ScriptCmdSlotPosition();
u8 ScriptCmdWaitRelease();
u8 ScriptCmdPrompt();
u8 ScriptCmdWaitPrompt();
u8 ScriptCmdTouchFlag();
u8 ScriptCmdPlayTouch();
u8 ScriptCmdPlayDrag();
u8 ScriptCmdReadTouch();
u8 ScriptCmdReadRect();
u8 ScriptCmdReadTrack();
u8 ScriptCmdCallback2F8();
u8 ScriptCmdLeave();
u8 ScriptCmdJump();
u8 ScriptCmdAssign();
u8 ScriptCmdCalculate();
u8 ScriptCmdIfCompare();
u8 ScriptCmdIfTouch();
u8 ScriptCmdIfSlot();
u8 ScriptCmdIfInSlot();
u8 ScriptCmdIfLayerCovered();
u8 ScriptCmdIfStampSelected();
u8 ScriptCmdIfEffectRunning();
u8 ScriptCmdIfPhrase();
u8 ScriptCmdIfPreviewWon();
u8 ScriptCmdIfMotionPreview();
u8 ScriptCmdIfRecordDrag();
u8 ScriptCmdSaveCanvas();
u8 ScriptCmdRestoreCanvas();
u8 ScriptCmdFinishWork();
u8 ScriptCmdPrepareWork();
u8 ScriptCmdLoadGuide();
u8 ScriptCmdMusic();
u8 ScriptCmdShowGuide();
u8 ScriptCmdStagePicture();
u8 ScriptCmdPulseControl();
u8 ScriptCmdEditorPanel();
u8 ScriptCmdRefreshInstruments();
u8 ScriptCmdPreviewRandom();
u8 ScriptCmdLockBars();
u8 ScriptCmdEditorFlag();
u8 ScriptCmdHideControl9208();
u8 ScriptCmdWindowMessage();
u8 ScriptCmdShopSpeaker();
u8 ScriptCmdEnterName();
u8 ScriptCmdBlockKeys();
u8 ScriptCmdShowMask();
u8 ScriptCmdChangeScene();
u8 ScriptCmdChoice();
void EndTutorialScript();

/* Runs one command of the tutorial script for the event processor: calls
 * the handler of the operation (enum EventScriptOp lists what each does and
 * its operands) and returns its result: 1 to go on with the next command
 * in this frame. The handlers read their operands from the interpreter's
 * state. The end of the file, and unknown operations, end the script's
 * work (EndTutorialScript) if the interpreter has finished. */
u8 ExecuteScriptCommand(EventProc *proc, unsigned int operation) {
    void *state = &gTutorialScript;
    u8 result;

    result = 0;
    switch (operation) {
    case SCRIPT_OP_FADE:
        result = ScriptCmdFade(proc);
        break;
    case SCRIPT_OP_WAIT:
        result = ScriptCmdWait(proc);
        break;
    case SCRIPT_OP_PANEL:
        result = ScriptCmdPanel(proc);
        break;
    case SCRIPT_OP_MOVE_PANEL:
        result = ScriptCmdMoveBalloonPanel(proc);
        break;
    case SCRIPT_OP_MESSAGE:
        result = ScriptCmdSelectMessage(proc);
        break;
    case SCRIPT_OP_BALLOON_PARTS:
        result = ScriptCmdShowBalloonParts(proc);
        break;
    case SCRIPT_OP_HAND:
        result = ScriptCmdHand(proc);
        break;
    case SCRIPT_OP_MOVE_HAND:
        result = ScriptCmdMoveHand(proc);
        break;
    case SCRIPT_OP_MASK:
        result = ScriptCmdMask(proc);
        break;
    case SCRIPT_OP_SHOW_MASK:
        result = ScriptCmdShowMask(proc, proc->mask);
        break;
    case SCRIPT_OP_MASK_WINDOW:
        result = ScriptCmdMaskWindow(proc);
        break;
    case SCRIPT_OP_MASK_SHAPE:
        result = ScriptCmdMaskShape(proc);
        break;
    case SCRIPT_OP_MOVE_MASK:
        result = ScriptCmdMoveMask(proc);
        break;
    case SCRIPT_OP_HOLD_CONTROL:
        result = ScriptCmdHoldControl(proc);
        break;
    case SCRIPT_OP_SLOT_FLAGS:
        result = ScriptCmdSlotFlags(proc);
        break;
    case SCRIPT_OP_RELEASE_SLOT:
        result = ScriptCmdReleaseSlot(proc);
        break;
    case SCRIPT_OP_WAIT_CONTROL:
        result = ScriptCmdWaitControl(proc);
        break;
    case SCRIPT_OP_MISS_LABEL:
        result = ScriptCmdMissLabel(proc);
        break;
    case SCRIPT_OP_BLOCK_INPUT:
        result = ScriptCmdBlockInput(proc);
        break;
    case SCRIPT_OP_SLOT_POSITION:
        result = ScriptCmdSlotPosition(proc);
        break;
    case SCRIPT_OP_WAIT_RELEASE:
        result = ScriptCmdWaitRelease(proc);
        break;
    case SCRIPT_OP_PROMPT:
        result = ScriptCmdPrompt(proc);
        break;
    case SCRIPT_OP_CHOICE_2:
        result = ScriptCmdChoice(proc);
        break;
    case SCRIPT_OP_CHOICE_3:
        result = ScriptCmdChoice(proc);
        break;
    case SCRIPT_OP_WAIT_PROMPT:
        result = ScriptCmdWaitPrompt(proc);
        break;
    case SCRIPT_OP_TOUCH_FLAG:
        result = ScriptCmdTouchFlag(proc);
        break;
    case SCRIPT_OP_PLAY_TOUCH:
        result = ScriptCmdPlayTouch(proc);
        break;
    case SCRIPT_OP_PLAY_DRAG:
        result = ScriptCmdPlayDrag(proc);
        break;
    case SCRIPT_OP_READ_TOUCH:
        result = ScriptCmdReadTouch(proc);
        break;
    case SCRIPT_OP_READ_RECT:
        result = ScriptCmdReadRect(proc);
        break;
    case SCRIPT_OP_READ_TRACK:
        result = ScriptCmdReadTrack(proc);
        break;
    case SCRIPT_OP_CALLBACK_2F8:
        result = ScriptCmdCallback2F8(proc);
        break;
    case SCRIPT_OP_REPLACE_SCENE:
        result = ScriptCmdChangeScene(proc);
        break;
    case SCRIPT_OP_LEAVE:
        result = ScriptCmdLeave(proc);
        break;
    case SCRIPT_OP_REQUEST_SCENE:
        result = ScriptCmdChangeScene(proc);
        break;
    case SCRIPT_OP_LABEL:
        result = 1;
        break;
    case SCRIPT_OP_JUMP:
        result = ScriptCmdJump(proc);
        break;
    case SCRIPT_OP_CALL:
        ScriptCmdCall(proc);
        break;
    case SCRIPT_OP_RETURN:
        ReturnFromTutorialFile(state);
        break;
    case SCRIPT_OP_RUN_FILE:
        ScriptCmdRunFile(proc);
        break;
    case SCRIPT_OP_ASSIGN:
        result = ScriptCmdAssign(proc);
        break;
    case SCRIPT_OP_CALCULATE:
        result = ScriptCmdCalculate(proc);
        break;
    case SCRIPT_OP_IF_COMPARE:
        result = ScriptCmdIfCompare(proc);
        break;
    case SCRIPT_OP_IF_TOUCH:
        result = ScriptCmdIfTouch(proc);
        break;
    case SCRIPT_OP_IF_SLOT:
        result = ScriptCmdIfSlot(proc);
        break;
    case SCRIPT_OP_IF_IN_SLOT:
        result = ScriptCmdIfInSlot(proc);
        break;
    case SCRIPT_OP_IF_LAYER_COVERED:
        result = ScriptCmdIfLayerCovered(proc);
        break;
    case SCRIPT_OP_IF_STAMP_SELECTED:
        result = ScriptCmdIfStampSelected(proc);
        break;
    case SCRIPT_OP_IF_EFFECT_RUNNING:
        result = ScriptCmdIfEffectRunning(proc);
        break;
    case SCRIPT_OP_IF_PHRASE:
        result = ScriptCmdIfPhrase(proc);
        break;
    case SCRIPT_OP_IF_PREVIEW_WON:
        result = ScriptCmdIfPreviewWon(proc);
        break;
    case SCRIPT_OP_IF_MOTION_PREVIEW:
        result = ScriptCmdIfMotionPreview(proc);
        break;
    case SCRIPT_OP_IF_RECORD_DRAG:
        result = ScriptCmdIfRecordDrag(proc);
        break;
    case SCRIPT_OP_PAUSE:
        proc->waiting = 1;
        break;
    case SCRIPT_OP_SAVE_CANVAS:
        result = ScriptCmdSaveCanvas(proc);
        break;
    case SCRIPT_OP_RESTORE_CANVAS:
        result = ScriptCmdRestoreCanvas(proc);
        break;
    case SCRIPT_OP_FINISH_WORK:
        result = ScriptCmdFinishWork(proc);
        break;
    case SCRIPT_OP_PREPARE_WORK:
        result = ScriptCmdPrepareWork(proc);
        break;
    case SCRIPT_OP_LOAD_GUIDE:
        result = ScriptCmdLoadGuide(proc);
        break;
    case SCRIPT_OP_MUSIC:
        result = ScriptCmdMusic(proc);
        break;
    case SCRIPT_OP_SHOW_GUIDE:
        result = ScriptCmdShowGuide(proc);
        break;
    case SCRIPT_OP_STAGE_PICTURE:
        result = ScriptCmdStagePicture(proc);
        break;
    case SCRIPT_OP_PULSE_CONTROL:
        result = ScriptCmdPulseControl(proc);
        break;
    case SCRIPT_OP_EDITOR_PANEL:
        result = ScriptCmdEditorPanel(proc);
        break;
    case SCRIPT_OP_REFRESH_INSTRUMENTS:
        result = ScriptCmdRefreshInstruments(proc);
        break;
    case SCRIPT_OP_PREVIEW_RANDOM:
        result = ScriptCmdPreviewRandom(proc);
        break;
    case SCRIPT_OP_LOCK_BARS:
        result = ScriptCmdLockBars(proc);
        break;
    case SCRIPT_OP_EDITOR_FLAG:
        result = ScriptCmdEditorFlag(proc);
        break;
    case SCRIPT_OP_HIDE_CONTROL_9208:
        result = ScriptCmdHideControl9208(proc);
        break;
    case SCRIPT_OP_WINDOW_MESSAGE:
        result = ScriptCmdWindowMessage(proc);
        break;
    case SCRIPT_OP_SHOP_SPEAKER:
        result = ScriptCmdShopSpeaker(proc);
        break;
    case SCRIPT_OP_ENTER_NAME:
        result = ScriptCmdEnterName(proc);
        break;
    case SCRIPT_OP_BLOCK_KEYS:
        result = ScriptCmdBlockKeys(proc);
        break;
    case SCRIPT_OP_NOP:
        break;
    default:
    case SCRIPT_OP_NONE:
    case SCRIPT_OP_END:
        if (IsTutorialScriptDone(state) != 0) {
            EndTutorialScript(proc);
        }
        break;
    }
    return result;
}
