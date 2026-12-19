/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdBlockInput main_02048c54_usa_ast
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
#include "wwdiy/event_script.h"

int ReadScriptBoolean();
extern int gScriptOperands;

/* Script command 0x13 (SCRIPT_OP_BLOCK_INPUT): with operand 0 true the
 * processor, which covers the touch screen, takes every touch, so that the
 * player can only do what the lesson asks for; false lets the player use
 * the whole screen. Kept in EventProcBits.visible, copied to the list's
 * flags21 bit 0 here and every frame. Returns 1. */
int ScriptCmdBlockInput(EventProc *proc)
{
    unsigned char block;
    unsigned char flags;

    block = 0;
    ReadScriptBoolean(proc, &block, &gScriptOperands);
    flags = (proc->flags = (proc->flags & ~1) | (block & 1));
    proc->list.flags21 = (unsigned char)((proc->list.flags21 & ~1) | ((((unsigned int)(flags << 0x1F)) >> 0x1F) & 1));
    return 1;
}
