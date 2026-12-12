/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmAnimationRecordSlot ov017_021f9248_usa_ConfirmAnimationRecordSlot
#define GetObjectAnimationByte16 target_02031458
#define CountObjectAnimations target_02031408
#define GetObjectFrameTileCount target_0203127c
#define GetFreeObjectTileCount target_0203135c
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ResetSelectedGraphicsTool target_021f944c
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptWindow_02038514 target_02038514
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02205524[];
extern u8 *target_021cb850;
extern int target_021a2c64;
int GetObjectAnimationByte16(u8 *, int, int), CountObjectAnimations(u8 *, int);
unsigned GetObjectFrameTileCount(u8 *, int), GetFreeObjectTileCount(u8 *);
void PlaySoundEffect(u8 *, int), ShowSelectionPromptMessage(u8 *, int, u8 *, int),
    ResetSelectedGraphicsTool(u8 *);
}

static inline int hasCapacity(u8 *data, int slot) {
  unsigned count = GetObjectFrameTileCount(data, slot);
  return count <= GetFreeObjectTileCount(data);
}

extern "C" void ConfirmAnimationRecordSlot(u8 *s,
                                                              u8 *widget) {
  u8 **const model = &target_021cb850;
  if (!GetObjectAnimationByte16(*model, target_021a2c64, *(int *)(s + 0xfbd0)) &&
      !hasCapacity(*model, target_021a2c64)) {
    PlaySoundEffect(s + 0x2668, 3);
    ShowSelectionPromptMessage(s, 0x100001, s + 0x2604, 512);
    MemberCallbackRecord cb = target_02205524[81];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(s, target_020bfc00, cb);
  } else if (CountObjectAnimations(*model, target_021a2c64) == 1 &&
             GetObjectAnimationByte16(*model, target_021a2c64, *(int *)(s + 0xfbd0))) {
    ActivateButtonAndPlaySound(s, widget, 0, 1, 0);
    int msg = GetMessageString(gMessageBank, 0x100006);
    SizePromptToText(s, s + 0x2604, msg, 512, 1, 11, 12, 20);
    MemberCallbackRecord cb = target_02205524[80];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(s, 0, cb, target_020bfc00, target_020bfc00, target_020bfc00,
                    target_020bfc00);
  } else {
    ActivateButtonAndPlaySound(s, widget, 0, 1, 0);
    ResetSelectedGraphicsTool(s);
  }
}
