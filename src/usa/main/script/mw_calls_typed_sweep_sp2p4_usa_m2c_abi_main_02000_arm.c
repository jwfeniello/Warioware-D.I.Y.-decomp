/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScriptVariableSlot main_02048db8_usa_m2c_abi_sweep_sp2p4_byte
#define ScriptCmdSaveCanvas main_0204a61c_usa_m2c_abi_sweep_sp2p4_natural
#define ScriptCmdRestoreCanvas main_0204a65c_usa_m2c_abi_sweep_sp2p4_natural
#define __dynamic_cast target_020b6384
#define SaveFrameBuffersToBackup target_021f57ac
#define RestoreFrameBuffersFromBackup target_021f5800
/* NAMES END */
#include "wwdiy/event_script.h"

int SaveFrameBuffersToBackup();
int RestoreFrameBuffersFromBackup();
extern int gTypeInfoCDisplayObject;
extern int gTypeInfoCGTGEditor;
void *__dynamic_cast();

/* The interpreter's variable `index`, null if there is none. */
EventScriptOperand *GetScriptVariableSlot(EventScriptState *script, unsigned int index) {
    if (index < EVENT_SCRIPT_VARIABLES) {
        return &script->variables[index];
    }
    return 0;
}

/* Script command 0x37 (SCRIPT_OP_SAVE_CANVAS): keeps the drawing of the
 * graphics editor, so that a demonstration can be undone. Returns 1 on
 * another screen. */
int ScriptCmdSaveCanvas(EventProc *proc) {
    void *editor;

    editor = proc->list.parent;
    if (editor != 0) {
        editor = __dynamic_cast(editor, &gTypeInfoCDisplayObject, &gTypeInfoCGTGEditor, DYNAMIC_CAST_NO_HINT);
    }
    if (editor == 0) {
        return 1;
    }
    SaveFrameBuffersToBackup();
    return 0;
}

/* Script command 0x38 (SCRIPT_OP_RESTORE_CANVAS): puts the drawing kept by
 * command 0x37 back. Returns 1 on another screen. */
int ScriptCmdRestoreCanvas(EventProc *proc) {
    void *editor;

    editor = proc->list.parent;
    if (editor != 0) {
        editor = __dynamic_cast(editor, &gTypeInfoCDisplayObject, &gTypeInfoCGTGEditor, DYNAMIC_CAST_NO_HINT);
    }
    if (editor == 0) {
        return 1;
    }
    RestoreFrameBuffersFromBackup();
    return 0;
}
