/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmQuitMaker ov012_021e62bc_usa_ShowSceneStatePrompt
#define QuitMaker target_021e662c
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define StopSongPreview target_021e2acc
#define AreGamesEqual target_020308d8
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gSaveManagerHigh[];
extern int gEditLock;
void StopSongPreview(MicrogameMaker *scene, int button);
/* data_021c5d24 (gSaveManager + 0x23000): a pointer to a game, probably
 * the copy as it was saved (save.h calls the word savedCopy). */
extern u8 target_021c5d24[];
extern MemberCallbackRecord gMakerCallbacks[];
int AreGamesEqual(u8 *game, u8 *other);
void QuitMaker(MicrogameMaker *scene);
}
/* Prompt text: first BG1 character (SizePromptToText). */
#define PROMPT_TEXT_TILE 0x260

/* First button of "Quit editing this game?": stops the song preview; when
 * the game is only viewed or has not changed, leaves at once
 * (QuitMaker), otherwise asks "Save?": the first button
 * saves and leaves (MAKER_CB_SAVE_AND_QUIT), the second asks whether to
 * drop the changes (MAKER_CB_ASK_DISCARD). */
extern "C" void ConfirmQuitMaker(MicrogameMaker *scene) {
  StopSongPreview(scene, 0);
  if (gEditLock == MAKER_EDIT_READ_ONLY ||
      AreGamesEqual(*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET), *(u8 **)target_021c5d24)) {
    QuitMaker(scene);
  } else {
    int text = GetMessageString(gMessageBank, MAKER_MSG_SAVE);
    SizePromptToText((u8 *)scene, (u8 *)&scene->promptTiles, text, PROMPT_TEXT_TILE, 1,
                     MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
    MemberCallbackRecord onFirst, onSecond;
    onSecond = gMakerCallbacks[MAKER_CB_ASK_DISCARD];
    onSecond.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    onFirst = gMakerCallbacks[MAKER_CB_SAVE_AND_QUIT];
    onFirst.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2((u8 *)scene, 0, onFirst, onSecond, gNoCallback,
                                    gNoCallback, gNoCallback);
  }
}
