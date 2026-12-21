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
