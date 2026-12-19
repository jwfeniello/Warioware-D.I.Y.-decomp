/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdRunFile main_020499f8_usa_context
#define ScriptCmdCall main_020499a0_usa_context
#define ScriptCmdReleaseSlot main_02048680_usa_context
#define ScriptCmdWaitRelease main_02048dcc_usa_context
#define gTutorialScript target_021cc990
#define ReadScriptS32 target_0204ce94
#define CallTutorialFile target_02034fbc
#define ReleaseScriptSlot target_0204ca2c
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define GetInputStateByte811 target_020059e0
#define StartTutorialFile target_02034c58
#define StopTutorialScript target_02034e08
#define ReturnFromTutorialFile target_0203502c
/* NAMES END */
#include "wwdiy/event_script.h"

int GetInputStateByte811();        /* the pen was just lifted */
void StartTutorialFile();
void StopTutorialScript();
void CallTutorialFile();
void ReturnFromTutorialFile();
void ReleaseScriptSlot();
void ReadScriptS32();
extern int gTouchInput;
extern int GetTouchPosition();
extern EventScriptState gTutorialScript;
extern unsigned int gScriptOperands;

/* The touch record GetTouchPosition returns: x, y, pen down. */
#define TOUCH_DOWN(touch) (((unsigned short *)(touch))[2])

/* Script command 0x28 (SCRIPT_OP_RUN_FILE): runs file operand 0 in place
 * of the current one: inside a subroutine it returns first, else the whole
 * script starts over with the new file. Returns 1 if there is such a file. */
int ScriptCmdRunFile(EventProc *proc) {
    int file;

    file = 0;
    ReadScriptS32(proc, &file, &gScriptOperands);
    if (file < EVENT_SCRIPT_FILES) {
        if (gTutorialScript.depth > 0) {
            ReturnFromTutorialFile(&gTutorialScript);
            CallTutorialFile(&gTutorialScript, file);
        } else {
            StopTutorialScript(&gTutorialScript);
            StartTutorialFile(&gTutorialScript, file);
        }
        proc->flags |= 0x10;       /* EventProcBits.holdCommand: do not skip the new first command */
        return 1;
    }
    return 0;
}

/* Script command 0x27 (SCRIPT_OP_CALL): runs file operand 0 as a
 * subroutine; SCRIPT_OP_RETURN comes back. Returns 1 if there is such a
 * file. */
int ScriptCmdCall(EventProc *proc) {
    int file;

    file = 0;
    ReadScriptS32(proc, &file, &gScriptOperands);
    if (file >= EVENT_SCRIPT_FILES) {
        return 0;
    }
    CallTutorialFile(&gTutorialScript, file);
    proc->flags |= 0x10;           /* EventProcBits.holdCommand */
    return 1;
}

/* Script command 0x10 (SCRIPT_OP_RELEASE_SLOT): releases the control of
 * slot operand 0. Returns 1. */
int ScriptCmdReleaseSlot(EventProc *proc) {
    int slot;

    slot = 0;
    ReadScriptS32(proc, &slot, &gScriptOperands);
    if ((slot < 0) || (slot >= EVENT_PROC_SLOTS)) {
        return 1;
    }
    ReleaseScriptSlot((int)proc, slot);
    return 1;
}

/* Script command 0x15 (SCRIPT_OP_WAIT_RELEASE): waits until the pen is up,
 * then releases the control of slot operand 0 (0-3); in the frame the pen
 * is lifted the touch still goes through to the scene. Returns 0. */
int ScriptCmdWaitRelease(EventProc *proc) {
    int slot;
    int down;

    proc->waiting = 1;
    if (TOUCH_DOWN(GetTouchPosition(&gTouchInput)) != 0) {
        down = 1;
    } else {
        down = 0;
    }
    if (down != 0) {
        return 0;
    }
    slot = 0;
    ReadScriptS32(proc, &slot, &gScriptOperands);
    if ((slot >= 0) && (slot < EVENT_PROC_SLOTS - 1)) {
        ReleaseScriptSlot((int)proc, slot);
        if (GetInputStateByte811(&gTouchInput) != 0) {
            proc->list.flags21 = (unsigned char)(proc->list.flags21 & ~1);
        }
    }
    proc->waiting = 0;
    return 0;
}
