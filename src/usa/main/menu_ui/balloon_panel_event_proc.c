#include "wwdiy/menu_ui.h"

extern unsigned char gEventProcVtable[];

void DestructImageBuffer(CanvasSurface *surface);
void OperatorDelete_02002878(void *object);
void DestructSoundPlayer(void *sound);
void SetControlVisibility(void *control, int visible);
void DestructDisplayContainerBase(MenuList *list);
void DestructSavingWindow(MenuPromptSprite *prompt);
int MoveBalloonControl(TutorialBalloon *balloon, void *control, int x, int y, int frames, int mode);
void ClearMaskRows(MenuMask *mask);
void ReleaseEventProc();                   /* (EventProc *), still in its register */

/* Moves the tutorial's panel (the speakers and the balloon) to (x, y) in
 * `frames` frames. Returns whether a move started. */
int MoveBalloonPanel(TutorialBalloon *balloon, int x, int y, int frames, unsigned char mode) {
    return MoveBalloonControl(balloon, &balloon->panel, x, y, frames, mode);
}

/* Hides a mask and empties its shape. */
void HideMask(MenuMask *mask) {
    SetControlVisibility(mask, 0);
    ClearMaskRows(mask);
}

/* CEventProc's destructor and deleting destructor. */
EventProc *DestructEventProc(EventProc *proc) {
    proc->list.vtable = gEventProcVtable;
    ReleaseEventProc();
    DestructSoundPlayer(proc->sound);
    DestructSavingWindow(&proc->sprite);
    DestructImageBuffer(&proc->image);
    DestructDisplayContainerBase(&proc->list);
    return proc;
}

EventProc *DeleteEventProc(EventProc *proc) {
    proc->list.vtable = gEventProcVtable;
    ReleaseEventProc();
    DestructSoundPlayer(proc->sound);
    DestructSavingWindow(&proc->sprite);
    DestructImageBuffer(&proc->image);
    DestructDisplayContainerBase(&proc->list);
    OperatorDelete_02002878(proc);
    return proc;
}
