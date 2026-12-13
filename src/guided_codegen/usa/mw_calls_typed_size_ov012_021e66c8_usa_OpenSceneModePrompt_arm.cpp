/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveMakerGame ov012_021e66c8_usa_OpenSceneModePrompt
#define GetScenePromptConfig target_0203a2dc
#define gEditLock target_021a2c24
#define PickMakerSavingMessage target_021e9da8
#define ShowPromptPlain target_020386ec
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern MemberCallbackRecord gMakerCallbacks[];
extern int gEditLock;
extern u8 target_0219f010[];
/* "Saving game!" (message 0 of bank 0, MesgCommonW.bmg), or after 30
 * minutes of play one of the break reminders 5-7. */
int PickMakerSavingMessage(MicrogameMaker *scene);
void ShowPromptPlain(u8 *scene, u8 *sprite, MemberCallbackRecord callback),
    SetSpriteAnimationIndex(u8 *image, int animation), GetScenePromptConfig(u8 *sprite, int style),
    PlaySoundEffect(u8 *sound, int effect);
}
/* Prompt text: first BG1 character (SizePromptToText). */
#define PROMPT_TEXT_TILE 0x260

/* Opens the saving window, the first button of the save button's "Save?": the saving message, the
 * saving sprite with a style by edit lock, the save sound, and the
 * system busy flag; when the sprite's animation ends, MAKER_CB_KEEP_EDITING
 * runs: the hub then saves and stays (RestoreSaveDataBufferSlot0_021e6800). */
extern "C" void SaveMakerGame(MicrogameMaker *scene) {
  int text = GetMessageString(gMessageBank, PickMakerSavingMessage(scene));
  SizePromptToText((u8 *)scene, (u8 *)&scene->promptTiles, text, PROMPT_TEXT_TILE, 1,
                   MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
  ShowPromptPlain((u8 *)scene, scene->promptSprite, gNoCallback);
  /* The sprite's image, addressed as byte 0xC8 of promptSprite: through
   * MAKER_PROMPT_SPRITE(scene)->image the address is added up in another
   * order. */
  SetSpriteAnimationIndex(&scene->promptSprite[0xC8], MAKER_SAVING_ANIMATION);
  MemberCallbackRecord done = gMakerCallbacks[MAKER_CB_KEEP_EDITING];
  done.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&MAKER_PROMPT_SPRITE(scene)->done = done;
  switch (gEditLock) {
  case MAKER_EDIT_FREE:
  case MAKER_EDIT_LESSON:
    GetScenePromptConfig(scene->promptSprite, 2);
    break;
  case MAKER_EDIT_2:
    GetScenePromptConfig(scene->promptSprite, 4);
    break;
  case MAKER_EDIT_3:
    GetScenePromptConfig(scene->promptSprite, 3);
    break;
  }
  PlaySoundEffect(scene->sound, MAKER_SOUND_SAVE);
  target_0219f010[MAKER_SYSTEM_BUSY] = 1;
}
