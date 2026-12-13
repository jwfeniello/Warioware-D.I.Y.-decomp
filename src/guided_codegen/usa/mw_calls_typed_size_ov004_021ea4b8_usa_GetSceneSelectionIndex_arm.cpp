/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCompanyListTop ov004_021ea4b8_usa_GetSceneSelectionIndex
/* NAMES END */
#include "wwdiy/company.h"
extern "C" {
extern unsigned char gCompanyLesson;
extern short gCompanyJobTop, gCompanyStepTop;
}

/* The top row of the scrolling list in `room`: the job list's
 * (gCompanyJobTop) or, for the steps, gCompanyStepTop made relative to
 * lesson gCompanyLesson (top rows of all lessons are numbered together
 * from COMPANY_TOP_BASE_*; a value outside the lesson's range reads as
 * its first top row). 0 in other rooms. */
extern "C" short GetCompanyListTop(CompanyScene *, int room) {
  short value = 0;
  switch (room) {
  case COMPANY_ROOM_JOBS:
    value = gCompanyJobTop;
    break;
  case COMPANY_ROOM_STEPS:
    value = gCompanyStepTop;
    switch (gCompanyLesson) {
    case 0:
      if (value >= COMPANY_TOP_BASE_1)
        value = 0;
      break;
    case 1:
      if (value < COMPANY_TOP_BASE_1 || value >= COMPANY_TOP_BASE_2)
        value = COMPANY_TOP_BASE_1;
      value -= COMPANY_TOP_BASE_1;
      break;
    case 2:
      if (value < COMPANY_TOP_BASE_2)
        value = COMPANY_TOP_BASE_2;
      value -= COMPANY_TOP_BASE_2;
      break;
    }
    break;
  }
  return value;
}
