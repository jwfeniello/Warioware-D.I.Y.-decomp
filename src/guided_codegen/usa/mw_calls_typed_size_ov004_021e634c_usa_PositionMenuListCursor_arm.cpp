/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceNewStepMark ov004_021e634c_usa_PositionMenuListCursor
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gCompanyRoom, gCompanyLesson;
void SetControlVisibility(CompanySprite *, int);
void SetControlPositionAndRefresh(CompanySprite *, short, short);
}

/* listSprites[14]: the mark on the newest step's row. */
#define NEW_STEP_MARK 14
#define MARK_X 120
#define ROW_HEIGHT 32
#define MARK_Y 16

/* In the steps room, puts the new-step mark on the row of step
 * lessonProgress[lesson] when the list starts at row `top`, unless no step
 * is cleared yet or all are (the progress is then the lesson's step count
 * + 1, probably). */
extern "C" void PlaceNewStepMark(CompanyScene *s, int top) {
  u8 room = gCompanyRoom, lesson = gCompanyLesson;
  switch (room) {
  case COMPANY_ROOM_JOBS:
    break;
  case COMPANY_ROOM_STEPS:
    if (lesson == 2 && s->lessonProgress[2] && s->lessonProgress[2] != COMPANY_LESSON_2_STEPS + 1) {
      SetControlPositionAndRefresh(&s->listSprites[NEW_STEP_MARK], MARK_X,
                                   (s->lessonProgress[2] - top) * ROW_HEIGHT + MARK_Y);
      SetControlVisibility(&s->listSprites[NEW_STEP_MARK], 1);
      return;
    }
    if (lesson == 1 && s->lessonProgress[1] && s->lessonProgress[1] != COMPANY_LESSON_1_STEPS + 1) {
      SetControlPositionAndRefresh(&s->listSprites[NEW_STEP_MARK], MARK_X,
                                   (s->lessonProgress[1] - top) * ROW_HEIGHT + MARK_Y);
      SetControlVisibility(&s->listSprites[NEW_STEP_MARK], 1);
      return;
    }
    if (lesson == 0 && s->lessonProgress[0] && s->lessonProgress[0] != COMPANY_LESSON_0_STEPS + 1) {
      SetControlPositionAndRefresh(&s->listSprites[NEW_STEP_MARK], MARK_X,
                                   (s->lessonProgress[0] - top) * ROW_HEIGHT + MARK_Y);
      SetControlVisibility(&s->listSprites[NEW_STEP_MARK], 1);
    }
    break;
  }
}
