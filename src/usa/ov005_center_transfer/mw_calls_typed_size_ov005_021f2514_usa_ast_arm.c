/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestChallengeEntryWrite ov005_021f2514_usa_ast
#define GetTransferContext_020263b8 target_020263b8
#define gCenterFieldTheme target_02203b08
#define gCenterFieldFileId target_02203b68
#define gCenterContestTable target_02203b80
#define Transfer_QueueWorkerCommand1 target_02026814
#define GetChallengeThemeNumber target_021f08d0
/* NAMES END */
#include "wwdiy/center.h"
int * GetTransferContext_020263b8(void);
extern const char gCenterFieldTheme[]; /* "m_no" */
extern const char gCenterFieldFileId[]; /* "m_file_id" */
extern SceneCallback gCenterSteps[];
extern const char gCenterContestTable[]; /* "contest_us" */
extern CenterWork *gCenterWork;
int Transfer_QueueWorkerCommand1(int, const char *, void *, int, int *recordId);
unsigned int GetChallengeThemeNumber(CenterScene *);
/* A sent game's m_no is its theme number plus this; a mark has the number
 * alone (RequestChallengeMarkWrite). */
#define CHALLENGE_ENTRY_BASE 100

/* Request step: makes the record of the uploaded game in "contest_us". */
void RequestChallengeEntryWrite(CenterScene *scene)
{
  signed char *themeField;
  int *worker;
  CenterCrateSlot *entry;
  CenterWork *work;
  worker = GetTransferContext_020263b8();
  entry = &gCenterWork->store.contestEntry;
  entry->filled = 0;
  gCenterWork->fields[0].name = gCenterFieldTheme;
  gCenterWork->fields[0].type = CENTER_FIELD_BYTE;
  work = gCenterWork;
  themeField = &work->fields[0].byte;
  *themeField = (signed char) (GetChallengeThemeNumber(scene) + CHALLENGE_ENTRY_BASE);
  gCenterWork->fields[1].name = gCenterFieldFileId;
  gCenterWork->fields[1].type = CENTER_FIELD_INT;
  gCenterWork->fields[1].number = entry->fileId;
  Transfer_QueueWorkerCommand1((int) worker, gCenterContestTable, gCenterWork->fields, 2, &entry->recordId);
  scene->requestStep = gCenterSteps[CENTER_STEP_REQUEST_CHALLENGE_MARK_WRITE];
}
