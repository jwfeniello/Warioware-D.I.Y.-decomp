/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckSelectedEntryCapacity ov012_021e27f4_usa_CheckSelectedEntryCapacity
#define CountObjectArtBlocks target_02031188
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetFreeObjectTileCount target_0203135c
#define GetMessageString target_0200c3cc
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
#define DrawEditorPromptBackground target_02038ca0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gSaveManagerHigh target_021cad24
#define gBgLayers target_021a0ad0
#define CountArtBlocks target_02031200
#define HasExtendedRuleTime target_02030de4
#define SetAnimationActive target_0200ee2c
#define ShowCreationModePanel target_021e3f2c
#define FillTilemapRange target_02008e20
#define SizePromptToText target_020388fc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021ecd00[], gNoCallback;
extern u8 *target_021cb850, gSaveManagerHigh[], target_021b5d24[],
    gMessageBank[], gBgLayers[];
extern int target_021a2ca8, target_021a2c98;
unsigned short CountObjectArtBlocks(u8 *, int), GetFreeObjectTileCount(u8 *);
int CountArtBlocks(u8 *, int, int), GetMessageString(u8 *, int),
    HasExtendedRuleTime(u8 *);
void PlaySoundEffect(u8 *, int), ShowSelectionPromptMessage(u8 *, int, u8 *, int),
    ConfigurePromptWindow_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    ActivateButtonAndPlaySound(u8 *, int, int, int, int), RestartControlAnimation(u8 *, int),
    DrawEditorPromptBackground(u8 *, u8 *, int), SetControlVisibility(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int), SetAnimationActive(u8 *, int),
    ShowCreationModePanel(u8 *), FillTilemapRange(u8 *, int),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int);
}

template <class A0, class A1>
inline unsigned short entrySize(const A0 &data, const A1 &index) {
  return CountObjectArtBlocks(data, index);
}

extern "C" void CheckSelectedEntryCapacity(u8 *scene,
                                                              int event) {
  u8 **owner = &target_021cb850;
  u8 *data = *owner;
  unsigned short needed = entrySize(data, target_021a2ca8 - 1);
  int fits = needed <= (unsigned)GetFreeObjectTileCount(data);
  if (!fits) {
    PlaySoundEffect(scene + 0x285c, 3);
    ShowSelectionPromptMessage(scene, 655367, scene + 0x27f8, 0x260);
    MemberCallbackRecord cb = target_021ecd00[74];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(scene, gNoCallback, cb);
    return;
  }
  ActivateButtonAndPlaySound(scene, event, 0, 1, 0);
  RestartControlAnimation(scene + 56, 8);
  MemberCallbackRecord cb = target_021ecd00[73];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 236) = cb;
  scene[88] |= 128;
  DrawEditorPromptBackground(scene, scene + 0x2578,
                  GetMessageString(gMessageBank, 0xa0019));
  SetControlVisibility(scene + 0x9a54, 0);
  SetControlVisibility(scene + 0xc9c4, 0);
  MoveWidgetToAbsolutePositionAlt(scene + 0x997c, -36, 0, 8, 4);
  *(int *)(scene + 0x1e814) = CountObjectArtBlocks(*owner, target_021a2ca8 - 1);
}