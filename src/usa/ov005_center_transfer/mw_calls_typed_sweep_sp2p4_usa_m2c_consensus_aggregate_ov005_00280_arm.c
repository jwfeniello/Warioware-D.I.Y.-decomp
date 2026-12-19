/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestThemeFiles ov005_021eb210_usa_m2c_consensus_sweep_sp2p4_aggregate
#define FinishStoreDownload ov005_021eb4b4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define RefreshCrateFriends ov005_021ebd90_usa_m2c_consensus_sweep_sp2p4_aggregate
#define CopyShelfHeaders ov005_021ec084_usa_m2c_consensus_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetWord31E8 target_02026780
#define SetTransferRequest15D target_02026790
#define ClearThemeShelves target_021f0c44
#define CopyFriendFlags target_021ffffc
#define LoadCatalog target_02202a90
#define IsWindowOpen target_02202b54
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kRequestThemeText gCenterSteps[368]  /* 021eb2c8 */
#define kFinishStoreDownload gCenterSteps[367]  /* 021eb4b4 */
#define kClearStoreStep gCenterSteps[363]  /* 021eb4d4 */
#define kEnumerateTransferEntries gCenterSteps[345]  /* 021ebdc4 */
int *GetTransferContext_020263b8(void);            /* the Wi-Fi worker */
extern int gCenterCrateKind;
extern CenterWork *gCenterWork;
int Transfer_GetWord31E8(void);                    /* files that fit the last question */
/* Asks for `count` entries of the file list from `first` on. */
void SetTransferRequest15D(void *worker, CenterNdFile *files, int first, int count);
void ClearThemeShelves(CenterScene *scene);
void CopyFriendFlags(CenterScene *scene);
void LoadCatalog(CenterScene *scene, int kind, int copy);

/* Step of the store's download: asks for the texts of the themes on sale,
 * the last files of "t". Without a text for each the themes are dropped. */
void RequestThemeFiles(CenterScene *scene) {
    int *worker;
    int found;
    int themes;

    worker = GetTransferContext_020263b8();
    found = Transfer_GetWord31E8();
    if ((int) gCenterWork->store.themeCount > found) {
        ClearThemeShelves(scene);
    }
    gCenterWork->store.theme = 0;
    themes = gCenterWork->store.themeCount;
    if ((themes > 0) && (found >= themes)) {
        SetTransferRequest15D(worker, gCenterWork->store.themeTextFiles, found - themes, themes);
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
    GetTransferContext_020263b8();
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
