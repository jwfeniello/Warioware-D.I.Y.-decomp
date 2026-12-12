/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwitchMenuOption ov001_021df634_usa_SwitchMenuOption
#define SetEntryAnimation target_02011960
#define FreeSceneResources_021e0f54 target_021e0f54
#define ActivateButtonAndPlaySound target_02037bd4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define LoadTwoResources target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define LoadPaletteFile_02007a6c target_02007a6c
#define SetAnimationCallback target_0200ee5c
#define GetSpriteShapeSizeIndex target_02007eb0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2b88, target_020c94f4[];
extern u8 target_021a0b48[], FreeSceneResources_021e0f54[], target_021a0a6c[],
    *target_021e0650[], *target_021e0664[], *target_021e0678[];
extern MemberCallbackRecord target_021e0580[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    SetEntryAnimation(u8 *, int, int), MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    LoadTwoResources(u8 *), LoadCharacterGraphicsFile(int, u8 *, int, int),
    LoadScreenTilemap(u8 *, u8 *, int, int),
    LoadPaletteFile_02007a6c(u8 *, u8 *, int, int, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord);
int GetSpriteShapeSizeIndex(int);
}

extern "C" void SwitchMenuOption(u8 *s, u8 *button) {
  if (target_021a2b88 == button[188])
    return;
  ActivateButtonAndPlaySound(s, button, 0, 0, 0);
  *(int *)(s + 0x449c) = target_021a2b88;
  target_021a2b88 = button[188];
  for (int i = 5; i <= 9; i++)
    SetEntryAnimation(s + 0x2714 + i * 0x170, 0, 0);
  SetEntryAnimation(s + 0x2714 + (target_021a2b88 + 5) * 0x170, 0, 1);
  MoveWidgetToAbsolutePositionAlt(s + 0x3574, *(short *)(button + 20), *(short *)(button + 22),
                  8, 4);
  SetEntryAnimation(s + 0x3574, 0, target_021a2b88);
  LoadTwoResources(FreeSceneResources_021e0f54);
  LoadCharacterGraphicsFile(38, target_021e0650[target_021a2b88], 0, 1);
  LoadScreenTilemap(target_021a0b48, target_021e0664[target_021a2b88], 0, 0);
  LoadPaletteFile_02007a6c(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(36),
                  target_021e0678[target_021a2b88], 0, 0, 64);
  if (!s[0x4484]) {
    s[0x4484] = 0;
    if (!target_020c94f4[121]) {
      MemberCallbackRecord action = target_021e0580[4];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(button + 92) = action;
      *(int *)(s + 0x4488) = 0;
    }
  } else {
    *(int *)(s + 0x4498) = target_021a2b88;
    int offset = 512 - target_020c94f4[121];
    int diff = (int)offset + 256;
    *(int *)(s + 0x44a0) = diff / 8;
  }
  MemberCallbackRecord end = target_021e0580[7];
  end.encodedThisAdjustment -= 112;
  SetAnimationCallback(s + 0x3f2c, 0, end);
}
