/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadScriptOperator main_0204d3b4_usa_typed_values
#define gTutorialScript target_021cc990
#define GetScriptVariableSlot target_02048db8
/* NAMES END */
#include "wwdiy/event_script.h"

extern EventScriptState gTutorialScript;
signed char target_0204d3b4(EventProc *, signed char *, const EventScriptOperand *); /* this function */
EventScriptOperand *GetScriptVariableSlot(EventScriptState *, unsigned int);

/* Reads a script command's operand as a signed byte (the same code as ReadScriptS8; the
 * commands with an operator operand, '+' or '<', use this one):
 * stores it in *value and returns it. A variable operand is looked up and
 * read in turn; a missing or unused operand (EVENT_OPERAND_NONE) leaves
 * *value, where the caller has put the default. */
signed char ReadScriptOperator(EventProc *proc, signed char *value, const EventScriptOperand *operand) {
    signed char variable;
    unsigned int kind;

    if (operand == 0) {
        return *value;
    }
    kind = operand->kind;
    switch (kind) {
    default:
        break;
    case EVENT_OPERAND_INT:
        *value = (signed char)operand->data.word;
        break;
    case EVENT_OPERAND_INT_1:
        *value = (signed char)operand->data.word;
        break;
    case EVENT_OPERAND_SHORT:
        *value = (signed char)operand->data.half;
        break;
    case EVENT_OPERAND_CHAR:
        *value = (signed char)operand->data.signedByte;
        break;
    case EVENT_OPERAND_BYTE:
        *value = (signed char)operand->data.unsignedByte;
        break;
    case EVENT_OPERAND_VARIABLE:
        variable = operand->data.signedByte;
        if ((variable >= 0) && (variable < EVENT_SCRIPT_VARIABLES)) {
            target_0204d3b4(proc, value, GetScriptVariableSlot(&gTutorialScript, (unsigned char)variable));
        }
        break;
    }
    return *value;
}
