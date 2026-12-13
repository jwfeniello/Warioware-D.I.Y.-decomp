/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateDojoBoard ov004_021e9490_usa_AnimateMenuPageTransition
#define LoadTileResourceAt target_02008fac
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define StartScreenFadeOnce target_02005f30
#define ShowTechniqueDetails target_021e5928
#define gBgLayers target_021a0ad0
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
extern u8 gCompanyRoom;
extern short gCompanyEntry;
extern u8 target_020ca010[];   /* probably the menu music player */
void LoadTileResourceAt(BgLayer *, int, CompanyTilemap *), SetControlVisibility(CompanySprite *, int),
    ShowControlWithParams(SceneFade *, int, int, int, int), ResetMenuSoundState(u8 *, int),
    StartScreenFadeOnce(u8 *, int), MoveWidgetToAbsolutePositionAlt(MenuWidget *, short, short, int, int),
    ShowTechniqueDetails(CompanyScene *, int, int);
}

/* The scene's virtual base holds the scene time at +0x20 (offset in
 * vtable[-3]). */
#define SCENE_TIME(s) (*(int *)((u8 *)(s) + ((int *)*(u8 **)(s))[-3] + 32))
#define SUB_BG1 5                  /* gBgLayers[5] */
/* Frames after Start in the problem room. */
#define START_PANELS_TIME 20       /* the problem's panels (widgets[3], [4]) slide in */
#define START_GAME_TIME 80         /* the fade out to the technique's game */
#define PANEL_FRAMES 20
#define BOARD_LAST_FRAME 20

/* Runs every frame in the dojo rooms (probably a step callback: entries
 * 11 and 80 of gCompanyCallbacks). In the problem room, after Start
 * (pageStartTime) it slides the problem's panels in at 20 frames and at
 * 80 fades out to the technique's game (COMPANY_CALLBACK_OPEN_TECHNIQUE).
 * While pageFrame runs it steps the board animation on sub BG1: odd frames
 * 1-17 show tilemaps2E58[0]-[8] (frames 1 and 17 also hide the technique
 * number: dojoSprites[68], [69], problemSprites[0], [1]); frame 19 the
 * room's own board (the dojo's with the selected technique's name and
 * goal, or the problem's). A negative pageFrame plays the same frames
 * backwards first. */
extern "C" void UpdateDojoBoard(CompanyScene *s) {
  int phase = s->pageFrame;
  if (gCompanyRoom == COMPANY_ROOM_PROBLEM) {
    int start = s->pageStartTime;
    if (start) {
      int time = SCENE_TIME(s) - start;
      if (time == START_PANELS_TIME) {
        s->pageFrame = 1;
        MoveWidgetToAbsolutePositionAlt(&s->widgets[3], 0, 0, PANEL_FRAMES, 4);
        MoveWidgetToAbsolutePositionAlt(&s->widgets[4], 0, 0, PANEL_FRAMES, 4);
        StartScreenFadeOnce(target_020ca010, COMPANY_SEQ_PROBLEM_START);
      } else if (time == START_GAME_TIME) {
        ShowControlWithParams(&s->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
        FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_OPEN_TECHNIQUE);
        ResetMenuSoundState(target_020ca010, COMPANY_MUSIC_FADE_FRAMES);
      }
    }
  }
  if (phase) {
    BgLayer *layers = gBgLayers;
    if (phase < 0)
      phase = -phase;
    switch (phase) {
    case 1:
      LoadTileResourceAt(&layers[SUB_BG1], 0, &s->tilemaps2E58[0]);
      SetControlVisibility(&s->dojoSprites[COMPANY_DOJO_NUMBER], 0);
      SetControlVisibility(&s->dojoSprites[COMPANY_DOJO_NUMBER + 1], 0);
      SetControlVisibility(&s->problemSprites[COMPANY_PROBLEM_NUMBER], 0);
      SetControlVisibility(&s->problemSprites[COMPANY_PROBLEM_NUMBER + 1], 0);
      break;
    case 3:
      LoadTileResourceAt(&layers[SUB_BG1], 0, &s->tilemaps2E58[1]);
      break;
    case 5:
      LoadTileResourceAt(&layers[SUB_BG1], 0, &s->tilemaps2E58[2]);
      break;
    case 7:
      LoadTileResourceAt(&layers[SUB_BG1], 0, &s->tilemaps2E58[3]);
      break;
    case 9:
      LoadTileResourceAt(&layers[SUB_BG1], 0, &s->tilemaps2E58[4]);
      break;
    case 11:
      LoadTileResourceAt(&layers[SUB_BG1], 0, &s->tilemaps2E58[5]);
      break;
    case 13:
      LoadTileResourceAt(&layers[SUB_BG1], 0, &s->tilemaps2E58[6]);
      break;
    case 15:
      LoadTileResourceAt(&layers[SUB_BG1], 0, &s->tilemaps2E58[7]);
      break;
    case 17:
      LoadTileResourceAt(&layers[SUB_BG1], 0, &s->tilemaps2E58[8]);
      SetControlVisibility(&s->dojoSprites[COMPANY_DOJO_NUMBER], 0);
      SetControlVisibility(&s->dojoSprites[COMPANY_DOJO_NUMBER + 1], 0);
      SetControlVisibility(&s->problemSprites[COMPANY_PROBLEM_NUMBER], 0);
      SetControlVisibility(&s->problemSprites[COMPANY_PROBLEM_NUMBER + 1], 0);
      break;
    case 19:
      switch (gCompanyRoom) {
      case COMPANY_ROOM_DOJO:
        LoadTileResourceAt(&layers[SUB_BG1], 0, &s->tilemaps2E58[9]);
        ShowTechniqueDetails(s, COMPANY_ROOM_DOJO, gCompanyEntry);
        break;
      case COMPANY_ROOM_PROBLEM:
        LoadTileResourceAt(&layers[SUB_BG1], 0, &s->tilemaps2E58[10]);
        break;
      }
      break;
    }
    ++s->pageFrame;
    if (s->pageFrame > BOARD_LAST_FRAME)
      s->pageFrame = 0;
  }
}
