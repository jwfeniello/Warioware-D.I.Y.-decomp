/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterSelectedDoor ov004_021e6a6c_usa_StartMenuSlotTransition
#define ShowButtonStateAndPlaySound target_02037bd4
#define gSound target_020ca010
#define StartDisplayFade target_02012198
#define HideMenuSlotControls target_021e612c
#define ResetMenuSoundState target_02005f8c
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
extern u8 gCompanyDoor;
extern u8 gSound[];   /* probably the menu music player */
void ShowButtonStateAndPlaySound(CompanyScene *, CompanySprite *, int, int, int);
void StartDisplayFade(SceneFade *, int, int, int, int);
void HideMenuSlotControls(CompanyScene *, int);
void ResetMenuSoundState(u8 *, int);
}

/* The lobby's OK button (lobbySprites[7]): fades out to the room behind
 * the selected door (class, jobs or dojo; COMPANY_CALLBACK_ENTER_DOOR:
 * SwitchMenuDisplayMode). The button is activated twice, as in the
 * retail code. */
extern "C" void EnterSelectedDoor(CompanyScene *s, CompanySprite *button) {
  signed char next = COMPANY_ROOM_LOBBY;
  u8 door = gCompanyDoor;
  ShowButtonStateAndPlaySound(s, button, 0, 1, 0);
  switch (door) {
  case COMPANY_DOOR_DOJO:
    next = COMPANY_ROOM_DOJO;
    break;
  case COMPANY_DOOR_CLASS:
    next = COMPANY_ROOM_CLASS;
    break;
  case COMPANY_DOOR_JOBS:
    next = COMPANY_ROOM_JOBS;
    break;
  }
  s->nextRoom = next;
  ShowButtonStateAndPlaySound(s, button, 0, 1, 0);
  HideMenuSlotControls(s, 1);
  StartDisplayFade(&s->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
  FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_ENTER_DOOR);
  ResetMenuSoundState(gSound, COMPANY_MUSIC_FADE_FRAMES);
}
