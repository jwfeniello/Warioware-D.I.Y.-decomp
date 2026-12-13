/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerImportButton ov012_021e2688_usa_ConfigureSelectionPrompt
#define gNoCallback target_020bfc00
#define PlayMotionWithCallback target_0200ee5c
#define gSaveManagerHigh target_021cad24
#define gSound target_020ca010
#define GetFreeObjectTileCount target_0203135c
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ShowPromptSingleA target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
#define StartDisplayFade target_02012198
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern int gMakerArtItem;
extern u8 gSaveManagerHigh[], gSound[], gMakerImporting;
extern MemberCallbackRecord gMakerCallbacks[];
unsigned GetFreeObjectTileCount(int);

void PlaySoundEffect(u8 *, int), ShowSelectionPromptMessage(u8 *, int, u8 *, int),
    ShowPromptSingleA(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    StartDisplayFade(u8 *, int, int, int, int), ResetMenuSoundState(u8 *, int),
    PlayMotionWithCallback(u8 *, int, MemberCallbackRecord);
}
/* Callback table entries: run when the error prompt closes, and when the
 * fade has closed (75 is ConfigureSceneMode, which opens scene 4 to choose
 * the game to import from). */
#define CALLBACK_NO_SPACE_CLOSED 76
#define CALLBACK_OPEN_EDITOR 75
#define PROMPT_TEXT_TILE 608
#define FADE_OUT 2

/* Import button (newPartButtons[PART_BUTTON_IMPORT]): on the art tab with
 * an object chosen and no free art capacity, refuses with "You don't have
 * enough points to import objects!". Otherwise fades out to scene 4
 * (callback CALLBACK_OPEN_EDITOR, despite the name the import source),
 * fades the music, clears two panel callbacks and sets gMakerImporting. */
extern "C" void PressMakerImportButton(MicrogameMaker *scene,
                                                            MakerWidget *control) {
  if (scene->tabGroup.selected == MAKER_TAB_ART && gMakerArtItem &&
      !GetFreeObjectTileCount(*(int *)(gSaveManagerHigh + MAKER_GAME_OFFSET))) {
    PlaySoundEffect(scene->sound, MAKER_SOUND_ERROR);
    ShowSelectionPromptMessage((u8 *)scene, MAKER_MSG_NO_IMPORT_SPACE, (u8 *)&scene->promptTiles, PROMPT_TEXT_TILE);
    MemberCallbackRecord callback = gMakerCallbacks[CALLBACK_NO_SPACE_CLOSED];
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA((u8 *)scene, gNoCallback, callback);
  } else {
    ActivateButtonAndPlaySound((u8 *)scene, (u8 *)control, 0, 1, 0);
    StartDisplayFade((u8 *)&scene->fade, FADE_OUT, 16, 1, 1);
    MemberCallbackRecord callback = gMakerCallbacks[CALLBACK_OPEN_EDITOR];
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->fade.done = callback;
    ResetMenuSoundState(gSound, 16);
    PlayMotionWithCallback((u8 *)&scene->objectNameList, 0, gNoCallback);
    PlayMotionWithCallback((u8 *)&scene->costList, 0, gNoCallback);
    gMakerImporting = 1;
  }
}
