#include "wwdiy/event_script.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_lib_c_runtime.h"

extern int gTypeInfoCGTSEditor;

/* ov018 NoteEditor.baseControl: a control at 0x234B4 (wwdiy/music_editor.h). */
#define NOTE_EDITOR_CONTROL(editor) ((MenuSprite *)((unsigned char *)(editor) + 0x234B4))

/* Script command 0x19 (SCRIPT_OP_WAIT_PROMPT), also run by the prompt and
 * choice commands: waits while the scene's prompt window (proc->promptList)
 * is open, or in the music editor the control at 0x234B4 is visible, and
 * lets touches through to it meanwhile. Returns 0. */
int ScriptCmdWaitPrompt(EventProc *proc) {
    MenuList *promptList;
    MenuSprite *control;
    void *editor;

    proc->waiting = 1;
    promptList = (MenuList *)proc->promptList;
    if ((promptList != 0) && MENU_CONTROL_BITS(promptList)->visible != 0) {
        proc->list.flags21 = (unsigned char)(proc->list.flags21 & ~1);
        return 0;
    }
    editor = proc->list.parent;
    if (editor != 0) {
        editor = __dynamic_cast(editor, &gTypeInfoCDisplayObject, &gTypeInfoCGTSEditor, DYNAMIC_CAST_NO_HINT);
    }
    if (editor != 0) {
        control = NOTE_EDITOR_CONTROL(editor);
        if ((control != 0) && MENU_CONTROL_BITS(control)->visible != 0) {
            proc->list.flags21 = (unsigned char)(proc->list.flags21 & ~1);
            return 0;
        }
    }
    proc->waiting = 0;
    return 0;
}
