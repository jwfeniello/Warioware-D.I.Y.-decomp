/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectGraphicsEditorHint ov017_021ed660_usa_SelectGraphicsEditorHint
#define PlaySoundEffect target_02005ba4
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define SetWidgetTextFromTable target_02037c78
#define LoadGraphicsEditorResourceSet target_021e48c8
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define NNS_G2dMapScrToCharText target_0208b14c
#define DrawTextDefaultFont target_0208b098
#define ResetAnimationTimer_0200d4b4 target_0200d4b4
#define G2_GetBG1CharPtr target_02091228
#define GetMessageString target_0200c3cc
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Panel {
  void (*fill[4])(Panel *, int);
};
struct Surface {
  int info[5];
  Panel *ops;
};
extern "C" {
extern u8 target_021a0ad0[], gMessageBank[], target_01ffe200[];
extern MemberCallbackRecord target_02202600[], target_020bfc00;
void PlaySoundEffect(u8 *, int), SetWidgetTextFromTable(u8 *, u8 *, int),
    LoadGraphicsEditorResourceSet(u8 *), target_021f0d50(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    NNS_G2dMapScrToCharText(u8 *, int, int, int, int, int, int, int),
    DrawTextDefaultFont(Surface *, u8 *, int, int, int), ResetAnimationTimer_0200d4b4(u8 *),
    SetControlVisibility(u8 *, int);
u8 *G2_GetBG1CharPtr(), *GetMessageString(u8 *, int);
int RandomRangeInclusive_01ff80b4(u8 *, int, int);
}
struct Control {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void reset(int);
};
struct Widget {
  Panel *ops;
  u8 pad[184];
  u8 selected;
};

extern "C" void SelectGraphicsEditorHint(u8 *s, u8 *b) {
  int old = *(int *)(s + 0x1de34);
  if (old == b[188])
    return;
  if (old != -1)
    PlaySoundEffect(s + 0x2b64, *(short *)(*(u8 **)(b + 4) + 20));
  PlaySoundEffect(s + 0x2b64, 101);
  *(int *)(s + 0x1de34) = b[188];
  SetWidgetTextFromTable(s, b, 0);
  LoadGraphicsEditorResourceSet(s);
  target_021f0d50(s, 56);
  MoveWidgetToAbsolutePositionAlt(s + 0x13ae0, *(short *)(b + 20), *(short *)(b + 22), 8, 4);
  NNS_G2dMapScrToCharText(*(u8 **)(target_021a0ad0 + 24), 22, 2, 5, 9, 32, 768, 0);
  Surface surf;
  DrawTextDefaultFont(&surf, G2_GetBG1CharPtr() + 0x6000, 22, 2, 4);
  surf.ops->fill[1]((Panel *)&surf, 14);
  *(u8 **)(s + 0x1de40) = GetMessageString(
      gMessageBank, RandomRangeInclusive_01ff80b4(target_01ffe200, 0, 9) + 0xe0008);
  *(int *)(s + 0x1de44) = 0;
  ResetAnimationTimer_0200d4b4(s + 0x13de4);
  MemberCallbackRecord cb = target_02202600[127];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x13e64) = cb;
  s[0x13e00] &= ~1;
  SetControlVisibility(s + 0x13dc0, 1);
  Widget *w = (Widget *)(s + 0x13dc0);
  s[0x13e7c] = 0;
  ((Control *)w)->reset(0);
  SetControlVisibility(s + 0x13c50, 0);
  *(MemberCallbackRecord *)(s + 0x13cac) = target_020bfc00;
}
