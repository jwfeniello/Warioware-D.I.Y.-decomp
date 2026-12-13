/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateResultRoom ov004_021e98b8_usa_AdvanceTimedMenuSequence
#define ResetMenuSoundState target_02005f8c
#define LoadTileResourceAt target_02008fac
#define ShowControlWithParams target_02012198
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define StartScreenFadeOnce target_02005f30
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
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
extern u8 gCompanyDojoResult, gMessageBank[];
extern u8 target_020ca010[];   /* probably the menu music player */
extern Callback gNoCallback;
int GetMessageString(u8 *, int);
void LoadTileResourceAt(BgLayer *, int, CompanyTilemap *), ShowControlWithParams(SceneFade *, int, int, int, int),
    ResetMenuSoundState(u8 *, int), StartScreenFadeOnce(u8 *, int);
void SizePromptToText(CompanyScene *, CompanyTilemap *frame, int message, int firstTile, int unknown,
                      int openSound, int closeSound, int buttonRise);
void ShowPromptChoice2(CompanyScene *, int, Callback, Callback, Callback, Callback,
                                     Callback);
}

/* The scene's virtual base holds the scene time at +0x20 (offset in
 * vtable[-3]). */
#define SCENE_TIME(s) (*(int *)((u8 *)(s) + ((int *)*(u8 **)(s))[-3] + 32))
#define SUB_BG0 4                  /* gBgLayers[4] */
/* The background alternates between two frames, every ANIM_HALF frames. */
#define ANIM_PERIOD 30
#define ANIM_HALF 15
#define TIMER_END 255
/* Frames of the sequence. */
#define JUDGE_1_TIME 23
#define JUDGE_2_TIME 54
#define VERDICT_TIME 100
#define END_TIME 213
#define JUDGE_FADE_FRAMES 8

/* The result room's step: counts the frames since the room started
 * (pageStartTime; after TIMER_END frames it stays at 1, resultTimerDone),
 * animates the background (resultTilemaps[5]/[12] and [6]/[13]) and runs
 * the sequence: two judge frames (fades into COMPANY_CALLBACK_RESULT_FRAME_1
 * and _2), the verdict (COMPANY_CALLBACK_SHOW_RESULT) and at the end, for
 * a passed technique, the fade to its explanation pages, else "Try again?"
 * (yes: the problem again, no: the dojo). */
extern "C" void UpdateResultRoom(CompanyScene *s) {
  BgLayer *layers = gBgLayers;
  u8 frame = 1;
  if (!s->resultTimerDone)
    frame = SCENE_TIME(s) - s->pageStartTime;
  if (frame == TIMER_END)
    s->resultTimerDone = 1;
  int tick = frame % ANIM_PERIOD;
  if (tick == 0) {
    LoadTileResourceAt(&layers[SUB_BG0], 0, &s->resultTilemaps[5]);
    LoadTileResourceAt(layers, 0, &s->resultTilemaps[12]);
  } else if (tick == ANIM_HALF) {
    LoadTileResourceAt(&layers[SUB_BG0], 0, &s->resultTilemaps[6]);
    LoadTileResourceAt(layers, 0, &s->resultTilemaps[13]);
  }
  switch (frame) {
  case JUDGE_1_TIME:
    ShowControlWithParams(&s->fade, SCENE_FADE_OUT, JUDGE_FADE_FRAMES, 1, 1);
    FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_RESULT_FRAME_1);
    ResetMenuSoundState(target_020ca010, COMPANY_MUSIC_FADE_FRAMES);
    return;
  case JUDGE_2_TIME:
    ShowControlWithParams(&s->fade, SCENE_FADE_OUT, JUDGE_FADE_FRAMES, 1, 1);
    FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_RESULT_FRAME_2);
    ResetMenuSoundState(target_020ca010, COMPANY_MUSIC_FADE_FRAMES);
    return;
  case VERDICT_TIME:
    ShowControlWithParams(&s->fade, SCENE_FADE_OUT, JUDGE_FADE_FRAMES, 1, 1);
    FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_SHOW_RESULT);
    ResetMenuSoundState(target_020ca010, COMPANY_MUSIC_FADE_FRAMES);
    return;
  case END_TIME:
    if (gCompanyDojoResult == COMPANY_DOJO_PASSED) {
      s->nextRoom = COMPANY_ROOM_EXPLANATION;
      ShowControlWithParams(&s->fade, SCENE_FADE_OUT, COMPANY_FADE_FRAMES, 1, 1);
      FADE_DONE(s) = CALLBACK(COMPANY_CALLBACK_RESULT_TO_EXPLANATION);
      ResetMenuSoundState(target_020ca010, COMPANY_MUSIC_FADE_FRAMES);
      return;
    }
    SizePromptToText(s, &s->windowTilemap1,
                     GetMessageString(gMessageBank, COMPANY_MESSAGE(COMPANY_MSG_TRY_AGAIN)),
                     COMPANY_PROMPT_ARGS);
    ShowPromptChoice2(s, 0, CALLBACK(COMPANY_CALLBACK_RETRY_YES),
                                    CALLBACK(COMPANY_CALLBACK_RETRY_NO), gNoCallback,
                                    gNoCallback, gNoCallback);
    ResetMenuSoundState(target_020ca010, COMPANY_MUSIC_FADE_FRAMES);
    StartScreenFadeOnce(target_020ca010, COMPANY_SEQ_TRY_AGAIN);
    return;
  }
}
