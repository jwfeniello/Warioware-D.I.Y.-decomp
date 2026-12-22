#include "wwdiy/event_script.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_lib_c_runtime.h"

int SaveFrameBuffersToBackup();
int RestoreFrameBuffersFromBackup();
extern int gTypeInfoCGTGEditor;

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
