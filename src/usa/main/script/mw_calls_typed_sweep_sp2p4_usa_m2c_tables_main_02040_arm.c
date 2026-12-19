/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdPreviewRandom main_0204bbd4_usa_m2c_tables_sweep_sp2p4_array5
#define gPreviewRandomSequences target_020b83b8
#define ScriptCmdPreviewRandom_data_020b83bc target_020b83bc
#define ReadScriptS32 target_0204ce94
#define __dynamic_cast target_020b6384
/* NAMES END */
#include "wwdiy/event_script.h"

int target_021e023c();             /* ov019 SetEditorPreviewRandomSequence */
/* Two sequences, {values, count} each (data_020b83a4 and data_020b83a0, one
 * value each); the count is addressed as a symbol of its own. */
extern int gPreviewRandomSequences;
extern int ScriptCmdPreviewRandom_data_020b83bc;
#define RANDOM_SEQUENCES 2
#define RANDOM_SEQUENCE_VALUES(i) (*(unsigned int *)((unsigned char *)&gPreviewRandomSequences + (i) * 8))
#define RANDOM_SEQUENCE_COUNT(i) (*(unsigned int *)((unsigned char *)&ScriptCmdPreviewRandom_data_020b83bc + (i) * 8))
extern int gTypeInfoCDisplayObject;
extern int gTypeInfoCGTCEditor;
extern unsigned int gScriptOperands;
int ReadScriptS32();
void **__dynamic_cast();

/* Script command 0x42 (SCRIPT_OP_PREVIEW_RANDOM): gives the preview of the
 * microgame editor a fixed sequence of random values (operand 0, 0-1), so
 * that the lesson's game plays as the text says; another number goes back
 * to real ones. Returns 1. */
int ScriptCmdPreviewRandom(EventProc *proc) {
    int sequence;
    void **editor;

    sequence = 0;
    ReadScriptS32(proc, &sequence, &gScriptOperands);
    editor = proc->list.parent;
    if (editor != 0) {
        editor = __dynamic_cast(editor, &gTypeInfoCDisplayObject, &gTypeInfoCGTCEditor, DYNAMIC_CAST_NO_HINT);
    }
    if (editor != 0) {
        if ((sequence >= 0) && (sequence < RANDOM_SEQUENCES)) {
            target_021e023c(editor, RANDOM_SEQUENCE_VALUES(sequence), RANDOM_SEQUENCE_COUNT(sequence));
        } else {
            target_021e023c(editor, 0, 0);
        }
    }
    return 1;
}
