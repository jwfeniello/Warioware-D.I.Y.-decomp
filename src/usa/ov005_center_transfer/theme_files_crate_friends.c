#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kRequestThemeText gCenterSteps[368]  /* 021eb2c8 */
#define kFinishStoreDownload gCenterSteps[367]  /* 021eb4b4 */
#define kClearStoreStep gCenterSteps[363]  /* 021eb4d4 */
#define kEnumerateTransferEntries gCenterSteps[345]  /* 021ebdc4 */
int *GetTransferHolder(void);            /* the Wi-Fi worker */
extern int gCenterCrateKind;
extern CenterWork *gCenterWork;
int Transfer_GetFileCount(void);                    /* files that fit the last question */
/* Asks for `count` entries of the file list from `first` on. */
void Transfer_RequestFileList(void *worker, CenterNdFile *files, int first, int count);
void ClearThemeShelves(CenterScene *scene);
void CopyFriendFlags(CenterScene *scene);
void LoadCatalog(CenterScene *scene, int kind, int copy);

/* Step of the store's download: asks for the texts of the themes on sale,
 * the last files of "t". Without a text for each the themes are dropped. */
void RequestThemeFiles(CenterScene *scene) {
    int *worker;
    int found;
    int themes;

    worker = GetTransferHolder();
    found = Transfer_GetFileCount();
    if ((int) gCenterWork->store.themeCount > found) {
        ClearThemeShelves(scene);
    }
    gCenterWork->store.theme = 0;
    themes = gCenterWork->store.themeCount;
    if ((themes > 0) && (found >= themes)) {
        Transfer_RequestFileList(worker, gCenterWork->store.themeTextFiles, found - themes, themes);
        scene->requestStep = kRequestThemeText;
        return;
    }
    scene->requestStep = kFinishStoreDownload;
}

/* The download is complete; one more frame, then no step. */
void FinishStoreDownload(CenterScene *scene) {
    scene->requestStep = kClearStoreStep;
}

/* Step before the friends' crates: which friends have this player on their
 * roster, too. */
void RefreshCrateFriends(CenterScene *scene) {
    GetTransferHolder();
    CopyFriendFlags(scene);
    scene->requestStep = kEnumerateTransferEntries;
}

/* Step in the Warehouse: loads the headers of the own products, one kind a
 * frame, so that products already owned can be marked. */
void CopyShelfHeaders(CenterScene *scene) {
    int next;

    if (IsWindowOpen(scene) == 0) {
        return;
    }
    LoadCatalog(scene, gCenterCrateKind, 1);
    next = gCenterCrateKind + 1;
    gCenterCrateKind = next;
    if (next < CENTER_CRATE_KINDS) {
        return;
    }
    gCenterCrateKind = SAVE_KIND_GAME;
    scene->requestStep = gNoCallback;
}
