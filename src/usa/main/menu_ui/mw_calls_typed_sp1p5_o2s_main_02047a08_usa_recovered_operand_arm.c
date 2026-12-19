/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdShowBalloonParts main_02047a08_usa_recovered_operand
#define SetControlVisibility target_0200ea20
#define gScriptCommand target_021cc998
#define ReadScriptBoolean target_0204c52c
#define ReadScriptU8 target_0204c6d4
#define ShowBalloonPointerAt target_02044cb0
/* NAMES END */
#include "wwdiy/event_script.h"

typedef unsigned char u8;

/* The current script command, gTutorialScript.current. */
extern int gScriptCommand;
/* Operand i of it, from its address held in a register. */
#define OPERAND(command, i) ((command) + 4 + 8 * (i))
u8 ReadScriptBoolean(EventProc *, u8 *, u8 *);
u8 ReadScriptU8(EventProc *, u8 *, u8 *);
void SetControlVisibility(void *, int);
void ShowBalloonPointerAt(TutorialBalloon *, short, short);

/* Script command 6 (SCRIPT_OP_BALLOON_PARTS): shows or hides (operand 0) parts of the tutorial
 * balloon chosen by operand 1: 0 all, 1 nextIcon, 2 sprite918 and the
 * pointer, 3 the pointer, 4 the pointer at the hand control120 (16 pixels right
 * of and above its position), 5 the body. Returns 1. */
u8 ScriptCmdShowBalloonParts(EventProc *proc) {
    u8 show;
    u8 part;
    int nextIcon;
    int sprite918;
    int pointer;
    int pointAtControl;
    int body;
    MenuSprite *control;

    if (proc->balloon == 0) {
        return 1U;
    }
    u8 *command = (u8 *)&gScriptCommand; show = 0;
    part = 0;
    ReadScriptBoolean(proc, &show, OPERAND(command, 0));
    ReadScriptU8(proc, &part, OPERAND(command, 1));
    nextIcon = 0;
    sprite918 = 0;
    pointer = 0;
    pointAtControl = 0;
    body = 0;
    switch (part) {
    default:
        break;
    case 0:
        nextIcon = 1;
        sprite918 = 1;
        pointer = 1;
        pointAtControl = 1;
        body = 1;
        break;
    case 1:
        nextIcon = 1;
        break;
    case 2:
        sprite918 = 1;
        pointer = 1;
        break;
    case 3:
        pointer = 1;
        break;
    case 4:
        pointAtControl = 1;
        break;
    case 5:
        body = 1;
        break;
    }
    if (nextIcon != 0) {
        SetControlVisibility(&proc->balloon->nextIcon, (int) show);
    }
    if (sprite918 != 0) {
        SetControlVisibility(&proc->balloon->sprite918, (int) show);
    }
    if (body != 0) {
        SetControlVisibility(&proc->balloon->body, (int) show);
    }
    if (pointer != 0) {
        SetControlVisibility(&proc->balloon->pointer, (int) show);
    }
    if ((pointAtControl != 0) && (show != 0) && (control = proc->control120, (control != 0))) {
        ShowBalloonPointerAt(proc->balloon, (short) ((short) (control->x + control->motionX) + 0x10), (short) ((short) (control->y + control->motionY) - 0x10));
    }
    return 1U;
}
