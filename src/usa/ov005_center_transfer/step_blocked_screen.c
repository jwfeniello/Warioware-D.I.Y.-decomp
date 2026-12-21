#include "wwdiy/center_exchange.h"
extern int CanRunStep();
extern int HasWifiRequestFailed();
extern int CloseWindowOnWifiError();
extern int IsWifiBusy();
extern int target_02201324();          /* the last but one function here */
extern int IsScreenShown();
extern int IsScreenDark();
extern int IsPacking();
#define FADE_ENGINES 41498             /* CenterScene.fade.engines, as a word index */

/* Whether the screens with the main engine's bit in the fade are dark. */
int  IsTouchScreenDark(void *scene)
{
  if ( (*((unsigned int *)scene + FADE_ENGINES) & GRAPHICS_MAIN_ENGINE) != 0 )
    return IsScreenDark(scene);
  else
    return 0;
}

/* Whether the screen with the sub engine's bit is lit. */
int  IsTopScreenShown(void *scene)
{
  if ( (*((unsigned int *)scene + FADE_ENGINES) & GRAPHICS_SUB_ENGINE) != 0 )
    return IsScreenShown(scene);
  else
    return 1;
}

/* Whether a step has to wait: the page is changing or the pack thread works. */
int  IsPackStepBlocked(void *scene)
{
  if ( CanRunStep(scene) != 0 )
    return IsPacking(scene);
  else
    return 1;
}

/* Whether Nintendo WFC has an error, of any kind; the waiting window is then
 * being closed. */
int  HasWifiStepError(void *scene)
{
  if ( CloseWindowOnWifiError(scene, 1, 1) != 0 )
    return 1;
  else
    return HasWifiRequestFailed(scene, 1, 1);
}

/* Whether a step of Nintendo WFC has to wait: a request is still running, or
 * there is an error. */
int  IsWifiStepBlocked(void *scene)
{
  if ( IsWifiBusy((int)scene) != 0 )
    return 1;
  else
    return target_02201324(scene);
}
