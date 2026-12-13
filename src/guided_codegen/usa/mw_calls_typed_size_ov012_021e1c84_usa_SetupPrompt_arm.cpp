/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerShipButton ov012_021e1c84_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern MemberCallbackRecord gMakerCallbacks[];
}
/* Callback table entry run by the prompt's first button (MAKER_CB_SHIP_CONFIRMED,
 * 021e6830: fade out to the shipping scene). */
#define CALLBACK_HELP_CONFIRMED 110
#define PROMPT_TEXT_TILE 608

/* Ship button (gameButtons[GAME_BUTTON_SHIP]): asks "Ship it?"
 * (MAKER_MSG_SHIP); its first button runs callback CALLBACK_HELP_CONFIRMED
 * (despite the name, the shipping). */
extern "C" void PressMakerShipButton(MicrogameMaker *scene, MakerWidget *control) {
  ActivateButtonAndPlaySound((u8 *)scene, (u8 *)control, 0, 1, 0);
  SizePromptToText((u8 *)scene, (u8 *)&scene->promptTiles,
                  GetMessageString(gMessageBank, MAKER_MSG_SHIP), PROMPT_TEXT_TILE, 1, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND,
                  20);
  MemberCallbackRecord onFirst;
  onFirst = gMakerCallbacks[CALLBACK_HELP_CONFIRMED];
  onFirst.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2((u8 *)scene, 0, onFirst, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
