/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressClassOk ov004_021e7068_usa_SelectMenuStorageCategory
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
#define gSaveManager target_021a2d24
#define gMessageBank target_021a2760
#define ResetMenuSoundState target_02005f8c
#define IsStorageCategoryFull target_0202966c
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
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
extern u8 gCompanyLessonKind, gSaveManager[], gMessageBank[];
extern u8 target_020ca010[];   /* probably the menu music player */
extern Callback gNoCallback;
void ActivateButtonAndPlaySound(CompanyScene *, CompanySprite *, int, int, int);
void ShowControlWithParams(SceneFade *, int, int, int, int);
void ResetMenuSoundState(u8 *, int);
/* Non-zero when the shelf of creations of a kind (SaveKind) is full. */
int IsStorageCategoryFull(u8 *, int);
int GetMessageString(u8 *, int);
void SizePromptToText(CompanyScene *, CompanyTilemap *frame, int message, int firstTile, int unknown,
                      int openSound, int closeSound, int buttonRise);
/* Opens a window with one button and the callbacks after it closes. */
void ShowPromptSingleA(CompanyScene *, Callback, Callback);
}

/* The class room's OK button (classSprites[18]) for the selected lesson
 * kind: games fade out to the lessons room (COMPANY_CALLBACK_CLASS_TO_LESSONS);
 * records and comics start their tutorial (SelectSceneLevelScript),
 * unless the shelf for that kind is full, which a prompt says. */
extern "C" void PressClassOk(CompanyScene *s, CompanySprite *button) {
  ActivateButtonAndPlaySound(s, button, 0, 1, 0);
  switch (gCompanyLessonKind) {
  case COMPANY_LESSON_GAMES:
    ShowControlWithParams(&s->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    s->nextRoom = COMPANY_ROOM_LESSONS;
    FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_CLASS_TO_LESSONS);
    break;
  case COMPANY_LESSON_RECORDS:
    if (IsStorageCategoryFull(gSaveManager, COMPANY_LESSON_RECORDS)) {
      SizePromptToText(s, &s->windowTilemap2,
                       GetMessageString(gMessageBank, COMPANY_MESSAGE(COMPANY_MSG_RECORDS_FULL)),
                       COMPANY_PROMPT_ARGS);
      ShowPromptSingleA(s, gNoCallback, gNoCallback);
      return;
    }
    ShowControlWithParams(&s->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    ResetMenuSoundState(target_020ca010, COMPANY_MUSIC_FADE_FRAMES);
    FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_START_RECORD_LESSON);
    break;
  case COMPANY_LESSON_COMICS:
    if (IsStorageCategoryFull(gSaveManager, COMPANY_LESSON_COMICS)) {
      SizePromptToText(s, &s->windowTilemap2,
                       GetMessageString(gMessageBank, COMPANY_MESSAGE(COMPANY_MSG_COMICS_FULL)),
                       COMPANY_PROMPT_ARGS);
      ShowPromptSingleA(s, gNoCallback, gNoCallback);
      return;
    }
    ShowControlWithParams(&s->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
    ResetMenuSoundState(target_020ca010, COMPANY_MUSIC_FADE_FRAMES);
    FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_START_COMIC_LESSON);
    break;
  }
}
