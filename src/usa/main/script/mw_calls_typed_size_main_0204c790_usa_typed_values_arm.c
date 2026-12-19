/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadScriptU16 main_0204c790_usa_typed_values
#define gTutorialScript target_021cc990
#define GetScriptVariableSlot target_02048db8
/* NAMES END */
#include "wwdiy/event_script.h"

extern EventScriptState gTutorialScript;
unsigned short target_0204c790(EventProc *, unsigned short *, const EventScriptOperand *); /* this function */
EventScriptOperand *GetScriptVariableSlot(EventScriptState *, unsigned int);

/* Reads a script command's operand as an unsigned halfword:
 * stores it in *value and returns it. A variable operand is looked up and
 * read in turn; a missing or unused operand (EVENT_OPERAND_NONE) leaves
 * *value, where the caller has put the default. */
unsigned short ReadScriptU16(EventProc *proc, unsigned short *value, const EventScriptOperand *operand) {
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
        *value = (unsigned short)operand->data.word;
        break;
    case EVENT_OPERAND_INT_1:
        *value = (unsigned short)operand->data.word;
        break;
    case EVENT_OPERAND_SHORT:
        *value = (unsigned short)operand->data.half;
        break;
    case EVENT_OPERAND_CHAR:
        *value = (unsigned short)operand->data.signedByte;
        break;
    case EVENT_OPERAND_BYTE:
        *value = (unsigned short)operand->data.unsignedByte;
        break;
    case EVENT_OPERAND_VARIABLE:
        variable = operand->data.signedByte;
        if ((variable >= 0) && (variable < EVENT_SCRIPT_VARIABLES)) {
            target_0204c790(proc, value, GetScriptVariableSlot(&gTutorialScript, (unsigned char)variable));
        }
        break;
    }
    return *value;
}
