/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStepsBack ov004_021e7974_usa_UpdateSceneControls
#define ShowButtonStateAndPlaySound target_02037bd4
#define StartDisplayFade target_02012198
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern SceneCallback gCompanyCallbacks[];
void ShowButtonStateAndPlaySound(CompanyScene *, CompanySprite *, int, int, int);
void StartDisplayFade(SceneFade *, int, int, int, int);
}

/* The steps room's back button (sprites19BC0[6]): fades out to the
 * lessons room (COMPANY_CALLBACK_STEPS_TO_LESSONS: SwitchMenuDisplayMode),
 * which keeps its selection (unknown2B4A). */
extern "C" void PressStepsBack(CompanyScene *s, CompanySprite *button) {
  s->nextRoom = COMPANY_ROOM_LESSONS;
  ShowButtonStateAndPlaySound(s, button, 0, 1, 0);
  StartDisplayFade(&s->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
  {
    SceneCallback callback = gCompanyCallbacks[COMPANY_CALLBACK_STEPS_TO_LESSONS];
    callback.adjust -= SCENE_CALLBACK_ADJUST;
    s->fade.done = callback;
  }
  s->unknown2B4A = 1;
}
