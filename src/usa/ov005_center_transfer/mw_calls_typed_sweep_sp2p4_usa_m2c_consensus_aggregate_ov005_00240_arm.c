/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishWiiShipping ov005_021ea128_usa_m2c_consensus_sweep_sp2p4_aggregate
#define StartStoreFiles ov005_021eaae8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define RequestContestFile ov005_021ead5c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define RequestListFiles ov005_021eaf6c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetWord31E8 target_02026780
#define SetTransferRequest15D target_02026790
#define ReadContestText target_021eaec8
#define RequestThemeCount target_021eb1cc
#define FinishDeliveryProgress target_021e6ec4
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForShippingEnd gCenterSteps[394]  /* 021ea154 */
#define kRequestClosedFlag gCenterSteps[378]  /* 021eac0c */
#define kRequestContestText gCenterSteps[374]  /* 021eae08 */
#define kSortListFiles gCenterSteps[147]  /* 021eb00c */
int *GetTransferContext_020263b8(void);            /* the Wi-Fi worker */
int Transfer_GetWord31E8(void);                    /* files that fit the last question */
/* Asks for `count` entries of the file list from `first` on. */
void SetTransferRequest15D(void *worker, CenterNdFile *files, int first, int count);
void ReadContestText(CenterScene *scene);
void RequestThemeCount(CenterScene *scene);
extern int target_02203afc;                        /* 8, CENTER_LIST_FILES */
extern int target_02204fac;                        /* 1, the word at gCenterSteps + 0xC */
extern CenterWork *gCenterWork;

/* Shipping: the product is on the Wii's shelf; the carrier comes home. */
void FinishWiiShipping(CenterScene *scene) {
    FinishDeliveryProgress(scene);
    scene->requestStep = kWaitForShippingEnd;
}

/* The rest are steps of the NinSoft Store's download (BeginStoreDownload). */

void StartStoreFiles(CenterScene *scene) {
    scene->requestStep = kRequestClosedFlag;
}

/* "c": asks for the newest of the design challenge's files, if there is
 * one (min(files, 1)). */
void RequestContestFile(CenterScene *scene) {
    int found;
    int *worker;
    int *count;
    int files;

    worker = GetTransferContext_020263b8();
    files = Transfer_GetWord31E8();
    found = files;
    if (files < *(int *)((char *)gCenterSteps + 0xC)) {
        count = &found;
    } else {
        count = &target_02204fac;
    }
    gCenterWork->store.contestCount = *count;
    if ((gCenterWork->store.contestCount != 0) && (found >= 1)) {
        SetTransferRequest15D(worker, &gCenterWork->store.contestFile, found - 1, 1);
        scene->requestStep = kRequestContestText;
        return;
    }
    ReadContestText(scene);
}

/* "head": asks for the newest list files. */
void RequestListFiles(CenterScene *scene) {
    int found;
    int *worker;
    int *count;
    int files;
    int wanted;

    worker = GetTransferContext_020263b8();
    files = Transfer_GetWord31E8();
    found = files;
    if (files < CENTER_LIST_FILES) {
        count = &found;
    } else {
        count = &target_02203afc;
    }
    gCenterWork->store.listFileCount = *count;
    wanted = gCenterWork->store.listFileCount;
    if ((wanted != 0) && (found >= wanted)) {
        SetTransferRequest15D(worker, gCenterWork->store.listFiles, found - wanted, wanted);
        scene->requestStep = kSortListFiles;
        return;
    }
    RequestThemeCount(scene);
}
