#include "wwdiy/microgame_play.h"
#include "wwdiy/save_access.h"

extern "C" {
extern BgLayer gSubBg3;      /* gBgLayers[7], sub BG3 */
extern u8 gSaveWorkBuffer[]; /* SaveManager.workBuffers[0] */
extern u8 gTouchInput[], gSound[];
int IsTouchPanelTouched(u8 *touch);
int ShowsRoundButtons(MicrogamePlay *);
void SetPlayMusicTempo(MicrogamePlay *);
void LoadPlayRoundGame(MicrogamePlay *);
void StopSoundEffect(u8 *sound, int frames);
void ClearSoundHeap(u8 *sound, int slot);
void PlaySoundIfEnabled(u8 *sound, int number);
void SetControlVisibility(void *, int visible);
void SetSpriteAnimationIndex(u8 *image, short animation);
int AddDisplayChild(PlayList *, void *);
void OS_CreateThread(void *thread, void (*entry)(MicrogamePlay *), void *arg, void *stackTop, int stackSize, int priority);
int OS_IsThreadTerminated(void *);
void OS_WakeupThreadDirect(void *);
int OS_JoinThread(void *);
void QueueMicrogameBackground(u8 *display);
void QueueObjectTiles(u8 *display, int target);
void DrawMicrogameBackground(MicrogameRuntime *);
int QueueCanvasToVram(CanvasSurface *, int target, int offset);
void CopyWholeTilemap(BgLayer *, int, u8 *tilemap);
void SetTilemapFormatAndSize(BgLayer *, int, int);
void FillTilemapRange(BgLayer *, int);
int GetPaletteIndexForTarget(int target);
void CopyPaletteRange(PaletteBuffer *, int offset, u8 *source, int sourceOffset, int bytes);
int GetItemStatus(SaveRecord *, int kind, int item);
void SetItemStatus(SaveRecord *, int kind, int item, int status);
void SetItemObtainedDay(SaveRecord *, int kind, int item, u16 day);
}

/* Byte +0x1184 of the display: cleared for an untimed game of the set with
 * music cues, set otherwise; meaning unknown. */
#define DISPLAY_1184 0x1184
/* Music cues of the PLAY_SET_MUSIC_CUES set (see StepPlayMicrogame): 13 games
 * of 4 sequences for each of the two music players. */
#define MUSIC_CUE_GAMES 13
#define MUSIC_CUE_STRIDE 4
#define MUSIC_CUE_PLAY 0x182
#define MUSIC_CUE_PLAY2 0x20E
/* The round buttons jump up one after another, 10 ticks apart from tick 30. */
#define ROUND_BUTTONS 8
#define ROUND_BUTTON_START 30
#define ROUND_BUTTON_DELAY 10
/* The phases of the intro, in ticks; the next are PLAY_COMMAND_ZOOM_TICKS
 * and PLAY_INTRO_TICKS. */
#define INTRO_SCORE_TICKS 15
#define INTRO_LOAD_TICKS 60

/* The virtual slots of a widget list; slot 16 takes a child (the labels
 * are attached again later, so it probably detaches it). */
struct PlayListMethods {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void removeChild(PlayLabel *child);
};
/* Bit 0 of a widget's byte 0x40: drawn. */
struct DrawFlags { u8 drawn : 1; u8 rest : 7; };

/* Step PLAY_STEP_ROUND_INTRO (set by StartPlayRound): the first
 * PLAY_INTRO_TICKS of a round, before the microgame starts. Advances the
 * round's time at the play tempo and runs updateRoundStart; in
 * PLAY_MODE_SINGLE a touch skips to the next phase. The round buttons, if
 * the session shows them, jump up one after another. Then, when the time
 * passes
 * - 15 ticks: shows the new score, takes the title and subtitle off, picks
 *   the creation that will be played (gPlayGame) and starts the thread that
 *   loads it (LoadPlayRoundGame);
 * - PLAY_COMMAND_ZOOM_TICKS: waits for the thread, puts the labels back and
 *   sends the game's graphics to VRAM;
 * - PLAY_INTRO_TICKS: starts the microgame: widget27DC (probably the timer, a
 *   long or a short picture; hidden for an untimed game), the frame in the
 *   creation's two colours, the set's music cue, onCommand, and
 *   PLAY_STEP_COMMAND as the next step. A built-in game with status
 *   ITEM_ARRIVED (new from UpdateDailyRecords) becomes ITEM_OBTAINED, dated
 *   today: playing it once puts it on the shelf. */
