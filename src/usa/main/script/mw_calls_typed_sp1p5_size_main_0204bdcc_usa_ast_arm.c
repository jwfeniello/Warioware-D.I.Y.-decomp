/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdWindowMessage main_0204bdcc_usa_ast
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetMessageWindowText target_02043ae4
#define ReadScriptS32 target_0204ce94
#define __dynamic_cast target_020b6384
/* NAMES END */
#include "wwdiy/event_script.h"

#define SCRIPT_NO_MESSAGE (-1)
extern int gMessageBank;
extern int GetMessageString();
extern int SetMessageWindowText();
extern int ReadScriptS32();
extern int __dynamic_cast();
extern int gTypeInfoCDisplayObject;
extern int gTypeInfoIMenuBase;
extern unsigned int gScriptOperands;

/* Script command 0x46 (SCRIPT_OP_WINDOW_MESSAGE): types message operand 0
 * in the scene's message window and waits until its text ended; -1 does
 * nothing. The shop's demos speak this way. Returns 0, or 1 when the
 * processor is not in a menu screen. The code after the last return is
 * kept: without it the compiler arranges the function differently. */
int ScriptCmdWindowMessage(EventProc *proc)
{
    int message;
    SceneBase *scene;

    scene = proc->list.parent;
    if (scene != 0) {
        scene = (SceneBase *)__dynamic_cast(scene, &gTypeInfoCDisplayObject, &gTypeInfoIMenuBase, DYNAMIC_CAST_NO_HINT);
    }
    if (scene == 0) {
        return 1;
    }
    message = 0;
    ReadScriptS32(proc, &message, &gScriptOperands);
    if (message != SCRIPT_NO_MESSAGE) {
        if (proc->waiting == 0) {
            proc->waiting = 1;
            SetMessageWindowText((int)MESSAGE_WINDOW_OF(scene), (int)GetMessageString((int)&gMessageBank, message));
        }
        if (MESSAGE_WINDOW_BITS(MESSAGE_WINDOW_OF(scene))->done == 0) {
            return 0;
        }
    }
    proc->waiting = 0;
    return 0;
    return 0;
    proc->waiting = 0;
}
