/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTutorialFile main_02034c58_usa_m2c_consensus_sweep_sp2p4_byte
#define CallTutorialFile main_02034fbc_usa_m2c_consensus_sweep_sp2p4_byte
#define CopyTutorialCommand target_02034ca8
#define LoadTutorialFile target_02034a4c
#define gKeyInput target_020c975c
#define LoadTutorialMessageBanks target_02034acc
#define ReturnFromTutorialFile target_0203502c
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/key_input.h"

extern KeyInput gKeyInput;
int *CopyTutorialCommand(int *, int *);    /* (to, from) */
void LoadTutorialFile(void *);             /* loads script->file and counts its commands */
void LoadTutorialMessageBanks(void *);
void ReturnFromTutorialFile(void *);

#define SCRIPT_CALL_DEPTH 8

/* Starts tutorial file `file` (TUTORIAL_FILE_*) at its first command, with
 * its messages. The player's buttons are ignored until it ends. */
void StartTutorialFile(TutorialScript *script, int file) {
    script->file = file;
    script->index = 0;
    script->depth = 0;
    LoadTutorialFile(script);
    CopyTutorialCommand((int *)&script->current, (int *)&script->commands[script->index]);
    LoadTutorialMessageBanks(script);
    gKeyInput.enabled = 0;
}

/* Calls another tutorial file: remembers the position in this one and goes
 * on at the start of `file`. When the stack is full it returns from the
 * current file instead. */
void CallTutorialFile(TutorialScript *script, int file) {
    int depth;

    depth = script->depth;
    if (depth < SCRIPT_CALL_DEPTH) {
        script->callStack[depth][0] = script->file;
        script->callStack[script->depth][1] = script->index;
        script->depth = script->depth + 1;
        script->file = file;
        script->index = 0;
        LoadTutorialFile(script);
        CopyTutorialCommand((int *)&script->current, (int *)&script->commands[script->index]);
        return;
    }
    ReturnFromTutorialFile(script);
}
