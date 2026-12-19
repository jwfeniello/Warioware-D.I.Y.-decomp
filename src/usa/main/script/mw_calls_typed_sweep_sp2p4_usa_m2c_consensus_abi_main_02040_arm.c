/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdHideControl9208 main_0204bd54_usa_m2c_consensus_abi_sweep_sp2p4_byte
#define __dynamic_cast target_020b6384
#define ReadScriptBoolean target_0204c52c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/event_script.h"

extern int gTypeInfoCDisplayObject;
extern int gTypeInfoCGTGEditor;
extern unsigned int gScriptOperands;
int __dynamic_cast(void *, void *, void *, int);
unsigned char ReadScriptBoolean(EventProc *, unsigned char *, unsigned int *);
void SetControlVisibility(void *, int);

/* A control of ov017's GraphicsEditor. */
#define GRAPHICS_EDITOR_CONTROL_9208(editor) ((unsigned char *)(editor) + 0x9208)

/* Script command 0x45 (SCRIPT_OP_HIDE_CONTROL_9208): hides (operand 0
 * true) or shows a control of the graphics editor; the stamp lesson
 * (TutG12Stamp) hides it when the stamps are opened. Returns 1. */
int ScriptCmdHideControl9208(EventProc *proc) {
    unsigned char hidden;
    int *editor;
    int visible;

    hidden = 0;
    ReadScriptBoolean(proc, &hidden, &gScriptOperands);
    editor = proc->list.parent;
    if (editor != 0) {
        editor = (int *)__dynamic_cast(editor, &gTypeInfoCDisplayObject, &gTypeInfoCGTGEditor, DYNAMIC_CAST_NO_HINT);
    }
    if (editor != 0) {
        if (hidden == 0) {
            visible = 1;
        } else {
            visible = 0;
        }
        SetControlVisibility(GRAPHICS_EDITOR_CONTROL_9208(editor), visible);
    }
    return 1;
}
