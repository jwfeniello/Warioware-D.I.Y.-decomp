#include "wwdiy/center.h"
#include "wwdiy/decls/ov005_center_transfer.h"
void DecodeStoreDate();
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
