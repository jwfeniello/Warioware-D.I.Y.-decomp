/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPlayRoundGame ov020_021e490c_usa_LoadRoundSceneData
#define LoadWholeCreation target_0202be60
#define BuildTextGlyphs target_020123a0
#define LoadPlayRoundGame_data_021e8078 target_021e8078
#define gSound target_020ca010
#define SetRomDirectory target_0200136c
#define LoadCreationFile target_0202bcd0
#define RestartMicrogameRuntime target_01ff9d5c
#define DrawRemappedSpriteText target_02039bd8
#define SetMicrogameDisplayGame target_02033aa0
#define LoadMicrogameDisplayBackground target_0203416c
#define BuildObjectAnimationTiles target_02034190
#define LoadSoundGroupIntoHeap target_02005fb0
#define GetGameCommand target_020315e4
/* NAMES END */

#include "wwdiy/microgame_play.h"
#include "wwdiy/save.h"
/* gSaveManager.workBuffers[0] (data_021a5d24), linked as a symbol of its
 * own. */
#define gSaveWorkBuffer target_021a5d24
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
extern SaveManager gSaveManager;
extern u8 gSaveWorkBuffer[], LoadPlayRoundGame_data_021e8078[], gSound[];
extern int gPlayLengthTicks[];
void LoadWholeCreation(SaveManager *, u8 *buffer, int kind, int group, int index),
    SetRomDirectory(u8 *), LoadCreationFile(SaveManager *, u8 *buffer, int kind, int id),
    RestartMicrogameRuntime(MicrogameRuntime *),
    DrawRemappedSpriteText(PlayWidget *, u8 *font, int text, int, int, int),
    SetMicrogameDisplayGame(u8 *display, u8 *game, int), LoadMicrogameDisplayBackground(u8 *display),
    BuildObjectAnimationTiles(u8 *display), LoadSoundGroupIntoHeap(u8 *, int, int),
    BuildTextGlyphs(PlayLabel *, int, int, int, int, int, int, int, int, u8 *, int,
                    u8 *, int, int, int);
int GetGameCommand(u8 *game);
}

/* LoadWholeCreation groups of PLAY_MODE_SLOT_8 and PLAY_MODE_SLOT_9. */
#define SAVE_GROUP_SLOT_8 8
#define SAVE_GROUP_SLOT_9 9
/* Bytes of the game data: two strings (the title and the subtitle), each
 * cut off with a 0 at TITLE_END / SUBTITLE_END. */
#define GAME_TITLE 0x1c
#define GAME_TITLE_END 0x34
#define GAME_SUBTITLE 0x48
#define GAME_SUBTITLE_END 0x5a
/* Microgame length setting of an untimed game (runtime.untimed). */
#define LENGTH_UNTIMED 2
/* The music cues (see ResetConditionalScenePosition). */
#define MUSIC_CUES 13
#define MUSIC_CUE_SLOT_FIRST 1
#define MUSIC_CUE_DATA_FIRST 38

/* Loads the round's microgame (called by the round intro step): in the
 * set modes the round list's selection, in PLAY_MODE_SLOT_8/9 the
 * creation at SaveManagerHigh.unknown28b54 of save group 8 or 9, in
 * PLAY_MODE_PLAYLIST the next id of gPlayList read from the card; the
 * other modes keep the loaded game. Then starts the runtime on gPlayGame
 * with the scene's display (mirrored for PLAY_SET_MIRRORED), paused;
 * untimed for length setting 2 or a boss game. Sets playLength from the
 * length setting and loadTime, draws the command text, gives the display
 * the game's objects and art, and writes the title and subtitle labels.
 * With PLAY_SET_MUSIC_CUES it loads the next music cue's data. */
extern "C" void LoadPlayRoundGame(MicrogamePlay *play) {
  switch (gPlayMode) {
  case PLAY_MODE_TEMPO_RISE:
  case PLAY_MODE_SINGLE:
  case PLAY_MODE_THREE:
  case PLAY_MODE_5:
  case PLAY_MODE_UNTIL_WON:
  case PLAY_MODE_7:
  case PLAY_MODE_11:
    break;
  case PLAY_MODE_SETS:
  case PLAY_MODE_SETS_TO_BOSS:
    LoadWholeCreation(&gSaveManager, gSaveWorkBuffer, SAVE_KIND_GAME,
                           play->rounds.selectedKind, play->rounds.selectedId);
    break;
  case PLAY_MODE_SLOT_8:
    LoadWholeCreation(&gSaveManager, gSaveWorkBuffer, SAVE_KIND_GAME, SAVE_GROUP_SLOT_8,
                           gSaveManagerHigh.unknown28b54);
    break;
  case PLAY_MODE_SLOT_9:
    LoadWholeCreation(&gSaveManager, gSaveWorkBuffer, SAVE_KIND_GAME, SAVE_GROUP_SLOT_9,
                           gSaveManagerHigh.unknown28b54);
    break;
  case PLAY_MODE_PLAYLIST:
    SetRomDirectory(LoadPlayRoundGame_data_021e8078);
    LoadCreationFile(&gSaveManager, gSaveWorkBuffer, SAVE_KIND_GAME,
                           gPlayList[play->gamesPlayed % gPlayListLength]);
    break;
  }
  play->runtime.game = gPlayGame;
  switch (gPlayMode) {
  case PLAY_MODE_SETS:
    if (gPlaySet == PLAY_SET_MIRRORED)
      play->runtime.flipX = 1;
    break;
  }
  play->runtime.display = (Display *)play->display;
  RestartMicrogameRuntime(&play->runtime);
  play->runtime.paused = 1;
  play->runtime.untimed = gPlayGame[GAME_LENGTH_SETTING] == LENGTH_UNTIMED || play->rounds.boss;
  play->playLength = gPlayLengthTicks[gPlayGame[GAME_LENGTH_SETTING]];
  play->loadTime = play->time;
  DrawRemappedSpriteText(&play->commandText, play->fontSmall,
                         GetGameCommand(gPlayGame), 0, 9, 0);
  SetMicrogameDisplayGame(play->display, gPlayGame, 24);
  LoadMicrogameDisplayBackground(play->display);
  BuildObjectAnimationTiles(play->display);
  u8 *title = gPlayGame;
  title[GAME_TITLE_END] = 0;
  u8 *subtitle = gPlayGame;
  subtitle[GAME_SUBTITLE_END] = 0;
  BuildTextGlyphs(&play->labels[PLAY_LABEL_TITLE], play->sprites[PLAY_SPRITES_TEXT].cells, 640, 13,
                  15, 2, 32, 16, 16, title + GAME_TITLE, 1, play->fontSmall, 1, 0, 1);
  BuildTextGlyphs(&play->labels[PLAY_LABEL_SUBTITLE], play->sprites[PLAY_SPRITES_TEXT].cells, 640,
                  25, 15, 2, 32, 16, 16, subtitle + GAME_SUBTITLE, 1, play->fontSmall, 1, 1, 1);
  if (gPlayMode == PLAY_MODE_SETS && gPlaySet == PLAY_SET_MUSIC_CUES) {
    int n = play->gamesInLevel % MUSIC_CUES;
    LoadSoundGroupIntoHeap(gSound, MUSIC_CUE_SLOT_FIRST + (n & 1), MUSIC_CUE_DATA_FIRST + n);
  }
}
