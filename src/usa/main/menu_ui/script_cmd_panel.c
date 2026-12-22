#include "wwdiy/event_script.h"
#include "wwdiy/decls/main_graphics.h"

int ClearBalloonText();
int SlideBalloonSpeakers();
int ReadScriptU8();
extern int gScriptOperands;

/* Script command 3 (SCRIPT_OP_PANEL): operand 0 hides (0) or shows (1) the
 * two speakers and their balloon, or makes both (2 / 3), Penny (4 / 5) or
 * Wario (6 / 7) come in / leave. Hiding also ends the text. Returns 1. */
unsigned char ScriptCmdPanel(EventProc *proc) {
    unsigned char mode;

    if (proc->balloon != 0) {
        mode = 0;
        ReadScriptU8(proc, &mode, &gScriptOperands);
        switch (mode) {
        default:
            break;
        case 0:
            SetControlVisibility(&proc->balloon->panel, 0U);
            ClearBalloonText(proc->balloon);
            break;
        case 1:
            SetControlVisibility(&proc->balloon->panel, 1U);
            break;
        case 2:
            SlideBalloonSpeakers(proc->balloon, 1, 1, 1);
            SetControlVisibility(&proc->balloon->panel, 1U);
            break;
        case 3:
            SetControlVisibility(&proc->balloon->panel, 1U);
            SlideBalloonSpeakers(proc->balloon, 0, 1, 1);
            break;
        case 4:
            SetControlVisibility(&proc->balloon->panel, 1U);
            SlideBalloonSpeakers(proc->balloon, 1, 1, 0);
            break;
        case 5:
            SetControlVisibility(&proc->balloon->panel, 1U);
            SlideBalloonSpeakers(proc->balloon, 0, 1, 0);
            break;
        case 6:
            SetControlVisibility(&proc->balloon->panel, 1U);
            SlideBalloonSpeakers(proc->balloon, 1, 0, 1);
            break;
        case 7:
            SetControlVisibility(&proc->balloon->panel, 1U);
            SlideBalloonSpeakers(proc->balloon, 0, 0, 1);
            break;
        }
    }
    return 1U;
}
