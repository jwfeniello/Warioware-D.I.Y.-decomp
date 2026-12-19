/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdRefreshInstruments main_0204bb98_usa_m2c_abi_sweep_sp2p4_natural
#define ScriptCmdLockBars main_0204bc70_usa_m2c_abi_sweep_sp2p4_natural
#define ScriptCmdEditorFlag main_0204bce4_usa_m2c_abi_sweep_sp2p4_natural
#define __dynamic_cast target_020b6384
#define SetEditorFlagAndResetCursor target_021e02f4
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
#include "wwdiy/event_script.h"

typedef unsigned char u8;

int SetEditorFlagAndResetCursor();
int target_021ebdfc();             /* ov018 StopSongForTutorial */
extern int gTypeInfoCDisplayObject;
extern int gTypeInfoCGTCEditor;
extern int gTypeInfoCGTSEditor;
extern int gTypeInfoCRTEditor;
extern unsigned int gScriptOperands;
u8 ReadScriptBoolean();
void **__dynamic_cast();

/* ov018 ArrangementScene.barDragAllowed (wwdiy/music_editor.h). */
#define ARRANGEMENT_BAR_DRAG_ALLOWED(scene) (*(signed char *)((u8 *)(scene) + 0x22455))

/* Script command 0x41 (SCRIPT_OP_REFRESH_INSTRUMENTS): redraws the
 * instrument tabs of the music editor. Returns 0. */
int ScriptCmdRefreshInstruments(EventProc *proc) {
    void **editor;

    editor = proc->list.parent;
    if (editor != 0) {
        editor = __dynamic_cast(editor, &gTypeInfoCDisplayObject, &gTypeInfoCGTSEditor, DYNAMIC_CAST_NO_HINT);
    }
    if (editor != 0) {
        target_021ebdfc();
    }
    return 0;
}

/* Script command 0x43 (SCRIPT_OP_LOCK_BARS): in the record's arrangement
 * screen, forbids (operand 0 true) or allows dragging bars. Returns 1. */
int ScriptCmdLockBars(EventProc *proc) {
    u8 locked;
    signed char allowed;
    void **scene;

    locked = 0;
    ReadScriptBoolean(proc, &locked, &gScriptOperands);
    scene = proc->list.parent;
    if (scene != 0) {
        scene = __dynamic_cast(scene, &gTypeInfoCDisplayObject, &gTypeInfoCRTEditor, DYNAMIC_CAST_NO_HINT);
    }
    if (scene != 0) {
        if (locked == 0) {
            allowed = 1;
        } else {
            allowed = 0;
        }
        ARRANGEMENT_BAR_DRAG_ALLOWED(scene) = allowed;
    }
    return 1;
}

/* Script command 0x44 (SCRIPT_OP_EDITOR_FLAG): in the microgame editor,
 * turns off (operand 0 true) or on what SetEditorFlagAndResetCursor
 * controls. Returns 1. */
int ScriptCmdEditorFlag(EventProc *proc) {
    u8 off;
    int on;
    void **editor;

    off = 0;
    ReadScriptBoolean(proc, &off, &gScriptOperands);
    editor = proc->list.parent;
    if (editor != 0) {
        editor = __dynamic_cast(editor, &gTypeInfoCDisplayObject, &gTypeInfoCGTCEditor, DYNAMIC_CAST_NO_HINT);
    }
    if (editor != 0) {
        if (off == 0) {
            on = 1;
        } else {
            on = 0;
        }
        SetEditorFlagAndResetCursor(editor, on);
    }
    return 1;
}
