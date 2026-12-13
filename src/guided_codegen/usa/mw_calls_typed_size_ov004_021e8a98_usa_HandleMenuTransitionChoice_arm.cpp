/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnNoticeClosed ov004_021e8a98_usa_HandleMenuTransitionChoice
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define GetLessonProgress target_0202a4b4
#define ShowControlWithParams target_02012198
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowCompanyRoomMessage target_021e4cbc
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
extern u8 gCompanyRoom, gSaveManager[], gSaveManagerHigh[];
void ShowControlWithParams(SceneFade *, int, int, int, int), CommitSaveWithWorkerSync(u8 *),
    ShowCompanyRoomMessage(CompanyScene *, int);
int GetLessonProgress(u8 *, int, int);
}

/* SaveManagerHigh.dirty (wwdiy/save.h) as a byte offset. */
#define HIGH_DIRTY 0xb08
/* The notice whose window opens the brand keyboard (the Super MakerMatic
 * 21 opens: CheckMenuStorageNotifications' notice 4). */
#define NOTICE_GAMES_MAKER 4
#define BRAND_FADE_C8 16
#define BRAND_FADE_FRAMES 8

/* Runs when a notice's speech window has closed (its done): unlocks the
 * scene's input. After notice 4 it fades out to the brand keyboard
 * (COMPANY_CALLBACK_OPEN_BRAND_KEYBOARD); otherwise it writes the save,
 * shows the room's message again and re-reads the record and comic
 * lesson progress. */
extern "C" void OnNoticeClosed(CompanyScene *s, MenuMask *window) {
  s->base.control.flags &= ~SCENE_CONTROL_LOCKED;
  if (window->id == NOTICE_GAMES_MAKER) {
    s->fade.engines = BRAND_FADE_C8;
    ShowControlWithParams(&s->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, BRAND_FADE_FRAMES, 1);
    FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_OPEN_BRAND_KEYBOARD);
    return;
  }
  gSaveManagerHigh[HIGH_DIRTY] = 1;
  if (gSaveManagerHigh[HIGH_DIRTY])
    CommitSaveWithWorkerSync(gSaveManager);
  ShowCompanyRoomMessage(s, gCompanyRoom);
  s->recordProgress = GetLessonProgress(gSaveManager, COMPANY_LESSON_RECORDS, 0);
  s->comicProgress = GetLessonProgress(gSaveManager, COMPANY_LESSON_COMICS, 0);
}
