/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureObjectFrameGrid ov017_021fecd4_usa_ConfigureObjectFrameGrid
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define ResetAnimationIfActive target_0200e460
#define GetObjectAnimationByte target_02030fec
#define GetObjectAnimationByte16 target_02031458
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Widget {
  u8 pad[108];
  MemberCallbackRecord cb;
  u8 pad2[84], image[156];
  unsigned short flags;
  u8 rest[10];
};
struct Active {
  u8 bit : 1, pad : 7;
};
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2ba4;
extern MemberCallbackRecord target_02205524[], target_020bfc00;
u8 GetObjectAnimationByte(u8 *, int);
int GetObjectAnimationByte16(u8 *, int, int);
void SetSpriteAnimationIndex(u8 *, short), SetEntryAnimation(Widget *, int, int),
    SetControlVisibility(u8 *, int), ResetAnimationIfActive(u8 *);
}

extern "C" void ConfigureObjectFrameGrid(u8 *scene) {
  int size;
  int i;
  u8 **owner;
  owner = (u8 **)(target_021cad24 + 0xb2c);
  size = GetObjectAnimationByte(*owner, target_021a2ba4);
  for (i = 0; i < 4; i++) {
    int frames = GetObjectAnimationByte16(*owner, target_021a2ba4, i);
    Widget *icon = ((Widget *)(scene + 0x3688)) + (i + 24);
    Widget *button = ((Widget *)(scene + 0x3688)) + (i + 20);
    Widget *grid = ((Widget *)(scene + 0x3688)) + i * 4;
    if (frames) {
      SetSpriteAnimationIndex(icon->image, i + 165);
      button->flags &= ~0xf000;
      MemberCallbackRecord cb = target_02205524[100];
      cb.encodedThisAdjustment -= 112;
      button->cb = cb;
      for (int j = 0; j < 4; j++)
        SetEntryAnimation(grid + j, 0, j < frames ? 0 : 8);
    } else {
      SetSpriteAnimationIndex(icon->image, size + 86);
      button->flags = (button->flags & ~0xf000) | 0x2000;
      button->cb = target_020bfc00;
      for (int j = 0; j < 4; j++)
        SetEntryAnimation(grid + j, 0, 8);
    }
  }
  SetControlVisibility(scene + 0x3160, 1);
  SetControlVisibility(scene + 0x3440, 1);
  ((Active *)(scene + 10108))->bit = 0;
  ((Active *)(scene + 10476))->bit = 0;
  ((Active *)(scene + 10844))->bit = 0;
  ((Active *)(scene + 11212))->bit = 0;
  ((Active *)(scene + 11580))->bit = 0;
  ((Active *)(scene + 11948))->bit = 0;
  ((Active *)(scene + 12316))->bit = 0;
  ((Active *)(scene + 12684))->bit = 1;
  ((Active *)(scene + 13052))->bit = 0;
  ((Active *)(scene + 13420))->bit = 1;
  ResetAnimationIfActive(scene + 0x3160);
  ResetAnimationIfActive(scene + 0x3440);
}
