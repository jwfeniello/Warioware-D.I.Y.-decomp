/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressExplanationDone ov004_021e854c_usa_UpdateSceneControls
#define gSound target_020ca010
#define ShowButtonStateAndPlaySound target_02037bd4
#define ResetMenuSoundState target_02005f8c
#define StartDisplayFade target_02012198
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern u8 gSound[];   /* probably the menu music player */
extern SceneCallback gCompanyCallbacks[];
void ShowButtonStateAndPlaySound(CompanyScene *, CompanySprite *, int, int, int);
void ResetMenuSoundState(u8 *, int);
void StartDisplayFade(SceneFade *, int, int, int, int);
}

/* fade.engines as constructed; the page turns lower it (0x20). */
#define FADE_C8_DEFAULT 48

/* The explanation pages' done button (hintSprites[6], enabled on the last
 * page): fades out to the dojo (COMPANY_CALLBACK_EXPLANATION_TO_DOJO:
 * SwitchMenuDisplayMode) and restores fade.engines. */
extern "C" void PressExplanationDone(CompanyScene *s, CompanySprite *button) {
  s->nextRoom = COMPANY_ROOM_DOJO;
  ShowButtonStateAndPlaySound(s, button, 0, 1, 0);
  StartDisplayFade(&s->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
  {
    SceneCallback callback = gCompanyCallbacks[COMPANY_CALLBACK_EXPLANATION_TO_DOJO];
    callback.adjust -= SCENE_CALLBACK_ADJUST;
    s->fade.done = callback;
  }
  s->fade.engines = FADE_C8_DEFAULT;
  ResetMenuSoundState(gSound, COMPANY_MUSIC_FADE_FRAMES);
}
