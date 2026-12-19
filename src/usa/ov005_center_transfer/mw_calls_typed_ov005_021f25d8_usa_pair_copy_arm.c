/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestChallengeMarkWrite ov005_021f25d8_usa_pair_copy
#define GetTransferContext_020263b8 target_020263b8
#define gCenterContestTable target_02203b80
#define GetChallengeThemeNumber target_021f08d0
#define gCenterFieldTheme target_02203b08
#define Transfer_QueueWorkerCommand1 target_02026814
#define Transfer_QueueWorkerCommand2 target_0202682c
/* NAMES END */
#include "wwdiy/center.h"
int * GetTransferContext_020263b8(void);
extern const char gCenterFieldTheme[]; /* "m_no" */
extern SceneCallback gCenterSteps[];
extern const char gCenterContestTable[]; /* "contest_us" */
extern CenterWork *gCenterWork;
int Transfer_QueueWorkerCommand1(unsigned int *, const char *, void *, int, unsigned char *recordId);
int Transfer_QueueWorkerCommand2(unsigned int *, const char *, int recordId, void *, int);
unsigned int GetChallengeThemeNumber(CenterScene *);
/* The mark's record in CenterStore: markExists, markRecordId, markTheme. */
typedef struct Mark {
    unsigned char exists;
    int recordId;
    unsigned int theme;
} Mark;

/* Request step: writes the mark that the player has entered this theme,
 * over the one for an earlier theme when there is one. */
void RequestChallengeMarkWrite(CenterScene *scene) {
    int last;
    volatile void *work;
    int *worker;
    Mark *mark;
    CenterWork *fieldWork;

    GetTransferContext_020263b8();
    gCenterWork->store.contestEntry.exists = 1;
    worker = GetTransferContext_020263b8();
    work = gCenterWork;
    mark = (Mark *)(((void *)work) + OFFSET_OF(CenterWork, store.markExists));
    mark->theme = GetChallengeThemeNumber(scene);
    gCenterWork->fields[0].name = gCenterFieldTheme;
    gCenterWork->fields[0].type = CENTER_FIELD_BYTE;
    fieldWork = gCenterWork;
    fieldWork->fields[0].byte = (signed char) GetChallengeThemeNumber(scene);
    if (*((unsigned char *)work + OFFSET_OF(CenterWork, store.markExists)) != 0) {
        last = 1;
        Transfer_QueueWorkerCommand2((unsigned int *) worker, gCenterContestTable, mark->recordId, gCenterWork->fields, last);
    } else {
        last = (int)&mark->recordId;
        Transfer_QueueWorkerCommand1((unsigned int *) worker, gCenterContestTable, gCenterWork->fields, 1, (unsigned char *) last);
    }
    {
        typedef struct { unsigned int x; unsigned int y; } Pair;
        *(Pair *)&scene->requestStep = *(const Pair *)&gCenterSteps[CENTER_STEP_FINISH_CHALLENGE_REQUESTS];
    }
}
