#include "wwdiy/event_script.h"

extern EventScriptOperand gScriptVariables[EVENT_SCRIPT_VARIABLES];

/* The player chose the second button of a script's question
 * (ScriptCmdChoice): puts 1 into variable 0, which the command then looks
 * at. */
void ChooseScriptButton1(void) {
    /* The address goes through an integer: used directly, the compiler loads
     * the two values one after the other instead of both first. */
    EventScriptOperand *variable = (EventScriptOperand *)(unsigned int)gScriptVariables;

    variable->kind = EVENT_OPERAND_INT;
    variable->data.word = 1;
}
