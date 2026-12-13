/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectPreviewPageAndAnimate ov013_021e00c4_usa_related_routine
#define SelectPreviewScenePage target_021e0110
#define PlayMotionWithCallback target_0200ee5c_a2268080218
/* NAMES END */
#include "wwdiy/record_home.h"

typedef unsigned int u32;
typedef int s32;

/* A callback passed by value, as its two words. */
typedef struct { u32 word[2]; } CallbackWords;
extern SceneCallback gRecordHomeHandlers[];
void SelectPreviewScenePage(void *);

/* Shows the page of the chosen tab (SelectPreviewScenePage) and slides
 * the header sprite in again, with HOME_HANDLER_HEADER_SHOWN when done. */
void SelectPreviewPageAndAnimate(RecordHome *home)
{
  extern void PlayMotionWithCallback(void *, s32, CallbackWords);
  CallbackWords callback;
  SelectPreviewScenePage(home);
  callback.word[0] = gRecordHomeHandlers[HOME_HANDLER_HEADER_SHOWN].function;
  callback.word[1] = gRecordHomeHandlers[HOME_HANDLER_HEADER_SHOWN].adjust - SCENE_CALLBACK_ADJUST;
  PlayMotionWithCallback(&home->topSprites[HOME_TOP_HEADER], 0, callback);
}
