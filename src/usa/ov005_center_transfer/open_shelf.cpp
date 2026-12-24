#include "wwdiy/center_exchange.h"
#include "wwdiy/save_access.h"
typedef unsigned char u8;

extern "C" {
void MI_CpuFill8(void *, int, int);
void MI_CpuCopy8(const void *, void *, int);
int GetKindIndex(int kind);
void PrepareExtraShelfSlot(SaveManager *, int kind);
void SetBoardScreen(CenterScene *, int layout);
void SetCaseKind(CreationCase *, int kind);
void SetControlVisibility(void *, int);
void SetUpShelf(Shelf *, int source, int slot, int page, BgLayer *frame, int noSlot, int firstSlot, int marksOwned);
void ShowCatalogOwner(CenterScene *, int own);
int IsTouchScreenDark(CenterScene *);
void UpdateShelfButtons(CenterScene *, int, int);
}

/* The page's routines as the member functions of the scene that they are; its
 * control base (at 0x38) is what the callbacks are called on. */
struct CenterBase {
    unsigned char data[0x38];
};
struct CenterControl {
    int entry;
};
typedef void (CenterControl::*ControlStep)();
struct CenterSteps : CenterBase, CenterControl {
    void OnShelfLoadStart();
    void OnShelfLoaded();
    void OnShelfDrop();
};
typedef void (CenterSteps::*PageStep)();

/* CodeWarrior keeps the member-pointer literals of a source file in one table
 * (gCenterSteps), and this page's are entries 179, 182 and 186 of it. Each
 * has a function here; the arrays stand for the other functions' literals. */
#pragma always_inline on
static int sOtherLiterals1[179][2] = {1};
static int (*OtherLiterals1())[2] { return sOtherLiterals1; }
static inline PageStep OnShelfLoadStartStep() { return &CenterSteps::OnShelfLoadStart; }
static int sOtherLiterals2[2][2] = {1};
static int (*OtherLiterals2())[2] { return sOtherLiterals2; }
static inline PageStep OnShelfLoadedStep() { return &CenterSteps::OnShelfLoaded; }
static int sOtherLiterals3[3][2] = {1};
static int (*OtherLiterals3())[2] { return sOtherLiterals3; }
static inline PageStep OnShelfDropStep() { return &CenterSteps::OnShelfDrop; }
#define CONTROL_STEP(field) (*(ControlStep *)&(field))

/* The partner is here (DS wireless or the Wii), not on Nintendo WFC. */
static inline bool IsPartnerNearby(CenterScene *scene) {
    return scene->connection == CENTER_CONNECTION_DS || scene->connection == CENTER_CONNECTION_WII;
}

#define SHELF_SOURCE_PARTNER 2
#define SHELF_PAGE_OF_SLOT (-1)

/* OpenShelf: shows the shelf with the products of one kind.
 *   own       the player's shelf; else the partner's catalog (catalogData)
 *   stocking  a received product waits in the extra slot to be dragged to the
 *             shelf
 *   slot      the slot selected at first, -1 none
 * With shelfExtraHeader set, the shelf shows just that product (a Storage
 * Crate's). The headers shown are put where the shelf reads them, in the save
 * manager. The shelf's callbacks turn off and on the buttons around a
 * product's loading. */
extern "C" void ov005_021fcbf4_usa_Function(CenterScene *scene, int stocking, int own, int kind, int slot) {
    int marksOwned = 1;
    if (!IsPartnerNearby(scene) && scene->shelfExtraHeader == 0)
        marksOwned = 0;
    if (stocking)
        marksOwned = 0;
    scene->saveIdle = 0;
    scene->ownShelf = own;
    scene->previewKind = kind;
    scene->stocking = stocking;
    scene->shelfActive = 1;
    if (scene->shelfExtraHeader != 0) {
        MI_CpuFill8(gSaveManager.headers, 0, CENTER_CATALOG_SIZE);
        MI_CpuCopy8((void *)scene->shelfExtraHeader, gSaveManager.headers, SAVE_HEADER_SIZE);
    } else {
        MI_CpuCopy8(scene->catalogData + kind * CENTER_CATALOG_SIZE, gSaveManager.headers, CENTER_CATALOG_SIZE);
    }
    if (stocking)
        PrepareExtraShelfSlot(&gSaveManager, GetKindIndex(kind));
    BgLayer *frame;
    if (own)
        frame = stocking ? &scene->catalogMine1 : &scene->catalogMine0;
    else
        frame = &scene->catalogOther;
    SetBoardScreen(scene, CENTER_LAYOUT_SHELF);
    SetCaseKind(&scene->packageCase, GetKindIndex(kind));
    scene->shelf.kind = GetKindIndex(kind);
    CONTROL_STEP(scene->shelf.onLoadStart) = (ControlStep)OnShelfLoadStartStep();
    CONTROL_STEP(scene->shelf.onLoaded) = (ControlStep)OnShelfLoadedStep();
    CONTROL_STEP(scene->shelf.onDrop) = (ControlStep)OnShelfDropStep();
    scene->shelf.extraSlotEnabled = stocking;
    SetControlVisibility(&scene->shelf.sprite9534, scene->shelf.extraSlotEnabled);
    scene->shelf.dragEnabled = stocking;
    scene->shelf.markerStyle = own;
    scene->shelf.marksLessons = scene->connection == CENTER_CONNECTION_WII;
    SetUpShelf(&scene->shelf, own ? 0 : SHELF_SOURCE_PARTNER, slot < 0 ? 0 : slot, SHELF_PAGE_OF_SLOT, frame, 0,
               slot < 0, marksOwned);
    SetControlVisibility(&scene->shelf, 1);
    if (scene->shelf.selected < 0)
        scene->saveIdle = 1;
    ShowCatalogOwner(scene, own);
    UpdateShelfButtons(scene, IsTouchScreenDark(scene), 0);
}
