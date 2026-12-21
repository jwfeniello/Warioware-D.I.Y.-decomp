#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kReadContestTextStep gCenterSteps[373]  /* 021eaebc */
int *GetTransferHolder(void);            /* the Wi-Fi worker */
extern char str_CT000_txt[];                     /* "CT000.txt" */
extern CenterWork *gCenterWork;
int MatchesFilePattern(CenterNdFile *file, char *pattern);
void Transfer_RequestFile(void *worker, CenterNdFile *file, char *text, int size); /* downloads a file */

/* Step of the store's download: the newest file of the design challenge is
 * known; loads its text (contestText), unless name or size are wrong. */
void RequestContestText(CenterScene *scene) {
    int *worker;
    CenterNdFile *file;

    worker = GetTransferHolder();
    file = &gCenterWork->store.contestFile;
    if ((unsigned int) file->size > CENTER_THEME_TEXT - 4) {
        gCenterWork->store.contestCount = 0;
    } else if (MatchesFilePattern(file, str_CT000_txt) == 0) {
        gCenterWork->store.contestCount = 0;
    }
    if (gCenterWork->store.contestCount != 0) {
        Transfer_RequestFile(worker, file, gCenterWork->store.contestText, CENTER_THEME_TEXT - 4);
    }
    scene->requestStep = kReadContestTextStep;
}
