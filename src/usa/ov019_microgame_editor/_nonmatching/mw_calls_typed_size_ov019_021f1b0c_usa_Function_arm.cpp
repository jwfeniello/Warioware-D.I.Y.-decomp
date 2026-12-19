/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditedRuleText ov019_021f1b0c_usa_Function
#define SetControlVisibility target_0200ea20
#define CountRuleConditions target_0202dde8
#define CountRuleActions target_0202de40
#define CopyClampedBufferRange target_01ff8488
#define DrawConditionDescription target_021f3fd4
#define DrawActionDescription target_021f4abc
#define HasTextMarker target_0200b618
#define IsNewRuleLocked target_022063dc
#define gEditLock target_021a2c24
#define WriteRuleBits target_0202d610
#define WriteRuleBitsB target_0202d684
#define CopyRuleEntries target_0202f5a8
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define GetRuleDescriptionMessage target_021f3ae0
#define GetMessageString target_0200c3cc
#define gSaveManagerHigh target_021cad24
#define gRuleItemButtonLayout target_0220d670
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned char u8;
typedef short s16;

extern "C" void SetControlVisibility(void *, int);
extern "C" void WriteRuleBits(void *, int, int, int);
extern "C" void WriteRuleBitsB(void *, int, int, int);
extern "C" void CopyRuleEntries(void *, void *);
extern "C" int CountRuleConditions(void *);
extern "C" int CountRuleActions(void *);
extern "C" void InitCanvasSurface(void *, int, int);
extern "C" void FillCanvas(void *, int);
extern "C" void CopyClampedBufferRange(void *, int, int, int, int);
extern "C" void InitTextStringBuffer(void *);
extern "C" void FreeTextStringBuffer(void *);
extern "C" void NNS_G2dCharCanvasInitForBG(void *, int, int, int, int);
extern "C" void NNS_G2dTextCanvasInit(void *, void *, void *, int, int);
extern "C" int DrawConditionDescription(void *, int, void *, void *, void *, int, int, int, int, int);
extern "C" int DrawActionDescription(void *, int, void *, int, void *, void *, int, int, int, int);
extern "C" int GetRuleDescriptionMessage(void *, void *, int);
extern "C" int HasTextMarker(int, int);
extern "C" int IsNewRuleLocked(void *);
extern "C" int GetMessageString(void *, int);
extern "C" u8 gSaveManagerHigh[];
extern "C" u8 target_021a0a50[];
extern "C" u8 gRuleItemButtonLayout[];
extern "C" int gEditLock;
extern "C" u8 gMessageBank[];

#define W(o) (*(int *)(self + (o)))
#define ADD(v)                                                                 \
  do {                                                                         \
    int n_ = W(0x2b860);                                                       \
    W(0x2b860) = n_ + 1;                                                       \
    CopyClampedBufferRange(self + 0x2578, n_ * 0x380, W(0x2504), (v), 0x380);        \
  } while (0)
#define E(k) (buf + 0x30 + (k) * 12)
#define D(k) (buf + (k) * 8)
#define F WriteRuleBits
#define G WriteRuleBitsB
#define CLEARHI(p, s)                                                          \
  do {                                                                         \
    (p)[0x20] &= ~0x80;                                                        \
    *(s16 *)((p) + 0x16) = (s);                                                \
  } while (0)

/* Draws the rule being edited as text, with the settings not asked yet
 * marked as open: copies the rule, writes "not set" values into the fields
 * that the current question and the later ones fill in, then writes its
 * conditions and actions as sentences. */
