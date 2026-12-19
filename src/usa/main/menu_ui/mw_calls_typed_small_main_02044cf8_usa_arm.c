/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveBalloonPanel main_02044cf8_usa_call
#define HideMask main_02045e50_usa_call
#define DestructEventProc main_02046c20_usa_call
#define DeleteEventProc main_02046c60_usa_call
#define gEventProcVtable target_020c2860
#define DestructImageBuffer target_01ff81fc
#define DestructSoundPlayer target_02005b70
#define DestructDisplayContainerBase target_02011b80
#define DestructSavingWindow target_0203a420
#define ReleaseEventProc target_02046d30
#define OperatorDelete_02002878 target_02002878
#define SetControlVisibility target_0200ea20
#define MoveBalloonControl target_020458c4
#define ClearMaskRows target_0204645c
/* NAMES END */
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
