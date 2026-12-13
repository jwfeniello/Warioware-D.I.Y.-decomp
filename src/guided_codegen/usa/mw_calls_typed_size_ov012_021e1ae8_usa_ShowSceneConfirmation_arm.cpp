/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerSaveButton ov012_021e1ae8_usa_ShowSceneConfirmation
#define gNoCallback target_020bfc00
#define PauseSongPreview target_021e2c54
#define SizePromptToText target_020388fc
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern MemberCallbackRecord gMakerCallbacks[];
void PauseSongPreview(u8 *, u8 *);
}

/* Callback table entry run when "Save?" is confirmed (MAKER_CB_SAVE,
 * 021e66c8: the saving window, then the hub stays). */
#define CALLBACK_START_TEST_PLAY 120
/* Prompt text: first BG1 character 0x260 (SizePromptToText). */
#define PROMPT_TEXT_TILE 608

/* Save button (gameButtons[GAME_BUTTON_SAVE]): pauses the song preview if
 * it plays (as the play button would) and asks "Save?"; its first button
 * runs callback CALLBACK_START_TEST_PLAY (despite the name, the save). */
extern "C" void PressMakerSaveButton(MicrogameMaker *scene, MakerWidget *button) {
  ActivateButtonAndPlaySound((u8 *)scene, (u8 *)button, 0, 1, 0);
  if (scene->songState == SONG_PLAYING)
    PauseSongPreview((u8 *)scene, (u8 *)&scene->musicButtons[MUSIC_BUTTON_PLAY]);
  int msg = GetMessageString(gMessageBank, MAKER_MSG_SAVE);
  SizePromptToText((u8 *)scene, (u8 *)&scene->promptTiles, msg, PROMPT_TEXT_TILE, 1, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
  MemberCallbackRecord cb = gMakerCallbacks[CALLBACK_START_TEST_PLAY];
  cb.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2((u8 *)scene, 0, cb, gNoCallback, gNoCallback, gNoCallback,
                  gNoCallback);
}
