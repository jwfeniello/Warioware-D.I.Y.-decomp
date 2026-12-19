/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetPlayGlobals main_0204c464_usa_m2c
#define ScriptCmdBlockKeys main_0204bff0_usa_m2c
#define ReadScriptBoolean target_0204c52c
#define gKeyInput target_020c975c
#define gPlayTempo target_020c0b70
#define gPlayList target_020c0b74
#define gPlayMode target_021a2c38
#define gPlayMaxLives target_021a2c44
#define gPlayGame target_021a2c54
#define gPlayHighScores target_021a2c6c
#define gPlayHighScoreCount target_021a2c70
#define gPlaySet target_021a2c78
#define gPlayRoundRule target_021a2c80
#define gPlayListLength target_021a2cac
/* NAMES END */
#include "wwdiy/event_script.h"

int ReadScriptBoolean();
/* The buttons; byte 0x78 lets the game see them. */
extern unsigned char gKeyInput[];
#define KEY_INPUT_ENABLED 0x78
extern int gPlayTempo;
extern int gPlayList;
extern int gPlayMode;
extern int gPlayMaxLives;
extern int gPlayGame;
extern int gPlayHighScores;
extern int gPlayHighScoreCount;
extern int gPlaySet;
extern int gPlayRoundRule;
extern int gPlayListLength;
extern unsigned int gScriptOperands;
#define PLAY_TEMPO_NORMAL 120

/* Resets the play session's globals (wwdiy/microgame_play.h) before a
 * script starts a microgame (SCRIPT_OP_REPLACE_SCENE to the play scene). */
void ResetPlayGlobals(void) {
    gPlayMode = 0;
    gPlayMaxLives = 0;
    gPlayGame = 0;
    gPlayHighScores = 0;
    gPlayHighScoreCount = 0;
    gPlaySet = 0;
    gPlayRoundRule = 0;
    gPlayTempo = PLAY_TEMPO_NORMAL;
    gPlayList = 0;
    gPlayListLength = 0;
}

/* Script command 0x49 (SCRIPT_OP_BLOCK_KEYS): turns the buttons off
 * (operand 0 true) or on. Returns 1. */
int ScriptCmdBlockKeys(EventProc *proc) {
    unsigned char blocked;
    signed char enabled;

    blocked = 0;
    ReadScriptBoolean(proc, &blocked, &gScriptOperands);
    if (blocked == 0) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    gKeyInput[KEY_INPUT_ENABLED] = enabled;
    return 1;
}
