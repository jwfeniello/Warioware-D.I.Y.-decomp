/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadJobStates ov004_021e375c_usa_ReadMenuSlotStates
#define gSaveManager target_021a2d24
#define GetJobStatus target_0202a4d8
#define GetJobSlotEntry target_0202a448
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gSaveManager[];
int GetJobStatus(u8 *, int, int), GetJobSlotEntry(u8 *, int, int);
}

/* Reads the job states from the save: a job with a status
 * (GetJobStatus) is COMPANY_ENTRY_SAVED when it also has a
 * saved entry (GetJobSlotEntry) and COMPANY_ENTRY_PLAYED otherwise; a
 * job without one is COMPANY_ENTRY_LOCKED. */
extern "C" void ReadJobStates(CompanyScene *s) {
  for (int i = 0; i < COMPANY_JOBS; ++i) {
    if (GetJobStatus(gSaveManager, 0, i)) {
      if (GetJobSlotEntry(gSaveManager, 0, i))
        s->jobStates[i] = COMPANY_ENTRY_SAVED;
      else
        s->jobStates[i] = COMPANY_ENTRY_PLAYED;
    } else
      s->jobStates[i] = COMPANY_ENTRY_LOCKED;
  }
}
