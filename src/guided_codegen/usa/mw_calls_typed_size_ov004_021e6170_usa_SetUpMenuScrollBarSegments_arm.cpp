/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpListScrollBar ov004_021e6170_usa_SetUpMenuScrollBarSegments
#define SetControlVisibility target_0200ea20
#define GetCompanyListTop target_021ea4b8
#define PlaceNewStepMark target_021e634c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gCompanyRoom;
void SetControlVisibility(CompanySprite *, int);
short GetCompanyListTop(CompanyScene *, int);
void PlaceNewStepMark(CompanyScene *, int);
}

/* The handle is drawn from pieces SEGMENT_HEIGHT pixels high, one per
 * HANDLE_UNIT of its length; its full length is HANDLE_LENGTH units for
 * the four rows shown out of listCount. The bar is BAR_HEIGHT pixels. */
#define HANDLE_LENGTH 320
#define HANDLE_UNIT 10
#define SEGMENT_HEIGHT 12
#define BAR_HEIGHT 96

/* Sets up the scrolling list's sprites (listSprites; rooms 1 and 4): shows
 * the bar background [0], the handle [1], its end pieces [9] and [10], the
 * arrows [11] and [12] and the row cursor [13]; builds the handle from
 * [2] on, one piece per HANDLE_UNIT of its length (plus a shorter last one),
 * places the cursor for the current top row and sets barTravel, the
 * distance the handle can move. */
extern "C" void SetUpListScrollBar(CompanyScene *s) {
  u8 room = gCompanyRoom;
  SetControlVisibility(&s->listSprites[0], 1);
  SetControlVisibility(&s->listSprites[11], 1);
  SetControlVisibility(&s->listSprites[12], 1);
  SetControlVisibility(&s->listSprites[9], 1);
  SetControlVisibility(&s->listSprites[10], 1);
  SetControlVisibility(&s->listSprites[13], 1);
  SetControlVisibility(&s->listSprites[1], 1);
  int length = HANDLE_LENGTH / s->listCount;
  int count = length / HANDLE_UNIT, rem = length % HANDLE_UNIT;
  PlaceNewStepMark(s, GetCompanyListTop(s, room));
  s->listSprites[9].y = 1;
  for (int i = 1; i < count; ++i) {
    SetControlVisibility(&s->listSprites[i + 1], 1);
    s->listSprites[i + 1].y = i * SEGMENT_HEIGHT;
  }
  int tail = 0;
  if (count > 0 && rem) {
    tail = rem * SEGMENT_HEIGHT / HANDLE_UNIT;
    SetControlVisibility(&s->listSprites[count + 1], 1);
    int y = (count - 1) * SEGMENT_HEIGHT + tail;
    s->listSprites[count + 1].y = y;
    s->listSprites[10].y = y - 1;
  } else {
    int n = count;
    if (n <= 0)
      n = 1;
    s->listSprites[10].y = (n - 1) * SEGMENT_HEIGHT - 1;
  }
  if (count > 0)
    s->barTravel = BAR_HEIGHT - (count * SEGMENT_HEIGHT + tail);
  else
    s->barTravel = BAR_HEIGHT - SEGMENT_HEIGHT;
}
