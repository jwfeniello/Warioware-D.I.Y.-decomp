/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStepsOk ov004_021e77b0_usa_CheckMenuRecordLimit
#define gSaveManager target_021a2d24
#define IsStorageCategoryFull target_0202966c
#define GetCompanyListSelection target_021ea560
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define gSound target_020ca010
#define ShowButtonStateAndPlaySound target_02037bd4
#define StartDisplayFade target_02012198
#define ResetMenuSoundState target_02005f8c
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
/* The scene's member functions run on its control (SceneBase.control at
 * 0x38). The callback table holds them as members of the scene; a
 * static_cast to a member of the control base lowers the adjustment by
 * SCENE_CALLBACK_ADJUST, as a stored copy needs. */
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
#define FADE_DONE(s) (*(Callback *)&(s)->fade.done)
#define CALLBACK(index) static_cast<Callback>(gCompanyCallbacks[index])
extern "C" {
extern Action gCompanyCallbacks[];
extern u8 gCompanyRoom, gCompanyLesson, gSaveManager[], gMessageBank[];
extern u8 gSound[];   /* probably the menu music player */
extern Callback gNoCallback;
void ShowButtonStateAndPlaySound(CompanyScene *, CompanySprite *, int, int, int);
void StartDisplayFade(SceneFade *, int, int, int, int);
void ResetMenuSoundState(u8 *, int);
int IsStorageCategoryFull(u8 *, int), GetMessageString(u8 *, int);
short GetCompanyListSelection(CompanyScene *, int);
void SizePromptToText(CompanyScene *, CompanyTilemap *frame, int message, int firstTile, int unknown,
                      int openSound, int closeSound, int buttonRise);
void ShowPromptSingleA(CompanyScene *, Callback, Callback);
}

/* The steps room's OK button (sprites19BC0[5]): starts the selected step
 * (COMPANY_CALLBACK_START_STEP: SelectSceneLevelScript) after a fade out.
 * The last step of a lesson (5 of lesson 0, 7 of lessons 1 and 2) saves a
 * game (probably), so while the games shelf is full a prompt says so
 * instead. */
extern "C" void PressStepsOk(CompanyScene *s, CompanySprite *button) {
  int full;
  int room = gCompanyRoom;
  ShowButtonStateAndPlaySound(s, button, 0, 1, 0);
  full = 0;
  switch (gCompanyLesson) {
  case 0:
    if (IsStorageCategoryFull(gSaveManager, COMPANY_LESSON_GAMES) &&
        GetCompanyListSelection(s, room) == COMPANY_LESSON_0_STEPS - 1)
      full = 1;
    break;
  case 1:
    if (IsStorageCategoryFull(gSaveManager, COMPANY_LESSON_GAMES) &&
        GetCompanyListSelection(s, room) == COMPANY_LESSON_1_STEPS - 1)
      full = 1;
    break;
  case 2:
    if (IsStorageCategoryFull(gSaveManager, COMPANY_LESSON_GAMES) &&
        GetCompanyListSelection(s, room) == COMPANY_LESSON_2_STEPS - 1)
      full = 1;
    break;
  }
  if (full) {
    SizePromptToText(s, &s->windowTilemap2,
                     GetMessageString(gMessageBank, COMPANY_MESSAGE(COMPANY_MSG_GAMES_FULL)),
                     COMPANY_PROMPT_ARGS);
    ShowPromptSingleA(s, gNoCallback, gNoCallback);
    return;
  }
  StartDisplayFade(&s->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
  FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_START_STEP);
  ResetMenuSoundState(gSound, COMPANY_MUSIC_FADE_FRAMES);
}
