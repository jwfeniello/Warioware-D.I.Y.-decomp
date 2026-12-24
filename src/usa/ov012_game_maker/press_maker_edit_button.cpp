#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern MemberCallbackRecord gMakerCallbacks[], gNoCallback;
extern int gMakerArtItem, gMakerAssemblyItem, gMakerInfoItem;
extern u8 *gSaveWriteRecord, gSaveManagerHigh[], gMessageBank[], gSound[];
int IsObjectSlotUsed(u8 *, int);
unsigned short GetFreeObjectTileCount(u8 *);
int CountUsedObjectSlots(u8 *);
void PlaySoundEffect(u8 *, int);
void SetLargePromptLayoutMessage(u8 *, int, u8 *, int);
void ShowPromptSingleA(u8 *, MemberCallbackRecord, MemberCallbackRecord);
int GetMessageString(u8 *, int);
void SizePromptToText(u8 *, u8 *, int, int, int, int, int, int);
int IsMakerCommandLocked(MicrogameMaker *), IsMakerTitleLocked(MicrogameMaker *), IsMakerLengthLocked(MicrogameMaker *),
    IsMakerBackgroundLocked(MicrogameMaker *), IsMakerObjectLocked(MicrogameMaker *, int), IsMakerSongLocked(MicrogameMaker *),
    IsMakerRulesLocked(MicrogameMaker *);
void ShowButtonStateAndPlaySound(u8 *, u8 *, int, int, int);
void StartMotionDelay(u8 *, int);
void DrawPromptTextLayer(u8 *, u8 *, int);
void StartDisplayFade(u8 *, int, int, int, int);
void StopMusic(u8 *, int);
void PlayMotionWithCallback(u8 *, int, MemberCallbackRecord);
}
/* Callback table entries: after "not enough points", the editors of this
 * screen (the command text, the title, the length), and the end of the fade. */
#define CALLBACK_NO_SPACE_CLOSED 113
#define CALLBACK_EDIT_COMMAND 36
#define CALLBACK_EDIT_TITLE 56
#define CALLBACK_EDIT_LENGTH 84
#define CALLBACK_OPEN_EDITOR 114
#define PROMPT_TEXT_TILE 0x260
#define FADE_OUT 2
/* A locked part is only looked at: its button turns into "view". */
#define PRESS(locked) ShowButtonStateAndPlaySound((u8 *)scene, (u8 *)control, 0, (locked) ? 3 : 1, 0)
#define PRESS2(locked) ShowButtonStateAndPlaySound((u8 *)scene, (u8 *)control, 0, !(locked) ? 1 : 3, 0)

/* The Edit button of the chosen item. Refuses a new object without free
 * capacity ("You don't have enough points to make a new object!") and the AI
 * of a game without objects ("You need at least one object before you can
 * set AI!"). The command text, the title and the length are edited on this
 * screen; anything else fades out to its editor. */
extern "C" void PressMakerEditButton(MicrogameMaker *scene, MakerWidget *control) {
  switch (scene->tabGroup.selected) {
  case MAKER_TAB_ART: {
    int object = gMakerArtItem - 1;
    if (object >= 0) {
      u8 *&game = gSaveWriteRecord;
      if (!IsObjectSlotUsed(game, object) && !GetFreeObjectTileCount(game)) {
        PlaySoundEffect(scene->sound, MAKER_SOUND_ERROR);
        SetLargePromptLayoutMessage((u8 *)scene, 0xa000a, (u8 *)&scene->errorPromptTiles, PROMPT_TEXT_TILE);
        MemberCallbackRecord callback = gMakerCallbacks[CALLBACK_NO_SPACE_CLOSED];
        callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
        ShowPromptSingleA((u8 *)scene, gNoCallback, callback);
        return;
      }
    }
    break;
  }
  case MAKER_TAB_ASSEMBLY:
    switch (gMakerAssemblyItem) {
    case ASSEMBLY_RULES:
      if (gMakerAssemblyItem == ASSEMBLY_RULES && CountUsedObjectSlots(*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET)) == 0) {
        PlaySoundEffect(scene->sound, MAKER_SOUND_ERROR);
        int message = GetMessageString(gMessageBank, 0xa0009);
        SizePromptToText((u8 *)scene, (u8 *)&scene->errorPromptTiles, message, PROMPT_TEXT_TILE, 1,
                         MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
        ShowPromptSingleA((u8 *)scene, gNoCallback, gNoCallback);
        return;
      }
      break;
    case ASSEMBLY_COMMAND: {
      PRESS(IsMakerCommandLocked(scene));
      scene->base.control.flags |= MAKER_LOCKED;
      StartMotionDelay((u8 *)&scene->base.control, MAKER_ANIMATION_CLOSE);
      MemberCallbackRecord callback = gMakerCallbacks[CALLBACK_EDIT_COMMAND];
      callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      *(MemberCallbackRecord *)&scene->base.control.done = callback;
      return;
    }
    }
    break;
  case MAKER_TAB_INFO:
    switch (gMakerInfoItem) {
    case INFO_TITLE: {
      PRESS(IsMakerTitleLocked(scene));
      scene->base.control.flags |= MAKER_LOCKED;
      StartMotionDelay((u8 *)&scene->base.control, MAKER_ANIMATION_CLOSE);
      MemberCallbackRecord callback = gMakerCallbacks[CALLBACK_EDIT_TITLE];
      callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      *(MemberCallbackRecord *)&scene->base.control.done = callback;
      return;
    }
    case INFO_LENGTH: {
      PRESS(IsMakerLengthLocked(scene));
      scene->base.control.flags |= MAKER_LOCKED;
      StartMotionDelay((u8 *)&scene->base.control, MAKER_ANIMATION_CLOSE);
      MemberCallbackRecord callback = gMakerCallbacks[CALLBACK_EDIT_LENGTH];
      callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      *(MemberCallbackRecord *)&scene->base.control.done = callback;
      DrawPromptTextLayer((u8 *)scene, (u8 *)&scene->promptImage, GetMessageString(gMessageBank, 0xa001d));
      return;
    }
    }
    break;
  }

  switch (scene->tabGroup.selected) {
  case MAKER_TAB_ART:
    if (gMakerArtItem == 0)
      PRESS2(IsMakerBackgroundLocked(scene));
    else
      PRESS2(IsMakerObjectLocked(scene, gMakerArtItem - 1));
    break;
  case MAKER_TAB_MUSIC:
    PRESS2(IsMakerSongLocked(scene));
    break;
  case MAKER_TAB_ASSEMBLY:
    if (gMakerAssemblyItem == ASSEMBLY_RULES)
      PRESS2(IsMakerRulesLocked(scene));
    else
      PRESS2(IsMakerCommandLocked(scene));
    break;
  case MAKER_TAB_INFO:
    if (gMakerInfoItem == INFO_TITLE)
      PRESS2(IsMakerTitleLocked(scene));
    else
      PRESS2(IsMakerLengthLocked(scene));
    break;
  }
  StartDisplayFade((u8 *)&scene->fade, FADE_OUT, 16, 1, 1);
  MemberCallbackRecord callback = gMakerCallbacks[CALLBACK_OPEN_EDITOR];
  callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->fade.done = callback;
  StopMusic(gSound, 16);
  if (scene->tabGroup.selected == MAKER_TAB_ART && gMakerArtItem) {
    PlayMotionWithCallback((u8 *)&scene->objectNameList, 0, gNoCallback);
    PlayMotionWithCallback((u8 *)&scene->costList, 0, gNoCallback);
  }
}
