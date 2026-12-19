/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressObjectCopyButton ov012_021e27f4_usa_CheckSelectedEntryCapacity
#define CountObjectArtBlocks target_02031188
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetFreeObjectTileCount target_0203135c
#define GetMessageString target_0200c3cc
#define PlaySoundEffect target_02005ba4
#define SetLargePromptLayoutMessage target_02038ab8
#define ShowPromptSingleA target_02038514
#define ShowButtonStateAndPlaySound target_02037bd4
#define StartMotionDelay target_0200f274
#define DrawPromptTextLayer target_02038ca0
#define MoveDisplayObjectTo target_0200f084
#define gSaveManagerHigh target_021cad24
#define gWorkCreation target_021b5d24
#define CountArtBlocks target_02031200
#define HasExtendedRuleTime target_02030de4
#define SetMotionReverse target_0200ee2c
#define RestoreMakerPanels target_021e3f2c
#define FillTilemapRange target_02008e20
#define SizePromptToText target_020388fc
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern MemberCallbackRecord gMakerCallbacks[], gNoCallback;
extern u8 *MAKER_GAME_SYMBOL, gSaveManagerHigh[], gWorkCreation[],
    gMessageBank[];
extern int gMakerArtItem, gMakerObject;
unsigned short CountObjectArtBlocks(u8 *, int), GetFreeObjectTileCount(u8 *);
int CountArtBlocks(u8 *, int, int), GetMessageString(u8 *, int),
    HasExtendedRuleTime(u8 *);
void PlaySoundEffect(u8 *, int), SetLargePromptLayoutMessage(u8 *, int, u8 *, int),
    ShowPromptSingleA(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    ShowButtonStateAndPlaySound(u8 *, int, int, int, int), StartMotionDelay(u8 *, int),
    DrawPromptTextLayer(u8 *, u8 *, int), SetControlVisibility(u8 *, int),
    MoveDisplayObjectTo(u8 *, int, int, int, int), SetMotionReverse(u8 *, int),
    RestoreMakerPanels(u8 *), FillTilemapRange(u8 *, int),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int);
}

/* Callback table entries: after the "too big" prompt, and when the scene's
 * control animation ends (the copy screen is in place). */
#define CALLBACK_TOO_BIG_CLOSED 74
#define CALLBACK_COPY_READY 73
#define PROMPT_TEXT_TILE 0x260
#define ART_LIST_COPY_X (-36)

/* The art blocks an object uses, as 16 bits. The template keeps the argument
 * types the retail code passes. */
template <class A0, class A1>
inline unsigned short entrySize(const A0 &data, const A1 &index) {
  return CountObjectArtBlocks(data, index);
}

/* Copy button of the art tab: when the chosen object's art does not fit
 * in the free capacity, refuses with the "too big" prompt. Otherwise
 * starts choosing the copy target: locks input, restarts the scene's
 * control animation (callback CALLBACK_COPY_READY at its end), shows the
 * "pick the target" prompt background, hides art buttons 0 and 33, moves
 * the art list 36 pixels left and keeps the copy's cost in copyCost. */
extern "C" void PressObjectCopyButton(MicrogameMaker *scene,
                                                              int button) {
  u8 **owner = &MAKER_GAME_SYMBOL;
  u8 *data = *owner;
  unsigned short needed = entrySize(data, gMakerArtItem - 1);
  int fits = needed <= (unsigned)GetFreeObjectTileCount(data);
  if (!fits) {
    PlaySoundEffect(scene->sound, MAKER_SOUND_ERROR);
    SetLargePromptLayoutMessage((u8 *)scene, MAKER_MSG_COPY_TOO_BIG, (u8 *)&scene->errorPromptTiles, PROMPT_TEXT_TILE);
    MemberCallbackRecord cb = gMakerCallbacks[CALLBACK_TOO_BIG_CLOSED];
    cb.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA((u8 *)scene, gNoCallback, cb);
    return;
  }
  ShowButtonStateAndPlaySound((u8 *)scene, button, 0, 1, 0);
  StartMotionDelay((u8 *)&scene->base.control, MAKER_ANIMATION_CLOSE);
  MemberCallbackRecord cb = gMakerCallbacks[CALLBACK_COPY_READY];
  cb.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->base.control.done = cb;
  scene->base.control.flags |= MAKER_LOCKED;
  DrawPromptTextLayer((u8 *)scene, (u8 *)&scene->promptImage,
                  GetMessageString(gMessageBank, MAKER_MSG_PICK_COPY_TARGET));
  SetControlVisibility((u8 *)&scene->artButtons[ART_BUTTON_BACKGROUND], 0);
  SetControlVisibility((u8 *)&scene->artButtons[33], 0);
  MoveDisplayObjectTo((u8 *)&scene->artList, ART_LIST_COPY_X, 0, 8, 4);
  scene->copyCost = CountObjectArtBlocks(*owner, gMakerArtItem - 1);
}
