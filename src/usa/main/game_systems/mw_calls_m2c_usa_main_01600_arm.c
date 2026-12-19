/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTutorialScript main_02034c40_usa_m2c
#define AdvanceTempoTiming main_020348c4_usa_m2c
#define ClampInt_02034dec main_02034dec_usa_m2c
#define StopTutorialScript main_02034e08_usa_m2c
#define ShutdownTutorialScript main_02034c4c_usa_m2c
#define InitObjectFrameCanvas main_02035d60_usa_m2c
#define StartSceneBase main_0203566c_usa_m2c
#define IsTutorialScriptDone main_02034e88_usa_m2c
#define InitCanvasSurface target_01ff82f0
#define SetCanvasClipRect target_02035e20
#define FreeMessageBank target_0200c390
#define gMessageBank target_021a2760
#define FillCanvas target_01ff8398
#define FreeHeapLocked target_0200274c
#define InitializeScenePromptControls target_02035678
#define gKeyInput target_020c975c
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/key_input.h"

void InitCanvasSurface();
void FillCanvas();
void FreeHeapLocked();
void FreeMessageBank();
void target_02034e08();                    /* StopTutorialScript, below */
void InitializeScenePromptControls();
void SetCanvasClipRect();
extern KeyInput gKeyInput;
extern int gMessageBank;

/* Ends the tutorial script at the start of the game systems; the script
 * object passes through in its register. */
void InitTutorialScript(void) {
    target_02034e08();
}

/* Moves the song's clock on by `elapsed` ticks (20.12; negative runs it
 * backwards). A step is MICROGAME_STEP_TIME long; stepReached is set for the
 * call that starts a new one. A changed swing setting takes effect only at an
 * even step, so that a long and a short step always stay together. */
void AdvanceTempoTiming(MicrogameTiming *timing, int elapsed) {
    timing->stepReached = 0;
    if (timing->stepTime >= MICROGAME_STEP_TIME) {
        timing->stepReached = 1;
        timing->step = timing->step + 1;
        timing->stepTime = timing->stepTime - MICROGAME_STEP_TIME;
        if (!(timing->step & 1)) {
            timing->swingActive = timing->swing;
        }
    }
    if ((elapsed < 0) && (timing->stepTime < 0)) {
        timing->stepReached = 1;
        timing->step = timing->step - 1;
        timing->stepTime = timing->stepTime + MICROGAME_STEP_TIME;
        if (timing->step & 1) {
            timing->swingActive = timing->swing;
        }
    }
    timing->position = timing->position + elapsed;
    timing->stepTime = timing->stepTime + elapsed;
}

/* Keeps `*value` between `min` and `max`; SelectScriptForSceneLevel limits the
 * lesson number with it. */
void ClampInt_02034dec(int *value, int min, int max) {
    if (*value < min) {
        *value = min;
    }
    if (*value > max) {
        *value = max;
    }
}

#define TUTORIAL_COMMON_BANK 0x19          /* the message bank every tutorial uses (LoadTutorialMessageBanks) */

/* Ends the running tutorial script: frees its message banks and its file,
 * forgets the position and the calls, and lets the player use the buttons
 * again. */
void StopTutorialScript(TutorialScript *script) {
    FreeMessageBank(&gMessageBank, TUTORIAL_COMMON_BANK);
    if (script->messageBank != -1) {
        FreeMessageBank(&gMessageBank);    /* messageBank, still in its register */
    }
    script->messageBank = -1;
    if (script->commands != 0) {
        FreeHeapLocked();
        script->commands = 0;
    }
    script->depth = 0;
    script->file = -1;
    script->index = 0;
    script->count = 0;
    script->current.opcode = 0;
    gKeyInput.enabled = 1;
}

/* The same when the game systems shut down. */
void ShutdownTutorialScript(void) {
    target_02034e08();
}

/* Sets up a 64 x 64 canvas for one frame of an object whose art is
 * MICROGAME_ART_SIZE(size) pixels square: everything outside a square of that
 * size in the middle is clipped. Starts empty. */
void InitObjectFrameCanvas(CanvasSurface *canvas, unsigned int size) {
    switch (size) {
    default:
        break;
    case 0:
        InitCanvasSurface(canvas, 8, 8);
        SetCanvasClipRect(canvas, 24, 40, 24, 40);
        break;
    case 1:
        InitCanvasSurface(canvas, 8, 8);
        SetCanvasClipRect(canvas, 16, 48, 16, 48);
        break;
    case 2:
        InitCanvasSurface(canvas, 8, 8);
        SetCanvasClipRect(canvas, 8, 56, 8, 56);
        break;
    case 3:
        InitCanvasSurface(canvas, 8, 8);
        break;
    }
    FillCanvas(canvas, 0);
}

/* IMenuBase's start function (vtable slot 2): sets up the prompt window,
 * the message bar and the other controls every screen has. */
void StartSceneBase(void) {
    InitializeScenePromptControls();
}

/* Whether the script has run to its end (or none runs). */
int IsTutorialScriptDone(TutorialScript *script) {
    int opcode;
    int done;
    int atEnd;

    opcode = script->current.opcode;
    done = 1;
    atEnd = 1;
    if ((opcode != 0) && (opcode != TUTORIAL_OP_END)) {
        atEnd = 0;
    }
    if ((atEnd == 0) && (script->index < script->count)) {
        done = 0;
    }
    return done;
}
