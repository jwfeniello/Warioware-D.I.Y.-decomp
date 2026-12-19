/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeTutorialScript main_02046d6c_usa_context
#define gTutorialScript target_021cc990
#define AdvanceScriptCommand target_02034ec0
#define EndTutorialScript target_02046dc0
#define IsTutorialScriptDone target_02034e88
/* NAMES END */
#include "wwdiy/event_script.h"

void AdvanceScriptCommand();
void EndTutorialScript();
extern EventScriptState gTutorialScript;
extern int IsTutorialScriptDone();

/* Called by a screen once it is loaded: if a tutorial script runs (the one
 * that opened the screen stopped at SCRIPT_OP_PAUSE) it goes on with the
 * next command. Returns 1 while there is a script, else ends the processor
 * and returns 0. */
int ResumeTutorialScript(EventProc *proc) {
    proc->waiting = 0;
    if (gTutorialScript.current.operation == SCRIPT_OP_PAUSE) {
        AdvanceScriptCommand(&gTutorialScript);
    }
    if (IsTutorialScriptDone(&gTutorialScript) == 0) {
        proc->delayFrames = 0;
        return 1;
    }
    EndTutorialScript(proc);
    return 0;
}
