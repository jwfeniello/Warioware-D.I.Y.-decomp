/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressKeyboardKey main_0203b6f4_usa_Function
#define IsBlankChar target_0203ce5c
#define gKeyboardHandlers target_020c1b1c
#define gFont target_021a0a38
#define DrawKeyboardKey target_0203c304
#define ClearMotion target_0200d814
#define PushShownMotionKeyframe target_0200d75c
#define PushMotionKeyframe target_0200d78c
#define GetKeyboardKeyString target_0203cccc
#define IsDakutenCharacter target_0203ceb8
#define IsHandakutenCharacter target_0203cedc
#define ConvertMessageCharacter_0203cb10 target_0203cb10
#define ConvertMessageCharacter_0203cba8 target_0203cba8
#define IsEmptyKeyboardCell target_0203ce38
#define GetUtf8SequenceLength target_020011ec
#define InitCanvasSurface target_01ff82f0
#define DrawKeyboardGlyph target_0203c3c8
#define MoveKeyboardCursor target_0203c8e4
#define UpdateKeyboardOkButton target_0203c970
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

typedef void (*SkipFn)(u8 **);
typedef void (*MemberFn)(u8 *, u8 *);

extern "C" void DrawKeyboardKey(u8 *, int, int);
extern "C" void ClearMotion(u8 *);
extern "C" void PushShownMotionKeyframe(u8 *, int, int, int, int, int);
extern "C" void PushMotionKeyframe(u8 *, int, int, int, int, int, int);
extern "C" u8 *GetKeyboardKeyString(u8 *);
extern "C" int IsDakutenCharacter(u8 *, u8 *);
extern "C" int IsHandakutenCharacter(u8 *, u8 *);
extern "C" int IsBlankChar(u8 *, u8 *);
extern "C" int ConvertMessageCharacter_0203cb10(u8 *, u8 *);
extern "C" int ConvertMessageCharacter_0203cba8(u8 *, u8 *);
extern "C" int IsEmptyKeyboardCell(u8 *, u8 *);
extern "C" int GetUtf8SequenceLength(u8 *);
extern "C" void InitCanvasSurface(u8 *, int, int);
extern "C" void DrawKeyboardGlyph(u8 *, u8 *, int, int, u8 *, u8 *, u8 **, int);
extern "C" void MoveKeyboardCursor(u8 *, int);
extern "C" void UpdateKeyboardOkButton(u8 *);
extern "C" void PlaySoundEffect(u8 *, int);
extern "C" u8 gKeyboardHandlers[];
extern "C" u8 gFont[];

/* The press handler of a character key: shows the key pressed for 8 frames
 * and puts its character into the text. A dakuten or handakuten key changes
 * the last character typed instead, if that can take the mark. Empty cells
 * before the cursor become spaces, the cell is drawn, the cursor moves on
 * (except at the last cell), then onChange, the OK button and the key sound. */
extern "C" void PressKeyboardKey(u8 *self, u8 *item) {
  DrawKeyboardKey(self, item[0xbc], 1);
  ClearMotion(item + 0x24);
  PushShownMotionKeyframe(item + 0x24, 0, -1, 0, 0, 0);
  PushMotionKeyframe(item + 0x24, 8, -1, 0, 0, 0, 9);
  I32(item, 0xa4) = I32(gKeyboardHandlers, 0x38);
  I32(item, 0xa8) = I32(gKeyboardHandlers, 0x3c);

  u8 *p = GetKeyboardKeyString(self);
  for (int i = 0; i < item[0xbc]; i++) {
    ((SkipFn)I32(gFont, 4))(&p);
    while (*p == 0xd || *p == 0xa)
      p++;
  }

  u8 *base = self + 0xb4e0;
  int sb = I32(self, 0xb4dc);
  int ok = 1;
  if (IsDakutenCharacter(self, p)) {
    if (IsBlankChar(self, base + sb * 3)) {
      if (sb >= 1)
        sb--;
    }
    if (!ConvertMessageCharacter_0203cb10(self, base + sb * 3))
      ok = 0;
    else if (I32(self, 0xb4dc) != sb)
      ok = 0;
  } else if (IsHandakutenCharacter(self, p)) {
    if (IsBlankChar(self, base + sb * 3)) {
      if (sb >= 1)
        sb--;
    }
    if (!ConvertMessageCharacter_0203cba8(self, base + sb * 3))
      ok = 0;
    else if (I32(self, 0xb4dc) != sb)
      ok = 0;
  } else {
    u8 *dst = self + sb * 3;
    for (int k = 0; k < 3; k++)
      dst[0xb4e0 + k] = 0;
    for (int k = 0; k < GetUtf8SequenceLength(p); k++)
      dst[0xb4e0 + k] = p[k];
  }

  for (int i = 0; i < sb; i++) {
    if (IsEmptyKeyboardCell(self, base + i * 3)) {
      u8 *c = self + i * 3;
      c[0xb4e0] = 0x20;
      c[0xb4e1] = 0;
      c[0xb4e2] = 0;
    }
  }

  u8 *line = self + 0x138 + sb * 0x28;
  InitCanvasSurface(line, 2, 2);
  p = base + sb * 3;
  DrawKeyboardGlyph(self, self + 0x7870 + sb * 0x170, 1, 0, line,
                  gFont, &p, 1);

  if (ok) {
    if (I32(self, 0xb4dc) < I32(self, 0xb4d8) - 1) {
      I32(self, 0xb4dc) = I32(self, 0xb4dc) + 1;
      MoveKeyboardCursor(self, 0);
    }
  }

  u8 *obj = (u8 *)I32(self, 0x58);
  if (obj != 0 && I32(self, 0xb640) != 0) {
    int adj = I32(self, 0xb644);
    u8 *that = obj + (adj >> 1);
    MemberFn fn;
    if (adj & 1)
      fn = (MemberFn)I32(*(u8 **)that, I32(self, 0xb640));
    else
      fn = (MemberFn)I32(self, 0xb640);
    fn(that, self);
  }
  UpdateKeyboardOkButton(self);
  PlaySoundEffect(self + 0x6d8, 0x13);
}
