/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCompanyListSelection ov004_021ea560_usa_GetSceneSelectionIndex
/* NAMES END */
#include "wwdiy/company.h"
extern "C" {
extern unsigned char gCompanyLesson;
extern short gCompanyJob, gCompanyStep;
}

/* The selected row of the scrolling list in `room`: the job
 * (gCompanyJob) or, for the steps, gCompanyStep made relative to lesson
 * gCompanyLesson (the steps of all lessons are numbered together from
 * COMPANY_STEP_BASE_*; a value outside the lesson's range reads as its
 * first step). 0 in other rooms. */
extern "C" short GetCompanyListSelection(CompanyScene *, int room) {
  short value = 0;
  switch (room) {
  case COMPANY_ROOM_JOBS:
    value = gCompanyJob;
    break;
  case COMPANY_ROOM_STEPS:
    value = gCompanyStep;
    switch (gCompanyLesson) {
    case 0:
      if (value >= COMPANY_STEP_BASE_1)
        value = 0;
      break;
    case 1:
      if (value < COMPANY_STEP_BASE_1 || value >= COMPANY_STEP_BASE_2)
        value = COMPANY_STEP_BASE_1;
      value -= COMPANY_STEP_BASE_1;
      break;
    case 2:
      if (value < COMPANY_STEP_BASE_2)
        value = COMPANY_STEP_BASE_2;
      value -= COMPANY_STEP_BASE_2;
      break;
    }
    break;
  }
  return value;
}
