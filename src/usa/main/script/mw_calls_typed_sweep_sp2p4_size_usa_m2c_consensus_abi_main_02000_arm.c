/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdReadTrack main_02049868_usa_m2c_consensus_abi_sweep_sp2p4_natural_s
#define gMusicEditTrack target_021a2c48
#define gTutorialScript target_021cc990
#define ReadScriptU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
/* NAMES END */
#include "wwdiy/event_script.h"

extern int gMusicEditTrack;        /* the track being edited, 0-3, 4 rhythm */
extern EventScriptState gTutorialScript;
extern unsigned int gScriptOperands;
unsigned char ReadScriptU8(EventProc *, unsigned char *, unsigned int *);
EventScriptOperand *GetScriptVariableSlot(EventScriptState *, unsigned int);

/* Script command 0x1F (SCRIPT_OP_READ_TRACK): stores the track the music
 * editor is on in variable operand 0. Returns 1. */
int ScriptCmdReadTrack(EventProc *proc) {
    unsigned char variable;
    EventScriptOperand *slot;

    variable = 0;
    ReadScriptU8(proc, &variable, &gScriptOperands);
    if ((unsigned int)variable < EVENT_SCRIPT_VARIABLES) {
        slot = GetScriptVariableSlot(&gTutorialScript, (unsigned int)variable);
        if (slot != 0) {
            slot->kind = EVENT_OPERAND_INT;
            slot->data.word = gMusicEditTrack;
        }
    }
    return 1;
}
