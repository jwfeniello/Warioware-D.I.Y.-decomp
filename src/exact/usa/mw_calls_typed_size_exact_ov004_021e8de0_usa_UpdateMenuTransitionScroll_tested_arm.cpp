/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateDetailsPanel ov004_021e8de0_usa_UpdateMenuTransitionScroll
#define StartWidgetMotionDefault target_0200d75c
#define GetAbsoluteX target_0200eed4
#define gScreens target_020c94f4
#define SetControlPositionAndRefresh target_0200ef44
#define ShowJobDetails target_021e4a68
#define ShowLessonDetails target_021e54b8
#define UpdateAnimationTimer target_0200d814
#define GetAbsoluteY target_0200eeec
#define GetCompanyListSelection target_021ea560
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gCompanyRoom, gCompanyLesson;
void SetControlPositionAndRefresh(MenuWidget *, short, short), ShowJobDetails(CompanyScene *, int),
    ShowLessonDetails(CompanyScene *, int), UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, int, int, int, int, int);
short GetAbsoluteX(MenuWidget *), GetAbsoluteY(MenuWidget *);
short GetCompanyListSelection(CompanyScene *, int);
}

/* widgets[1]: the details panel (sub BG1 follows it). It starts at
 * (PANEL_START_X, PANEL_Y); its motion has keyframes at 0 and 12 frames
 * (x offset -256 at the second), probably the slide in from the right. */
#define DETAILS 1
#define PANEL_START_X 260
#define PANEL_Y 28
/* Words of gScreens (int-sized): sub BG1's scroll (ScreenSettings.bgScroll[1]
 * of gScreens[1]) and four words after the scroll table, probably a
 * window's left, top, unknown and bottom edge. */
#define SUB_BG1_SCROLL_X 121
#define SUB_BG1_SCROLL_Y 122
#define SUB_WINDOW_LEFT 127
#define SUB_WINDOW_TOP 128
#define SUB_WINDOW_129 129
#define SUB_WINDOW_BOTTOM 130

/* The step of the details panel (widgets[1], `panel`). When detailPending
 * is set it puts the panel at its start, draws the selected job (thumbnail
 * and texts) or lesson, and starts the slide. Every frame sub BG1
 * scrolls with the panel and the window's left edge follows it (clamped
 * to 0-255); the bottom edge depends on the room. */
extern "C" void UpdateDetailsPanel(CompanyScene *s, MenuWidget *panel) {
  int *screens;
  u8 room;
  u8 pending = s->detailPending;
  room = gCompanyRoom;
  screens = (int *)gScreens;
  switch (pending) {
  case 0:
    break;
  case 1:
    SetControlPositionAndRefresh(&s->widgets[DETAILS], PANEL_START_X, PANEL_Y);
    switch (room) {
    case COMPANY_ROOM_JOBS:
      ShowJobDetails(s, GetCompanyListSelection(s, room));
      break;
    case COMPANY_ROOM_LESSONS:
      ShowLessonDetails(s, gCompanyLesson);
      break;
    }
    s->detailPending = 0;
    UpdateAnimationTimer(s->widgets[DETAILS].motion);
    StartWidgetMotionDefault(s->widgets[DETAILS].motion, 0, -1, 0, 0, 4);
    StartWidgetMotionDefault(s->widgets[DETAILS].motion, 12, -1, -256, 0, 0);
    break;
  }
  screens[SUB_BG1_SCROLL_X] = -GetAbsoluteX(panel);
  screens[SUB_BG1_SCROLL_Y] = -GetAbsoluteY(panel);
  short x = GetAbsoluteX(panel);
  if (x < 0)
    x = 0;
  if (x > 255)
    x = 255;
  screens[SUB_WINDOW_LEFT] = x;
  screens[SUB_WINDOW_TOP] = PANEL_Y;
  screens[SUB_WINDOW_129] = 0;
  switch (room) {
  case COMPANY_ROOM_LESSONS:
  case COMPANY_ROOM_STEPS:
    screens[SUB_WINDOW_BOTTOM] = 132;
    break;
  case COMPANY_ROOM_JOBS:
    screens[SUB_WINDOW_BOTTOM] = 164;
    break;
  }
}
