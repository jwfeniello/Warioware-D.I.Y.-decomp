/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressOrientationFlip ov017_021ecd24_usa_Function
#define ShowTimedButtonHint target_02037cf8
#define PushMotionKeyframe target_0200d78c
#define gPaintScreenCallbacks target_02202600
#define ShowButtonStateAndPlaySound target_02037bd4
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define NNS_G2dGetAnimSequenceByIdx target_02088374
#define GetAnimationFrameCount target_0204f2b4
#define ClearMotion target_0200d814
#define OpenEditorSubPanelForMode target_021eeca0
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" void ShowButtonStateAndPlaySound(void *, int, int, int, int);
extern "C" void ShowTimedButtonHint(void *, int, int, int);
extern "C" void ApplyGraphicsSelection(void *);
extern "C" void FinishGraphicsToolStep_021f4ea4(void *);
extern "C" int NNS_G2dGetAnimSequenceByIdx(int, u16);
extern "C" int GetAnimationFrameCount(int);
extern "C" void ClearMotion(void *, int, int, int);
extern "C" void PushMotionKeyframe(void *, int, int, int, int, int, int);
extern "C" void OpenEditorSubPanelForMode(void *, u8 *);
extern "C" u8 gPaintScreenCallbacks[];

/* The flip button of the orientation prompt: mirrors the stamp (tool 6),
 * the character (7) or the palette's pattern. The dancing man on the prompt
 * and on the tool panel turns round. */
extern "C" void PressOrientationFlip(u8 *self, int arg) {
  ShowButtonStateAndPlaySound(self, arg, 0, 1, 0);
  s16 mode = *(s16 *)(self + 0x2c62);
  if (mode == 6)
    ShowTimedButtonHint(self, arg, 1, 0);
  else if (mode == 7)
    ShowTimedButtonHint(self, arg, 2, 0);
  else
    ShowTimedButtonHint(self, arg, 0, 0);
  ApplyGraphicsSelection(self);
  FinishGraphicsToolStep_021f4ea4(self);
  I32(self, 0x1cd94) = 0;
  u8 *d = self + 0x1d000;
  mode = *(s16 *)(self + 0x2c62);
  u8 flag = d[0xdfc];
  int v = I32(d, 0xe00);
  if (mode == 6) {
    flag = d[0xe18];
    v = I32(d, 0xe1c);
  } else if (mode == 7) {
    flag = d[0xe2c];
    v = I32(d, 0xe30);
  }
  int pos = v * 4;
  s16 a, b;
  int offx, offy;
  if (flag == 0) {
    a = (s16)(pos + 0x4a);
    b = (s16)(pos + 0x48);
    offx = 0x220;
    offy = 0x224;
  } else {
    a = (s16)(pos + 0x49);
    b = (s16)(pos + 0x47);
    offx = 0x368;
    offy = 0x36c;
  }
  u16 glyph =
      (u16)GetAnimationFrameCount(NNS_G2dGetAnimSequenceByIdx(I32(self, 0x24d4), (u16)a));
  for (int k = 0; k < 2; k++) {
    u8 *w = k == 0 ? self + 0x11990 : self + 0xdd08;
    // The clear routine saves r3 on entry; it still holds the table value on
    // the first pass and the previous call's zero on the second.
    ClearMotion(w + 0x24, 0, 0, k == 0 ? v : 0);
    PushMotionKeyframe(w + 0x24, 0, a, 0, 0, 0, 1);
    PushMotionKeyframe(w + 0x24, 8, -1, 0, 0, 0, 9);
    PushMotionKeyframe(w + 0x24, glyph, b, 0, 0, 0, 1);
    if (k == 1) {
      OpenEditorSubPanelForMode(self, w);
      I32(w, 0xa4) = I32(gPaintScreenCallbacks, offx);
      I32(w, 0xa8) = I32(gPaintScreenCallbacks, offy) - 0x70;
    }
  }
  mode = *(s16 *)(self + 0x2c62);
  if (mode == 6)
    d[0xe18] = d[0xe18] == 0;
  else if (mode == 7)
    d[0xe2c] = d[0xe2c] == 0;
  else
    d[0xdfc] = d[0xdfc] == 0;
}
