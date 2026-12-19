/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndSavingWindow ov005_022017cc_usa_mode_action
#define CancelPromptWindow target_020387d4
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern unsigned char target_0219f010[];
extern void CancelPromptWindow();
#define SAVE_IN_PROGRESS 0xd3

/* The saving window's animation has finished: closes the window. */
void EndSavingWindow(CenterScene *scene)
{

  (*(unsigned char *)(target_0219f010+SAVE_IN_PROGRESS)) = 0;
  CancelPromptWindow(scene);
  return;
}
