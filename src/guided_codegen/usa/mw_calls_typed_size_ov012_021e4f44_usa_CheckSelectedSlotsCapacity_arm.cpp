/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckSelectedSlotsCapacity ov012_021e4f44_usa_CheckSelectedSlotsCapacity
#define SetAnimationActive target_0200ee2c
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define GetFreeObjectTileCount target_0203135c
#define CountArtBlocks target_02031200
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gMessageBank target_021a2760
#define gBgLayers target_021a0ad0
#define gSaveManager target_021a2d24
#define CountObjectArtBlocks target_02031188
#define GetMessageString target_0200c3cc
#define HasExtendedRuleTime target_02030de4
#define DrawEditorPromptBackground target_02038ca0
#define SetControlVisibility target_0200ea20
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
extern u8 gSaveManager[];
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

extern "C" void CheckSelectedSlotsCapacity(u8 *scene,
                                                              int event) {
  unsigned short available = GetFreeObjectTileCount(target_021b5d24);
  int needed = 0;
  for (int i = 0; i < 4; i++)
    if ((scene + i)[0x1e828])
      needed += CountArtBlocks(*(u8 **)(gSaveManagerHigh + 0xb2c),
                                target_021a2c98, i);
  if (available >= needed) {
    ActivateButtonAndPlaySound(scene, event, 0, 1, 0);
    scene[0xcb0] &= ~1;
    MoveWidgetToAbsolutePositionAlt(scene + 0xd6f4, 72, 0, 8, 4);
    SetAnimationActive(scene + 0xd6f4, 0);
    scene[88] |= 128;
    RestartControlAnimation(scene + 56, 8);
    MemberCallbackRecord cb = target_021ecd00[46];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 236) = cb;
    SetAnimationActive(scene + 0x8e54, 0);
  } else {
    PlaySoundEffect(scene + 0x285c, 3);
    ShowSelectionPromptMessage(scene, 655362, scene + 0x27f8, 0x260);
    MemberCallbackRecord cb = target_021ecd00[45];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(scene, gNoCallback, cb);
  }
}