extern "C" void DrawEditedRuleText(u8 *self, int a1, int a2, int a3) {
  struct {
    int align; /* keeps the frame 8-byte aligned so buf ends at the saved registers */
    u8 o4c[0x10];
    u8 o5c[0x18];
    u8 o74[0x4c];
    u8 buf[0x78];
  } L;
  u8 *o4c = L.o4c;
  u8 *o5c = L.o5c;
  u8 *o74 = L.o74;
  u8 *buf = L.buf;
  int i;
  int flag;
  int total;
  int cnt1;
  int cnt2;
  s16 y;
  u8 *sl;
  u8 *src = self + 0x2b770;
  u8 *dst = buf;
  for (i = 0x78; i != 0; i--)
    *dst++ = *src++;
  flag = 0;
  SetControlVisibility(self + 0x118c8, 0);
  SetControlVisibility(self + 0x11b10, 0);
  switch (W(0x2b730)) {
  case 4:
    F(E(W(0x2b7ec) + 1), 0, 4, 0);
    F(E(W(0x2b7ec)), 0x14, 8, 3);
    flag = 1;
    break;
  case 5:
    F(E(W(0x2b7ec)), 4, 3, 2);
    flag = 1;
    break;
  case 6:
    F(E(W(0x2b7ec)), 7, 3, 2);
    flag = 1;
    break;
  case 7:
  case 8:
  case 9:
    G(E(W(0x2b7ec)), 0x11, 10, -0x200);
    flag = 1;
    break;
  case 10:
    F(E(W(0x2b7ec)), 0xd, 4, 0xf);
    flag = 1;
    break;
  case 1:
  case 13:
    CopyRuleEntries(buf, (u8 *)*(int *)(gSaveManagerHigh + 0xb2c) + 0xbb89 +
                             W(0x2b768) * 0x2d0 + W(0x2b76c) * 0x78);
    break;
  case 14:
    F(D(W(0x2b7e8)), 0, 4, 7);
    flag = 1;
    break;
  case 15:
    F(D(W(0x2b7e8)), 4, 2, 2);
    flag = 1;
    break;
  case 16:
    F(D(W(0x2b7e8)), 4, 8, 2);
    flag = 1;
    break;
  case 17:
    G(D(W(0x2b7e8)), 0xc, 8, 0x41);
    flag = 1;
    break;
  case 18:
    F(D(W(0x2b7e8)), 4, 2, 2);
    flag = 1;
    break;
  case 19:
  case 20:
  case 21:
  case 22:
    F(D(W(0x2b7e8)), 0x32, 2, 2);
    F(D(W(0x2b7e8)), 0x32, 2, 2);
    break;
  case 23:
    F(D(W(0x2b7e8)), 0xc, 4, 0xf);
    F(D(W(0x2b7e8)), 0x10, 8, 4);
    flag = 1;
    break;
  case 24:
    F(D(W(0x2b7e8)), 0x10, 8, 4);
    flag = 1;
    break;
  case 25:
    F(D(W(0x2b7e8)), 4, 8, 2);
    flag = 1;
    break;
  case 26:
    F(D(W(0x2b7e8)), 0xc, 8, 4);
    flag = 1;
    break;
  case 27:
    F(D(W(0x2b7e8)), 4, 8, 6);
    flag = 1;
    break;
  case 30:
    F(E(W(0x2b7ec)), 0, 4, 8);
    flag = 1;
    break;
  case 31:
    F(E(W(0x2b7ec)), 4, 4, 6);
    flag = 1;
    break;
  case 32:
  case 33:
  case 34:
  case 35:
  case 36:
    F(E(W(0x2b7ec)), 8, 2, 2);
    flag = 1;
    break;
  case 37:
  case 38:
  case 39:
    F(E(W(0x2b7ec)), 0x24, 2, 3);
    flag = 1;
    break;
  case 41:
  case 42:
    F(E(W(0x2b7ec)), 8, 4, 2);
    flag = 1;
    break;
  case 43:
  case 44:
  case 45:
    G(E(W(0x2b7ec)), 0x16, 10, -0x200);
    flag = 1;
    break;
  case 46:
    F(E(W(0x2b7ec)), 0x12, 4, 0xf);
    flag = 1;
    break;
  case 48:
    F(E(W(0x2b7ec)), 8, 4, 0xf);
    flag = 1;
    break;
  case 49:
  case 50:
  case 51:
    F(E(W(0x2b7ec)), 8, 4, 4);
    flag = 1;
    break;
  case 53:
    F(E(W(0x2b7ec)), 8, 4, 0xf);
    flag = 1;
    break;
  case 56:
    F(E(W(0x2b7ec)), 4, 8, 2);
    flag = 1;
    break;
  case 57:
    F(E(W(0x2b7ec)), 4, 8, 2);
    flag = 1;
    break;
  case 3:
    F(E(W(0x2b7ec) + 1), 0, 4, 0);
    F(E(W(0x2b7ec)), 0xc, 8, 4);
    flag = 1;
    break;
  case 58:
    F(E(W(0x2b7ec)), 0xc, 8, 4);
    flag = 1;
    break;
  case 60:
  case 61:
    F(E(W(0x2b7ec)), 0xc, 8, 8);
    flag = 1;
    break;
  case 62:
    F(E(W(0x2b7ec)), 4, 8, 4);
    flag = 1;
    break;
  }

  if (a3) {
    for (i = 0; i < 6; i++)
      (self + 0x15510 + i * 0x170)[0x20] |= 0x80;
    for (i = 0; i < 6; i++)
      (self + 0x15510 + (i + 6) * 0x170)[0x20] |= 0x80;
  }
  W(0x2b858) = 0;
  W(0x2b85c) = 0;
  W(0x2b860) = 0;
  W(0x2b864) = a1;
  W(0x2b868) = a2;
  *(s16 *)(self + 0x1182a) = -W(0x2b858) << 3;
  *(s16 *)(self + 0x11a72) = -W(0x2b858) << 3;

  cnt1 = CountRuleConditions(buf);
  cnt2 = CountRuleActions(buf);
  total = (cnt1 + cnt2) * 3 + 8;
  if (cnt2 != 0)
    total += 4;
  if (W(0x2b730) == 1)
    total += 1;
  if (a3)
    total += 6;
  if (total < W(0x2b864) + W(0x2b868))
    total = W(0x2b864) + W(0x2b868);

  InitCanvasSurface(self + 0x2578, 0x1c, total);
  FillCanvas(self + 0x2578, 0);
  InitTextStringBuffer(o74);
  NNS_G2dCharCanvasInitForBG(o5c, W(0x257c), 0x1c, total, 4);
  NNS_G2dTextCanvasInit(o4c, o5c, target_021a0a50, 0, 6);
  ADD(0);
  ADD(0x9c00);
  if (W(0x2b76c)) {
    ADD(0x4c00);
    ADD(0x5000);
  }

  sl = self + 0x15510;
  y = *(s16 *)(gRuleItemButtonLayout + 4);
  for (i = 0; i < 6; i++) {
    u8 *p = buf + i * 8;
    int pos = (W(0x2b860) + 1) * 8 + 3;
    int v;
    if (DrawConditionDescription(self, 0, p, 0, 0, 0, 0, 0, 0, 0) < 2)
      break;
    ADD(0xa000);
    if (i != cnt1 - 1) {
      v = a3 ? 0x21 : 0x19;
      ADD(v << 10);
      ADD((v + 1) << 10);
    } else {
      int t = GetRuleDescriptionMessage(self, p, 0);
      if (self[0x2b7f3] && flag && W(0x2b7e8) == i)
        v = 0x17;
      else if (a3)
        v = HasTextMarker(t, 0) ? 0x23 : 0x25;
      else
        v = HasTextMarker(t, 0) ? 0x1b : 0x1d;
      ADD(v << 10);
      ADD((v + 1) << 10);
    }
    if (a3) {
      CLEARHI(sl, y);
      sl += 0x170;
    }
    DrawConditionDescription(self, 1, p, o4c, self + 0x2578, 8, pos, 0, 0, 0);
    y = (s16)(y + 0x18);
  }
  if (W(0x2b76c))
    ADD(0xa000);
  if (a3 && CountRuleConditions(buf) < 6 && IsNewRuleLocked(self) == 0 &&
      gEditLock != 4) {
    ADD(0xb400);
    ADD(0xb800);
    ADD(0xa000);
    CLEARHI(sl, y);
    y = (s16)(y + 0x18);
  }

  if (cnt2 != 0) {
    sl = self + 0x15db0;
    if (W(0x2b76c)) {
      if (W(0x2b730) == 1) {
        y = (s16)(y + 0x28);
        ADD(0xa400);
        ADD(0xa800);
        ADD(0xa000);
      } else {
        y = (s16)(y + 0x20);
        ADD(0xac00);
        ADD(0xa000);
      }
      ADD(0x5400);
      ADD(0x5800);
    }
    for (i = 0; i < 6; i++) {
      int off = i * 12;
      int pos = (W(0x2b860) + 1) * 8 + 3;
      int v, w;
      if (DrawActionDescription(self, 0, buf + 0x30 + off, W(0x2b76c), o4c,
                          self + 0x2578, 8, pos, 0, 0) < 2)
        break;
      v = a3 ? 0x1f : 0x17;
      w = v + 1;
      if (W(0x2b76c) == 0) {
        v = 0x28;
        w = 0x28;
      }
      ADD(0xa000);
      ADD(v << 10);
      ADD(w << 10);
      y = (s16)(y + 8);
      if (a3) {
        CLEARHI(sl, y);
        sl += 0x170;
      }
      y = (s16)(y + 0x10);
      int c = GetMessageString(gMessageBank, 0x1400f3);
      DrawActionDescription(self, 1, buf + 0x30 + off, W(0x2b76c), o4c,
                      self + 0x2578, 8, pos, 0, c);
    }
    if (a3 && CountRuleActions(buf) <= 5 && IsNewRuleLocked(self) == 0 &&
        gEditLock != 4) {
      ADD(0xa000);
      ADD(0xbc00);
      ADD(0xc000);
      CLEARHI(sl, (s16)(y + 8));
    }
  }

  while (W(0x2b860) < W(0x2b864) + W(0x2b868) - 2) {
    CopyClampedBufferRange(self + 0x2578, W(0x2b860) * 0x380, W(0x2504), 0xa000,
                    0x380);
    W(0x2b860) = W(0x2b860) + 1;
  }
  ADD(0xb000);
  ADD(0);
  FreeTextStringBuffer(o74);
}
