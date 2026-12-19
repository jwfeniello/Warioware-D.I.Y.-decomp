/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdSelectMessage main_0204796c_usa_m2c_abi_sweep_sp2p4_natural_s
#define ShowBalloonMessage target_02044bc4
#define ClearBalloonText target_02044c94
#define ReadScriptS32 target_0204ce94
/* NAMES END */
#include "wwdiy/event_script.h"

int ShowBalloonMessage();
int ClearBalloonText();
int ReadScriptS32();
extern int gScriptOperands;
#define SCRIPT_NO_MESSAGE (-1)

/* Script command 5 (SCRIPT_OP_MESSAGE): the speakers say message operand 0
 * (its tags say who speaks and how); waits until the text has ended. -1
 * clears the balloon. Returns 0, or 1 without a balloon. */
unsigned char ScriptCmdSelectMessage(EventProc *proc) {
    int message;

    if (proc->balloon == 0) {
        return 1U;
    }
    message = 0;
    ReadScriptS32(proc, &message, &gScriptOperands);
    if (message != SCRIPT_NO_MESSAGE) {
        if (proc->waiting == 0) {
            proc->waiting = 1;
            ShowBalloonMessage(proc->balloon, message);
        }
        if (BALLOON_BITS(proc->balloon)->done == 0) {
            return 0U;
        }
    } else {
        ClearBalloonText(proc->balloon);
    }
    proc->waiting = 0;
    return 0U;
}
