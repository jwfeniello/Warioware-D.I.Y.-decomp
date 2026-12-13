/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdShowBalloonParts main_02047a08_usa_recovered_operand
#define SetControlVisibility target_0200ea20
#define ReadScriptBoolean target_0204c52c
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define ShowEditorCursorAt target_02044cb0
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

/* The current script command (ScriptCommand). */
extern M2C_UNK target_021cc998;
u8 ReadScriptBoolean(EventProc *, u8 *, u8 *);
u8 ResolveScriptVariableOperandU8(EventProc *, u8 *, u8 *);
void SetControlVisibility(void *, s32);
void ShowEditorCursorAt(TutorialBalloon *, s16, s16);

/* Script command 6: shows or hides (operand 0) parts of the tutorial
 * balloon chosen by operand 1: 0 all, 1 nextIcon, 2 sprite918 and the
 * pointer, 3 the pointer, 4 the pointer at control120 (16 pixels right of
 * and above its position), 5 the body. Returns 1. */
u8 ScriptCmdShowBalloonParts(EventProc *proc) {
    u8 show;
    u8 part;
    s32 nextIcon;
    s32 sprite918;
    s32 pointer;
    s32 pointAtControl;
    s32 body;
    MenuSprite *control;

    if (proc->balloon == 0) {
        return 1U;
    }
    u8 *table = (u8 *)&target_021cc998; show = 0;
    part = 0;
    ReadScriptBoolean(proc, &show, table + 4);
    ResolveScriptVariableOperandU8(proc, &part, table + 0xC);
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
        SetControlVisibility(&proc->balloon->nextIcon, (s32) show);
    }
    if (sprite918 != 0) {
        SetControlVisibility(&proc->balloon->sprite918, (s32) show);
    }
    if (body != 0) {
        SetControlVisibility(&proc->balloon->body, (s32) show);
    }
    if (pointer != 0) {
        SetControlVisibility(&proc->balloon->pointer, (s32) show);
    }
    if ((pointAtControl != 0) && (show != 0) && (control = proc->control120, (control != 0))) {
        ShowEditorCursorAt(proc->balloon, (s16) ((s16) (control->x + control->motionX) + 0x10), (s16) ((s16) (control->y + control->motionY) - 0x10));
    }
    return 1U;
}
