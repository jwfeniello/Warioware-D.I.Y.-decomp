/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunBalloonCommand main_020456c8_usa_SetScenePanelState
#define SetControlVisibility target_0200ea20
#define UpdateMessageScrollPosition target_02044bfc
#define ComputeMessageScrollPosition target_02045c58
#define ResetMessageScrollState target_02045c94
#define DrawBalloonAtWidth target_02045a5c
#define PushScenePanelKeyframes target_0200da28
#define MeasureMessageWidth target_02042fa0
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
void SetControlVisibility(void *, int), UpdateMessageScrollPosition(TutorialBalloon *),
    ComputeMessageScrollPosition(TutorialBalloon *), ResetMessageScrollState(TutorialBalloon *),
    DrawBalloonAtWidth(TutorialBalloon *, int, int), PushScenePanelKeyframes(u8 *, int, int);
unsigned MeasureMessageWidth(const char *, int);
}

/* Runs a BalloonCommand on the tutorial balloon. BALLOON_OPEN sizes the
 * balloon to the text up to the next tag that changes it (8 pixels of
 * frame plus the text, rounded up to tiles, at most BALLOON_MAX_WIDTH),
 * puts nextIcon at its right end (always at x 203 for the right speaker,
 * whose balloon is mirrored) and starts it growing; BALLOON_CLOSE closes
 * it. Returns 1 for the commands that finish at once. */
extern "C" int RunBalloonCommand(TutorialBalloon *balloon, int command) {
  int done = 0;
  switch (command) {
  case BALLOON_HIDE:
    SetControlVisibility(&balloon->body, 0);
    UpdateMessageScrollPosition(balloon);
    done = 1;
    break;
  case BALLOON_SHOW:
    SetControlVisibility(&balloon->body, 1);
    done = 1;
    ComputeMessageScrollPosition(balloon);
    ResetMessageScrollState(balloon);
    break;
  case BALLOON_OPEN:
    BALLOON_BITS(balloon)->skip = 0;
    BALLOON_BITS(balloon)->open = 1;
    SetControlVisibility(&balloon->body, 1);
    balloon->fullWidth =
        (MeasureMessageWidth(balloon->text.text + balloon->position,
                         0) +
         51) >>
        3;
    if (balloon->fullWidth > BALLOON_MAX_WIDTH)
      balloon->fullWidth = BALLOON_MAX_WIDTH;
    if (balloon->speaker) {
      balloon->nextIcon.x = 203;
      balloon->nextIcon.y = 104;
    } else {
      balloon->nextIcon.x = 203 - ((BALLOON_MAX_WIDTH - balloon->fullWidth) << 3);
      balloon->nextIcon.y = 104;
    }
    ComputeMessageScrollPosition(balloon);
    ResetMessageScrollState(balloon);
    DrawBalloonAtWidth(balloon, balloon->speaker, (u8)balloon->width);
    break;
  case BALLOON_CLOSE:
    BALLOON_BITS(balloon)->skip = 0;
    BALLOON_BITS(balloon)->open = 0;
    UpdateMessageScrollPosition(balloon);
    balloon->width = 0;
    DrawBalloonAtWidth(balloon, balloon->speaker, (u8)balloon->width);
    break;
  case BALLOON_KEYFRAMES:
    done = 1;
    PushScenePanelKeyframes(balloon->balloon.motion, 4, 16);
    break;
  }
  return done;
}
