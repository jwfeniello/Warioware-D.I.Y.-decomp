/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FocusCrateSlot ov005_021ede64_usa_FocusTransferRecordEntry
#define ShowCase target_02201e48
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetEntryAnimation target_02011960
#define MarkControl target_022026c4
#define UpdateCrateButtons target_021ed7dc
#define CancelCaseLoad target_022022b0
#define PreviewCreation target_022021d4
#define SetNoteCount target_02202ec4
#define UpdateNote target_02202f1c
#define __dynamic_cast target_020b6384
#define GetOpenCrateSlot target_021ed528
#define IsInCatalog target_02202ae0
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern int gCenterCrateOwner, gCenterCrateKind, gCenterCrateSlot;
extern u8 *gCenterCrateHeaders, gTypeInfoCDisplayObject[], gTypeInfoCSprite[];
void ShowButtonStateAndPlaySound(CenterScene *, MenuSprite *, int, int, int),
    SetEntryAnimation(MenuSprite *, int, int), MarkControl(CenterScene *, MenuSprite *),
    UpdateCrateButtons(CenterScene *), CancelCaseLoad(CenterScene *),
    ShowCase(CenterScene *, int open, int hideAtOnce, int type),
    PreviewCreation(CenterScene *, int kind, int slot, int),
    SetNoteCount(CenterScene *, int), UpdateNote(CenterScene *, int);
MenuSprite *__dynamic_cast(MenuSprite *, u8 *, u8 *, int);
CenterCrateSlot *GetOpenCrateSlot(CenterScene *, int, int);
int IsInCatalog(CenterScene *, int kind, u8 *header, int *slot);
}

/* Puts the red frame on a door of the open crate, sets the buttons for its
 * slot and shows the product on the top screen: from the player's shelf when
 * it is there too, else from the header in the crate. In the player's own
 * crate the "#Shipped" tag shows how often others received it. */
extern "C" void FocusCrateSlot(CenterScene *scene, MenuSprite *door) {
    if (*(MenuSprite **)&scene->focused != door) {
        if (!scene->quietButtons)
            ShowButtonStateAndPlaySound(scene, door, gCenterCrateOwner != CENTER_CRATE_OWN, 0, 0);
        else {
            MenuSprite *control = door;
            if (control)
                control = __dynamic_cast(control, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
            SetEntryAnimation(control, gCenterCrateOwner != CENTER_CRATE_OWN, 0);
        }
        MarkControl(scene, door);
        *(MenuSprite **)&scene->focused = door;
    }
    UpdateCrateButtons(scene);
    scene->previewKind = gCenterCrateKind;
    scene->ownShelf = 1;
    CenterCrateSlot *record = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
    /* The volatile read and the order keep the loads where they were. */
    int kind = *(int volatile *)&gCenterCrateKind;
    int slot = gCenterCrateSlot;
    u8 *headers = gCenterCrateHeaders;
    int shelfSlot = 0;
    u8 *header = kind * 512 + headers + slot * SAVE_HEADER_SIZE;
    CancelCaseLoad(scene);
    if (record->filled && IsInCatalog(scene, gCenterCrateKind, header, &shelfSlot)) {
        ShowCase(scene, 0, 1, 0);
        PreviewCreation(scene, gCenterCrateKind, shelfSlot, 2);
    } else {
        if (record->filled)
            ShowCase(scene, 0, 1, 0);
        ShowCase(scene, record->filled != 0, 0, 1);
    }
    if (gCenterCrateOwner == CENTER_CRATE_OWN) {
        if (record->filled) {
            SetNoteCount(scene, record->downloads);
            return;
        }
        UpdateNote(scene, 0);
    }
}