extern "C" void StepPlayRoundIntro(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  if (play->paused) {
    scene->whilePaused();
    return;
  }
  play->previousTime = play->time;
  play->time += PLAY_TICKS_PER_FRAME(gPlayTempo);
  if (gPlayMode == PLAY_MODE_SINGLE && IsTouchPanelTouched(gTouchInput)) {
    if (play->previousTime < INTRO_SCORE_TICKS * PLAY_TICK)
      play->time = INTRO_SCORE_TICKS * PLAY_TICK;
    else if (play->previousTime < INTRO_LOAD_TICKS * PLAY_TICK)
      play->time = INTRO_LOAD_TICKS * PLAY_TICK;
    else if (play->previousTime < PLAY_COMMAND_ZOOM_TICKS * PLAY_TICK)
      play->time = PLAY_COMMAND_ZOOM_TICKS * PLAY_TICK;
    else {
      play->time = PLAY_INTRO_TICKS * PLAY_TICK;
      StopSoundEffect(play->music, 0);
    }
  }
  int time = play->time;
  scene->updateRoundStart(time);
  if (ShowsRoundButtons(play)) {
    int ticks = time / PLAY_TICK;
    for (int i = 0; i < ROUND_BUTTONS; ++i) {
      int t = ticks - ROUND_BUTTON_START - i * ROUND_BUTTON_DELAY;
      int y = t * t / 10 + 56;
      PlayButton *button = &play->roundButtons[i];
      ((DrawFlags *)&button->widget.pad2C[0x40 - 0x2C])->drawn = y <= 110;
      play->roundButtons[i].widget.y = y;
    }
  }
  if (play->previousTime < INTRO_SCORE_TICKS * PLAY_TICK && play->time >= INTRO_SCORE_TICKS * PLAY_TICK) {
    scene->showScore();
    ((PlayListMethods *)&play->stepList)->removeChild(&play->labels[PLAY_LABEL_TITLE]);
    ((PlayListMethods *)&play->stepList)->removeChild(&play->labels[PLAY_LABEL_SUBTITLE]);
    switch (gPlayMode) {
    case PLAY_MODE_TEMPO_RISE:
    case PLAY_MODE_SINGLE:
    case PLAY_MODE_THREE:
    case PLAY_MODE_UNTIL_WON:
    case PLAY_MODE_7:
    case PLAY_MODE_11:
      gPlayGame = gSaveManager.EditedGame();
      break;
    case PLAY_MODE_SETS:
    case PLAY_MODE_SETS_TO_BOSS:
      gPlayGame = gSaveWorkBuffer;
      break;
    case PLAY_MODE_SLOT_8:
      gPlayGame = gSaveWorkBuffer;
      break;
    case PLAY_MODE_SLOT_9:
      gPlayGame = gSaveWorkBuffer;
      break;
    case PLAY_MODE_PLAYLIST:
      gPlayGame = gSaveWorkBuffer;
      break;
    }
    if (gPlayMode == PLAY_MODE_SETS && gPlaySet == PLAY_SET_MUSIC_CUES)
      ClearSoundHeap(gSound, (play->gamesInLevel % MUSIC_CUE_GAMES & 1) + 1);
    OS_CreateThread(play->thread, LoadPlayRoundGame, play, (u8 *)play + sizeof(MicrogamePlay), 0x1000, 18);
    OS_WakeupThreadDirect(play->thread);
  } else if (play->previousTime < INTRO_LOAD_TICKS * PLAY_TICK && play->time >= INTRO_LOAD_TICKS * PLAY_TICK) {
    /* Nothing happens at the second phase of the skip above. */
  } else if (play->previousTime < PLAY_COMMAND_ZOOM_TICKS * PLAY_TICK && play->time >= PLAY_COMMAND_ZOOM_TICKS * PLAY_TICK) {
    if (!OS_IsThreadTerminated(play->thread)) {
      OS_WakeupThreadDirect(play->thread);
      OS_JoinThread(play->thread);
    }
    AddDisplayChild(&play->stepList, &play->labels[PLAY_LABEL_TITLE]);
    AddDisplayChild(&play->stepList, &play->labels[PLAY_LABEL_SUBTITLE]);
    QueueMicrogameBackground(play->display);
    QueueObjectTiles(play->display, 0x18);
  }
  if (play->time < PLAY_INTRO_TICKS * PLAY_TICK)
    return;
  for (int i = 0; i < ROUND_BUTTONS; ++i)
    SetControlVisibility(&play->roundButtons[i], 0);
  play->runtime.paused = 0;
  SetSpriteAnimationIndex(play->widget27DC.image, gPlayGame[GAME_LENGTH_SETTING] == 1 ? 2 : 1);
  *(int *)&play->widget27DC.padF8[4] = PLAY_TICKS_PER_FRAME(gPlayTempo);
  SetControlVisibility(&play->widget27DC, !play->runtime.untimed);
  PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_COMMAND);
  SetControlVisibility(&play->labels[PLAY_LABEL_TITLE], 1);
  SetControlVisibility(&play->labels[PLAY_LABEL_SUBTITLE], 1);
  gScreens[0].bg3CharBase = 6;
  gScreens[1].bg3CharBase = 6;
  gScreens[0].bgPriority[0] = 2;
  gScreens[1].bgPriority[0] = 2;
  gScreens[0].bgPriority[2] = 0;
  gScreens[1].bgPriority[2] = 0;
  gScreens[0].bgPriority[3] = 3;
  gScreens[1].bgPriority[3] = 3;
  gScreens[0].layers |= SCREEN_LAYER_BG0;
  gScreens[1].layers |= SCREEN_LAYER_BG0;
  gScreens[0].layers |= SCREEN_LAYER_BG0;
  gScreens[1].layers |= SCREEN_LAYER_BG0;
  QueueCanvasToVram(&play->surfaces[0], 0x14, 0);
  QueueCanvasToVram(&play->surfaces[1], 0x24, 0);
  CopyWholeTilemap(gBgLayers, 0, play->bgResources[0]);
  CopyWholeTilemap(&gSubBg0, 0, play->bgResources[1]);
  SetTilemapFormatAndSize(&gMainBg3, 1, 0);
  SetTilemapFormatAndSize(&gSubBg3, 1, 0);
  FillTilemapRange(&gMainBg3, 0);
  FillTilemapRange(&gSubBg3, 0);
  DrawMicrogameBackground(&play->runtime);
  int color = ((CreationHeader *)gPlayGame)->color;
  int logoColor = ((CreationHeader *)gPlayGame)->logoColor;
  int palette;
  palette = GetPaletteIndexForTarget(0x14);
  CopyPaletteRange(&gPalettes[palette], 0x180, play->resources[2], logoColor * 32, 0x12);
  palette = GetPaletteIndexForTarget(0x14);
  CopyPaletteRange(&gPalettes[palette], 0x192, play->resources[2], (color * 16 + 9) * 2, 0xE);
  palette = GetPaletteIndexForTarget(0x24);
  CopyPaletteRange(&gPalettes[palette], 0x180, play->resources[3], color * 32, 0x20);
  palette = GetPaletteIndexForTarget(0x28);
  CopyPaletteRange(&gPalettes[palette], 0x1E2, play->resources[4], (color * 16 + 1) * 2, 8);
  play->display[DISPLAY_1184] = 1;
  if (gPlayMode == PLAY_MODE_SETS && gPlaySet == PLAY_SET_MUSIC_CUES) {
    int cue = (play->gamesInLevel - 1) % MUSIC_CUE_GAMES * MUSIC_CUE_STRIDE;
    PlaySoundIfEnabled(play->music, cue + MUSIC_CUE_PLAY);
    PlaySoundIfEnabled(play->music2, cue + MUSIC_CUE_PLAY2);
    SetPlayMusicTempo(play);
    if (!play->runtime.untimed)
      play->display[DISPLAY_1184] = 0;
  }
  scene->onCommand();
  if (play->rounds.selectedKind == PLAY_ROUND_BUILTIN && GetItemStatus(&gSaveManager.record, SAVE_KIND_GAME, play->rounds.selectedId) == ITEM_ARRIVED) {
    SetItemStatus(&gSaveManager.record, SAVE_KIND_GAME, play->rounds.selectedId, ITEM_OBTAINED);
    gSaveManager.dirty = 1;
    if (play->rounds.selectedId < SAVE_ITEMS)
      SetItemObtainedDay(&gSaveManager.record, SAVE_KIND_GAME, play->rounds.selectedId, gSaveManager.record.saveDay);
  }
}
