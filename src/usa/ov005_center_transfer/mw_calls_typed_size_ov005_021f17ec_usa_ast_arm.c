/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowChallengePage ov005_021f17ec_usa_ast
#define SetFooterButton target_0220185c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define DrawChallengeTheme target_021f031c
#define HideStoreSprites target_021f46a4
#define SetTopScreen target_021fa5b0
#define SetBoardScreen target_021fa784
#define SetCenterStep target_021fc004
#define ShowHint target_021fc71c
#define HideFooterButtons target_0220193c
#define SetSignalShown target_02201bec
#define ShowCase target_02201e48
#define gMessageBank target_021a2760
#define CanEnterChallenge target_021f0880
#define GetChallengeThemeNumber target_021f08d0
#define GetChallengeText target_021f0910
#define GetMessageString target_0200c3cc
#define HasEnteredChallenge target_021f0774
/* NAMES END */
#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
void SetSpriteAnimationIndex();
void SetControlVisibility();
void DrawChallengeTheme();
void HideStoreSprites();
void SetTopScreen();
void SetBoardScreen();
void SetCenterStep();
void ShowHint();
void SetFooterButton();
void HideFooterButtons();
void SetSignalShown();
void ShowCase();
extern unsigned char gMessageBank[];
extern SceneCallback gCenterSteps[];
extern int CanEnterChallenge();
extern int GetChallengeThemeNumber();
extern int GetChallengeText();
int GetMessageString();
int HasEnteredChallenge();

/* Page function: the design challenge ("This time around, we're looking for
 * games with this theme:", 0x070020) with its theme, dates and time left.
 * "Enter" works while the player can send in a game; a stamp shows that
 * one was sent. */
void ShowChallengePage(CenterScene *scene, int show, int first, int prepare)
{
  SceneCallback step;
  int leaving;
  unsigned int function;
  unsigned int theme;
  if (prepare == 0)
  {
    leaving = 0;
    if ((show == 0) && (first == 0))
    {
      leaving = 1;
    }
    if (show != 0)
    {
      SetSignalShown(scene, 1, 1);
      /* The casts keep the order of the two stores. */
      function = *(int *)&gCenterSteps[CENTER_STEP_UPDATE_CHALLENGE_PAGE].function;
      *(int *)&step.adjust = gCenterSteps[CENTER_STEP_UPDATE_CHALLENGE_PAGE].adjust - SCENE_CALLBACK_ADJUST;
      *(int *)&step.function = function;
      SetCenterStep(scene, 1, step);
      ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x20)), 0);
      HideFooterButtons(scene);
      scene->footerCallbacks[CENTER_BUTTON_STORE_BACK] = gCenterSteps[CENTER_STEP_PRESS_CHALLENGE_BACK];
      SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 1, 0);
      scene->footerCallbacks[CENTER_BUTTON_STORE_ENTER] = gCenterSteps[CENTER_STEP_PRESS_CHALLENGE_ENTER];
      SetFooterButton(scene, CENTER_BUTTON_STORE_ENTER, 1, 0);
      SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 1, 1);
      SetFooterButton(scene, CENTER_BUTTON_STORE_ENTER, CanEnterChallenge(scene), 1);
      if (first != 0)
      {
        SetTopScreen(scene, 1);
      }
      SetBoardScreen(scene, CENTER_LAYOUT_STORE_T3);
    }
    HideStoreSprites(scene);
    if (leaving != 0)
    {
      ShowCase(scene, 0, 1, 0);
    }
    if (show != 0)
    {
      SetControlVisibility(&scene->enteredStamp, HasEnteredChallenge(scene));
      scene->enteredStamp.x = 0xCB;
      scene->enteredStamp.y = 0x8D;
      SetSpriteAnimationIndex(scene->enteredStamp.image, 0x60);
      theme = GetChallengeThemeNumber(scene);
      DrawChallengeTheme(scene, theme, GetChallengeText(scene), 1);
    }
  }
}
