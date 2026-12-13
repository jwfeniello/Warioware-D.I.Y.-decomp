/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishListScroll ov004_021e8618_usa_AdvanceMenuListScroll
#define GetCompanyListTop target_021ea4b8
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawStepRows target_021e5214
#define DrawJobListRows target_021e4764
#define ScrollCompanyListDown target_021ea188
#define ScrollCompanyListUp target_021ea1f0
#define SetControlPositionAndRefresh target_0200ef44
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gCompanyRoom;
short GetCompanyListTop(CompanyScene *, int);
void DrawJobListRows(CompanyScene *, int);
void ScrollCompanyListDown(CompanyScene *, int), ScrollCompanyListUp(CompanyScene *, int),
    SetControlPositionAndRefresh(MenuWidget *, short, short),
    MoveWidgetToAbsolutePositionAlt(MenuWidget *, short, short, int, int),
    DrawStepRows(CompanyScene *, int);
}

/* CompanyScene.scrollState. */
#define SCROLL_NONE 0
#define SCROLL_DOWN 1              /* top row + 1 */
#define SCROLL_UP 2                /* top row - 1 */
#define SCROLL_DONE 3
/* listSprites[13] the row cursor, [14] the new-step mark: they move with
 * the rows, ROW_HEIGHT pixels a row. */
#define ROW_CURSOR 13
#define NEW_STEP_MARK 14
#define ROW_HEIGHT 32
/* widgets[0] (the list position) rests at y REST_Y; a row's scroll moves
 * it to ROW_UP_Y or ROW_DOWN_Y over SCROLL_FRAMES frames. */
#define REST_Y (-4)
#define ROW_UP_Y 28
#define ROW_DOWN_Y (-36)
#define SCROLL_FRAMES 3

/* Ends a scroll of the list (the done of widgets[0]'s motion, `list`):
 * moves the top row scrollSteps times in the scroll's direction with the
 * cursor and mark, puts the list position back to rest, redraws the rows
 * (the jobs with func_ov004_021e4764, the steps with
 * DrawStepRows) and, while rows are pending (scrollPending),
 * starts the next row's scroll unless the list is at that end. */
extern "C" void FinishListScroll(CompanyScene *s, MenuWidget *list) {
  u8 room = gCompanyRoom;
  for (int i = 0; i < s->scrollSteps; ++i) {
    switch (s->scrollState) {
    case SCROLL_NONE:
      break;
    case SCROLL_DOWN:
      ScrollCompanyListDown(s, room);
      s->listSprites[ROW_CURSOR].y -= ROW_HEIGHT;
      s->listSprites[NEW_STEP_MARK].y -= ROW_HEIGHT;
      break;
    case SCROLL_UP:
      ScrollCompanyListUp(s, room);
      s->listSprites[ROW_CURSOR].y += ROW_HEIGHT;
      s->listSprites[NEW_STEP_MARK].y += ROW_HEIGHT;
      break;
    }
  }
  s->scrollSteps = 1;
  s->scrollState = SCROLL_DONE;
  SetControlPositionAndRefresh(list, 0, REST_Y);
  switch (room) {
  case COMPANY_ROOM_JOBS:
    DrawJobListRows(s, GetCompanyListTop(s, room));
    break;
  case COMPANY_ROOM_STEPS:
    DrawStepRows(s, GetCompanyListTop(s, room));
    break;
  }
  if (s->scrollPending > 0) {
    if (GetCompanyListTop(s, room) != 0) {
      s->scrollState = SCROLL_UP;
      MoveWidgetToAbsolutePositionAlt(&s->widgets[0], 0, ROW_UP_Y, SCROLL_FRAMES, 1);
    }
    --s->scrollPending;
  } else if (s->scrollPending < 0) {
    if (s->listLastTop != GetCompanyListTop(s, room)) {
      s->scrollState = SCROLL_DOWN;
      MoveWidgetToAbsolutePositionAlt(&s->widgets[0], 0, ROW_DOWN_Y, SCROLL_FRAMES, 1);
    }
    ++s->scrollPending;
  }
}
