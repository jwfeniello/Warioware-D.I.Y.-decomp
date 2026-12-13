/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateJobSavedButton ov004_021e4c04_usa_SetSelectedItemFlag
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"

/* jobSprites[6]: the button that opens a job's saved entry. */
#define JOB_OPEN_SAVED 6

/* Enables jobSprites[6] when job `job` has a saved entry
 * (COMPANY_ENTRY_SAVED), and disables it otherwise. */
extern "C" void UpdateJobSavedButton(CompanyScene *s, int job) {
  int state = s->jobStates[job];
  if (state == COMPANY_ENTRY_SAVED) {
    s->jobSprites[JOB_OPEN_SAVED].enabled = 1;
  } else {
    s->jobSprites[JOB_OPEN_SAVED].enabled = 0;
  }
}
