/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestContestEntries ov005_021eaa24_usa_m2c_sweep_sp2p4_aggregate_s
#define ReadWeeklyEnd ov005_021eacf0_usa_m2c_sweep_sp2p4_aggregate_s
#define ReadContestText ov005_021eaec8_usa_m2c_sweep_sp2p4_aggregate_s
#define GetTransferHolder target_020263b8
#define Transfer_RequestFileCount target_02026764
#define ReadContestEntries target_021eab08
#define Transfer_SetWorkerCommand5 target_02026844
#define RequestContestEntries_data_022039c0 target_022039c0
#define ReadWeeklyEnd_data_02203adc target_02203adc
#define str_head target_02203b00
#define gCenterContestTable target_02203b80
#define Transfer_GetFileCount target_02026780
#define Transfer_RequestOperationCEnabled target_020267d0
#define IsChallengeOver target_021f0800
#define HasDatePairFormat target_022014c8
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kStopStorageService gCenterSteps[380]  /* 021eaaa0 */
#define kRequestContestFile gCenterSteps[375]  /* 021ead5c */
#define kRequestListFiles gCenterSteps[372]  /* 021eaf6c */
int Transfer_RequestFileCount();                     /* asks how many files fit three search keys */
int Transfer_SetWorkerCommand5();
extern int RequestContestEntries_data_022039c0;                /* the fields "recordid", "m_no", "m_file_id" */
extern int ReadWeeklyEnd_data_02203adc;                /* "c" */
extern int str_head;                /* "head" */
extern int gCenterContestTable;                /* the table "contest_us" */
extern CenterWork *gCenterWork;
int GetTransferHolder();         /* the Wi-Fi worker */
int Transfer_GetFileCount();                /* files that fit the last question */
int Transfer_RequestOperationCEnabled();
int IsChallengeOver();
int HasDatePairFormat();
void ReadContestEntries();

/* Steps of the NinSoft Store's download. */

/* Turns the storage service on, then asks it for the player's records in
 * the design challenge; ReadContestEntries gets the answer. */
void RequestContestEntries(CenterScene *scene) {
    int refused;

    if (Transfer_RequestOperationCEnabled(GetTransferHolder(), 1) == 0) {
        refused = 1;
    } else {
        refused = 0;
    }
    if (refused == 0) {
        Transfer_SetWorkerCommand5(GetTransferHolder(), &gCenterContestTable, &RequestContestEntries_data_022039c0, 3,
                                   ReadContestEntries, scene);
        scene->requestStep = kStopStorageService;
    }
}

/* A file "w_end" says that no more Weekly Games will be added. Then asks for
 * the design challenge's files, "c". */
void ReadWeeklyEnd(CenterScene *scene) {
    int worker;

    worker = GetTransferHolder();
    if (Transfer_GetFileCount() != 0) {
        gCenterWork->store.weeklyEnded = 1;
    }
    Transfer_RequestFileCount(worker, &ReadWeeklyEnd_data_02203adc, target_022082b0, target_022082b0);
    scene->requestStep = kRequestContestFile;
}

/* Drops the challenge when its text is not valid or its time is over. Then
 * asks for the lists, "head". */
void ReadContestText(CenterScene *scene) {
    int over;

    if (gCenterWork->store.contestCount != 0) {
        over = 0;
        if (HasDatePairFormat(scene, gCenterWork->store.contestText) == 0) {
            over = 1;
        } else if (IsChallengeOver(scene) != 0) {
            over = 1;
        }
        if (over != 0) {
            gCenterWork->store.contestCount = 0;
        }
    }
    Transfer_RequestFileCount(GetTransferHolder(), &str_head, target_022082b0, target_022082b0);
    scene->requestStep = kRequestListFiles;
}
