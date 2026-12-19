/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishWiiShipping ov005_021ea128_usa_m2c_consensus_sweep_sp2p4_aggregate
#define StartStoreFiles ov005_021eaae8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define RequestContestFile ov005_021ead5c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define RequestListFiles ov005_021eaf6c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define GetTransferHolder target_020263b8
#define Transfer_GetFileCount target_02026780
#define Transfer_RequestFileList target_02026790
#define ReadContestText target_021eaec8
#define RequestThemeCount target_021eb1cc
#define RequestListFiles_data_02203afc target_02203afc
#define RequestContestFile_data_02204fac target_02204fac
#define FinishDeliveryProgress target_021e6ec4
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForShippingEnd gCenterSteps[394]  /* 021ea154 */
#define kRequestClosedFlag gCenterSteps[378]  /* 021eac0c */
#define kRequestContestText gCenterSteps[374]  /* 021eae08 */
#define kSortListFiles gCenterSteps[147]  /* 021eb00c */
int *GetTransferHolder(void);            /* the Wi-Fi worker */
int Transfer_GetFileCount(void);                    /* files that fit the last question */
/* Asks for `count` entries of the file list from `first` on. */
void Transfer_RequestFileList(void *worker, CenterNdFile *files, int first, int count);
void ReadContestText(CenterScene *scene);
void RequestThemeCount(CenterScene *scene);
extern int RequestListFiles_data_02203afc;                        /* 8, CENTER_LIST_FILES */
extern int RequestContestFile_data_02204fac;                        /* 1, the word at gCenterSteps + 0xC */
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

    worker = GetTransferHolder();
    files = Transfer_GetFileCount();
    found = files;
    if (files < *(int *)((char *)gCenterSteps + 0xC)) {
        count = &found;
    } else {
        count = &RequestContestFile_data_02204fac;
    }
    gCenterWork->store.contestCount = *count;
    if ((gCenterWork->store.contestCount != 0) && (found >= 1)) {
        Transfer_RequestFileList(worker, &gCenterWork->store.contestFile, found - 1, 1);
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

    worker = GetTransferHolder();
    files = Transfer_GetFileCount();
    found = files;
    if (files < CENTER_LIST_FILES) {
        count = &found;
    } else {
        count = &RequestListFiles_data_02203afc;
    }
    gCenterWork->store.listFileCount = *count;
    wanted = gCenterWork->store.listFileCount;
    if ((wanted != 0) && (found >= wanted)) {
        Transfer_RequestFileList(worker, gCenterWork->store.listFiles, found - wanted, wanted);
        scene->requestStep = kSortListFiles;
        return;
    }
    RequestThemeCount(scene);
}
