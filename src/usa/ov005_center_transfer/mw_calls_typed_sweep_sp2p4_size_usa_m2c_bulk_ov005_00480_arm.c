/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectStoreCell ov005_021f43c0_usa_m2c_bulk_sweep_sp2p4_value_0_init_17_4_s
#define ShowCase target_02201e48
#define SetFooterButton target_0220185c
#define IsTopScreenShown target_02202898
#define SetSelectedStoreCell target_021f5b2c
#define DecodeStoreDate target_021eff84
#define SelectControl target_02201b00
#define PreviewCreation target_022021d4
#define CancelCaseLoad target_022022b0
#define HideSelectionMarks target_02202574
#define SetNoteDate target_02202e78
#define UpdateNote target_02202f1c
#define GetBigNameLastDay target_021f0bbc
#define GetStoreCellGame target_021f5b68
#define IsStoreGameOwned target_021f5cd0
#define IsInCatalog target_02202ae0
#define GetStoreGameState target_021f5c58
#define GetStoreGameHeader target_021f5bb4
#define gNoCallback target_020bfc00_a902
/* NAMES END */
#include "wwdiy/center.h"
void DecodeStoreDate();
void SetFooterButton();
void SelectControl();
void ShowCase();
void PreviewCreation();
void CancelCaseLoad();
void HideSelectionMarks();
void SetNoteDate();
void UpdateNote();
extern CenterWork *gCenterWork;
int GetBigNameLastDay();
int GetStoreCellGame();
int IsStoreGameOwned();
int IsTopScreenShown();
int IsInCatalog();
unsigned char GetStoreGameState();
void * GetStoreGameHeader();
void SetSelectedStoreCell();

/* Selects the game in a cell of the store's list, or none (-1): the red
 * frame, "Receive" (off when the player has the game), "Big Name Bio", and
 * the package on the top screen, from the player's shelf when it is there.
 * A Big Name game with a last day on sale shows it ("Available until"). */
void SelectStoreCell(CenterScene *scene, int cell) {
    extern const SceneCallback gNoCallback;
    int year;
    int month;
    int day;
    int shelfSlot;
    int receiveAtOnce;
    int bioAtOnce;
    int ready;
    int item;
    int owned;
    int hasLastDay;
    int selected;
    int canReceive;
    int hasBio;

    if ((cell != gCenterWork->store.cell) || (cell == -1)) {
        item = -1;
        owned = 0;
        hasLastDay = 0;
        if (cell < 0) {
            SetSelectedStoreCell(scene, -1);
            HideSelectionMarks(scene);
            scene->focused = 0;
            goto update;
        }
        item = GetStoreCellGame(scene, cell);
        if (item < gCenterWork->store.itemCount) {
            if (GetStoreGameState(scene, item) == CENTER_GAME_READY) {
                ready = 1;
            } else {
                ready = 0;
            }
            if (ready != 0) {
                SetSelectedStoreCell(scene, cell);
                SelectControl(scene, (cell * sizeof(MenuSprite)) + (int)scene->storeRows, gNoCallback);
                if (gCenterWork->store.tab == CENTER_TAB_BIG_NAMES) {
                    year = 0;
                    month = 1;
                    day = 1;
                    DecodeStoreDate(scene, &year, &month, &day, GetBigNameLastDay(scene, item));
                    if (year != CENTER_YEAR_BASE) {
                        hasLastDay = 1;
                        SetNoteDate(scene, (unsigned char)month, (unsigned char)day);
                    }
                }
                owned = IsStoreGameOwned(scene, item);
update:
                if (gCenterWork->store.cell >= 0) {
                    selected = 1;
                } else {
                    selected = 0;
                }
                if ((selected != 0) && (owned == 0)) {
                    canReceive = 1;
                } else {
                    canReceive = 0;
                }
                if (IsTopScreenShown(scene) == 0) {
                    receiveAtOnce = 1;
                } else {
                    receiveAtOnce = 0;
                }
                SetFooterButton(scene, CENTER_BUTTON_STORE_RECEIVE, canReceive, receiveAtOnce);
                if ((gCenterWork->store.tab == CENTER_TAB_BIG_NAMES) && (selected != 0)) {
                    hasBio = 1;
                } else {
                    hasBio = 0;
                }
                if (IsTopScreenShown(scene) == 0) {
                    bioAtOnce = 1;
                } else {
                    bioAtOnce = 0;
                }
                SetFooterButton(scene, CENTER_BUTTON_STORE_BIO, hasBio, bioAtOnce);
                scene->previewKind = SAVE_KIND_GAME;
                scene->ownShelf = 0;
                CancelCaseLoad(scene);
                shelfSlot = 0;
                if ((owned != 0) && (item >= 0) &&
                    (IsInCatalog(scene, SAVE_KIND_GAME, GetStoreGameHeader(scene, item), &shelfSlot) != 0)) {
                    ShowCase(scene, 0, 1, 0);
                    PreviewCreation(scene, SAVE_KIND_GAME, shelfSlot, 4);
                } else {
                    if (selected != 0) {
                        ShowCase(scene, 0, 1, 0);
                    }
                    ShowCase(scene, selected, 0, 3);
                }
                if ((gCenterWork->store.tab == CENTER_TAB_BIG_NAMES) && (selected != 0) && (hasLastDay != 0)) {
                    return;
                }
                UpdateNote(scene, 0);
            }
        }
    }
}
