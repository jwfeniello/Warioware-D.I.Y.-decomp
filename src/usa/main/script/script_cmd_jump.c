#include "wwdiy/event_script.h"

void JumpToScriptLabel(int *script, int label, int);
void ReadScriptU8();
extern int gTutorialScript;
extern int gScriptOperands;

/* Script command 0x25 (SCRIPT_OP_JUMP): goes on at label operand 0. Returns
 * 0, or 1 for EVENT_SCRIPT_NO_LABEL. */
int ScriptCmdJump(EventProc *proc) {
    unsigned char label;

    label = 0;
    ReadScriptU8(proc, &label, &gScriptOperands);
    if (label == EVENT_SCRIPT_NO_LABEL) {
        return 1;
    }
    JumpToScriptLabel(&gTutorialScript, label, 0);
    return 0;
}
