#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern MemberCallbackRecord gMakerCallbacks[], gNoCallback;
extern int gMakerArtItem, gMakerAssemblyItem;
extern u8 gSaveManagerHigh[], gMessageBank[];
int IsObjectRuleSlotUsed(u8 *, int, int);
void PlaySoundEffect(u8 *, int);
void SetLargePromptLayoutMessage(u8 *, int, u8 *, int);
void ShowPromptSingleA(u8 *, MemberCallbackRecord, MemberCallbackRecord);
void ShowPromptChoice2(u8 *, int, MemberCallbackRecord, MemberCallbackRecord, MemberCallbackRecord, MemberCallbackRecord,
                       MemberCallbackRecord);
int GetMessageString(u8 *, int);
void SizePromptToText(u8 *, u8 *, int, int, int, int, int, int);
void ShowButtonStateAndPlaySound(u8 *, u8 *, int, int, int);
}
/* Callback table entries: what the prompt's first button does. */
#define CALLBACK_DELETE_BACKGROUND 35
#define CALLBACK_DELETE_OBJECT 43
#define CALLBACK_OBJECT_PROMPT_OPENED 22
#define CALLBACK_OBJECT_PROMPT_CLOSED 79
#define CALLBACK_DELETE_SONG 78
#define CALLBACK_DELETE_ASSEMBLY 38
#define PROMPT_TEXT_TILE 0x260
#define SHOW_MESSAGE(id) \
  { \
    int message = GetMessageString(gMessageBank, id); \
    SizePromptToText((u8 *)scene, (u8 *)&scene->errorPromptTiles, message, PROMPT_TEXT_TILE, 1, \
                     MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20); \
  }

/* The Delete button: asks before deleting the chosen part ("Delete this
 * background?", "Delete this object?", "Delete this phrase?", "Delete this
 * AI?", "Delete this command message?"). An object with AI is refused: "This
 * object already has AI set, so you can't delete it!". */
extern "C" void PressMakerDeleteButton(MicrogameMaker *scene, MakerWidget *control) {
  switch (scene->tabGroup.selected) {
  case MAKER_TAB_ART:
    if (gMakerArtItem == 0) {
      ShowButtonStateAndPlaySound((u8 *)scene, (u8 *)control, 0, 1, 0);
      SHOW_MESSAGE(0xa000b)
      MemberCallbackRecord callback = gMakerCallbacks[CALLBACK_DELETE_BACKGROUND];
      callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      ShowPromptChoice2((u8 *)scene, 0, callback, gNoCallback, gNoCallback, gNoCallback, gNoCallback);
    } else if (!IsObjectRuleSlotUsed(*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET), gMakerArtItem - 1, 0)) {
      ShowButtonStateAndPlaySound((u8 *)scene, (u8 *)control, 0, 1, 0);
      SetLargePromptLayoutMessage((u8 *)scene, 0xa000f, (u8 *)&scene->errorPromptTiles, PROMPT_TEXT_TILE);
      MemberCallbackRecord callback, opened, closed;
      closed = gMakerCallbacks[CALLBACK_OBJECT_PROMPT_CLOSED];
      closed.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      opened = gMakerCallbacks[CALLBACK_OBJECT_PROMPT_OPENED];
      opened.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      callback = gMakerCallbacks[CALLBACK_DELETE_OBJECT];
      callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      ShowPromptChoice2((u8 *)scene, 0, callback, gNoCallback, opened, closed, gNoCallback);
    } else {
      PlaySoundEffect(scene->sound, MAKER_SOUND_ERROR);
      SHOW_MESSAGE(0xa0010)
      ShowPromptSingleA((u8 *)scene, gNoCallback, gNoCallback);
    }
    break;
  case MAKER_TAB_MUSIC: {
    ShowButtonStateAndPlaySound((u8 *)scene, (u8 *)control, 0, 1, 0);
    SHOW_MESSAGE(0xa000e)
    MemberCallbackRecord callback = gMakerCallbacks[CALLBACK_DELETE_SONG];
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2((u8 *)scene, 0, callback, gNoCallback, gNoCallback, gNoCallback, gNoCallback);
    break;
  }
  case MAKER_TAB_ASSEMBLY: {
    ShowButtonStateAndPlaySound((u8 *)scene, (u8 *)control, 0, 1, 0);
    SHOW_MESSAGE(gMakerAssemblyItem + 0xa000c)
    MemberCallbackRecord callback = gMakerCallbacks[CALLBACK_DELETE_ASSEMBLY];
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2((u8 *)scene, 0, callback, gNoCallback, gNoCallback, gNoCallback, gNoCallback);
    break;
  }
  }
}
