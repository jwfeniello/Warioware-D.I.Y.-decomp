/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestContestText ov005_021eae08_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define GetTransferContext_020263b8 target_020263b8
#define MatchesFilePattern target_021deaa8
#define SetTransferRequest16C target_020267b0
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kReadContestTextStep gCenterSteps[373]  /* 021eaebc */
int *GetTransferContext_020263b8(void);            /* the Wi-Fi worker */
extern char target_02203b74[];                     /* "CT000.txt" */
extern CenterWork *gCenterWork;
int MatchesFilePattern(CenterNdFile *file, char *pattern);
void SetTransferRequest16C(void *worker, CenterNdFile *file, char *text, int size); /* downloads a file */

/* Step of the store's download: the newest file of the design challenge is
 * known; loads its text (contestText), unless name or size are wrong. */
void RequestContestText(CenterScene *scene) {
    int *worker;
    CenterNdFile *file;

    worker = GetTransferContext_020263b8();
    file = &gCenterWork->store.contestFile;
    if ((unsigned int) file->size > CENTER_THEME_TEXT - 4) {
        gCenterWork->store.contestCount = 0;
    } else if (MatchesFilePattern(file, target_02203b74) == 0) {
        gCenterWork->store.contestCount = 0;
    }
    if (gCenterWork->store.contestCount != 0) {
        SetTransferRequest16C(worker, file, gCenterWork->store.contestText, CENTER_THEME_TEXT - 4);
    }
    scene->requestStep = kReadContestTextStep;
}
