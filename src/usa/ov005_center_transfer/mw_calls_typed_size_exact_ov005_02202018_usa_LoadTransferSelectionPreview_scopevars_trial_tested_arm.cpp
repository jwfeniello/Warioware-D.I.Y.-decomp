/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCase ov005_02202018_usa_LoadTransferSelectionPreview_v0
#define gSaveWorkBuffer target_021a5d24
#define GetStoreGameHeader target_021f5bb4
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define DrawCreationCase target_02041238
#define SlideCaseIn target_02042694
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
extern "C" {
extern u8 *gCenterCrateHeaders;
extern u8 gSaveWorkBuffer[];
extern SceneCallback gNoCallback;
u8 *GetStoreGameHeader(CenterScene *, int item);    /* the header of a game in the store's list */
void SetControlVisibility(CreationCase *, int), DrawCreationCase(CreationCase *, int kind, u8 *header, int dateSource, int flag),
    SlideCaseIn(CreationCase *);
}

/* Draws the case ShowCase asked for and slides it in: finds the product's
 * header by caseSource, caseKind and caseSlot. For a game the case later shows
 * its title screen (thumbnailSource): from the header alone, or from the whole
 * creation once it is in the save's work buffer. The player's own products
 * show the day they were obtained. */
extern "C" void DrawCase(CenterScene *scene) {
    u8 *loadedGame;
    int kind;
    int hasBody;
    int dateSource;
    u8 *comic;
    int fromShelf;
    u8 *header;
    int slot;
    u8 *game, *record;
    game = 0;
    record = 0;
    comic = 0;
    header = 0;
    loadedGame = 0;
    fromShelf = 0;
    dateSource = -1;
    kind = scene->caseKind;
    hasBody = scene->caseHasBody;
    SetControlVisibility(&scene->packageCase, 1);
    scene->packageCase.onScroll = gNoCallback;
    int source = scene->caseSource;
    if (source == CENTER_CASE_STORE) {
        game = GetStoreGameHeader(scene, scene->caseSlot);
    } else if (source == CENTER_CASE_STORE_LOADED) {
        game = GetStoreGameHeader(scene, scene->caseSlot);
        loadedGame = gSaveWorkBuffer;
    } else if (source == CENTER_CASE_CRATE || source == CENTER_CASE_CRATE_LOADED) {
        slot = scene->caseSlot;
        game = gCenterCrateHeaders + slot * SAVE_HEADER_SIZE;
        record = (gCenterCrateHeaders + CENTER_CRATE_SLOTS * SAVE_HEADER_SIZE) + slot * SAVE_HEADER_SIZE;
        comic = (gCenterCrateHeaders + 2 * CENTER_CRATE_SLOTS * SAVE_HEADER_SIZE) + slot * SAVE_HEADER_SIZE;
        if (!kind && scene->caseHasBody)
            loadedGame = gSaveWorkBuffer;
    } else if (scene->caseSlot < 0) {
        comic = record = game = gSaveWorkBuffer;
        fromShelf = 1;
    } else {
        slot = scene->caseSlot;
        game = gCenterCrateHeaders + slot * SAVE_HEADER_SIZE;
        record = (gCenterCrateHeaders + CENTER_CRATE_SLOTS * SAVE_HEADER_SIZE) + slot * SAVE_HEADER_SIZE;
        comic = (gCenterCrateHeaders + 2 * CENTER_CRATE_SLOTS * SAVE_HEADER_SIZE) + slot * SAVE_HEADER_SIZE;
    }
    if (!scene->caseSource)
        dateSource = hasBody && fromShelf ? 0 : 2;
    switch (kind) {
    case SAVE_KIND_GAME:
        header = game;
        break;
    case SAVE_KIND_RECORD:
        header = record;
        break;
    case SAVE_KIND_COMIC:
        header = comic;
        break;
    }
    DrawCreationCase(&scene->packageCase, kind, header, dateSource, hasBody);
    scene->thumbnailSource = (int)(kind ? 0 : header);
    if (loadedGame)
        scene->thumbnailSource = (int)loadedGame;
    SlideCaseIn(&scene->packageCase);
}
