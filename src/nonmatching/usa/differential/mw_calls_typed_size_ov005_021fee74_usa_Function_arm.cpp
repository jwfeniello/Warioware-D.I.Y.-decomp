/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define UpdateTransferChoiceWidgets target_02201a5c
#define MemCopyAsm target_020956d8
#define SetSpriteAnimationIndex target_0200aa2c
#define gMessageBank target_021a2760
#define HandleResourceChunk1A target_0200b8a0
#define MemClear target_020b68d0
#define GetMessageString target_0200c3cc
#define SetEntryAnimation target_02011960
#define DrawTransferEntryStatusText target_021f84b0
#define DrawTextWithRect target_021f7e90
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define DisplayTransferEntryNumber target_021fed60
#define FindTransferRecordSlot target_02202ae0
#define CopyTilesWithDefault target_01ff87cc
#define HideTransferPanelControls4 target_02202574
#define UpdateTransferEntrySprites target_022026c4
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

struct Size {
  s32 w, h;
};
struct Color {
  u8 a, b;
};

extern "C" {
extern s32 target_021a2bc8;
extern u8 *target_021a2b90;
extern s32 target_021a2b84;
extern u8 gMessageBank[];
void HandleResourceChunk1A(void);
void MemClear(void *, int);
void UpdateTransferChoiceWidgets(u8 *, u8 *, int, int);
void SetControlVisibility(void *, int);
void MemCopyAsm(void *, void *, int);
u8 *GetMessageString(void *, int);
void SetEntryAnimation(void *, int, int);
void DrawTransferEntryStatusText(u8 *);
Size DrawTextWithRect(void *, void *);
Color NNSi_G2dGetTextDirection(int);
void NNSi_G2dTextCanvasDrawTaggedText(void *, int, int, int, void *, void (*)(void), int,
                     Color);
void SetSpriteAnimationIndex(void *, int);
void DisplayTransferEntryNumber(u8 *, int, int, int);
int FindTransferRecordSlot(u8 *, int, u8 *, int);
void CopyTilesWithDefault(void *, int, int);
void HideTransferPanelControls4(u8 *);
void UpdateTransferEntrySprites(u8 *, u8 *);
}

typedef void (*VFunc)(void *, int);

#define W(o) (*(s32 *)(self + (o)))
#define H(p, o) (*(s16 *)((p) + (o)))
#define DATA target_021a2b90
#define SLOT(n, j, k) (*(s32 *)(DATA + (n) * 0xa8 + (j) * 0x38 + (k) * 0x1c + 0x1100))

extern "C" void ov005_021fee74_usa_Function(u8 *self, int b) {
  int i, j, k, n, anim, active, none, show, label, xoff, mode, vis, r;
  u8 *spr, *icon, *s;
  char buf[0x13];
  ((VFunc *)*(u8 **)(self + 0x28c14))[1](self + 0x28c00, 0);
  none = b == 0;
  for (i = 0; i < 5; i++) {
    spr = self + 0x9b44 + i * 0x170;
    MemClear(buf, 0x13);
    show = 0;
    active = 0;
    n = i + target_021a2bc8 * 5;
    label = 0;
    anim = -1;
    UpdateTransferChoiceWidgets(self, spr, 0, 1);
    SetControlVisibility(spr, 0);
    MemCopyAsm(DATA + 0x2e4 + n * 0x13, buf, 0x13);
    buf[0x12] = 0;
    if (DATA[n + 0x69a] == 0) {
      s = GetMessageString(gMessageBank, b != 0 ? 0x700a2 : 0x7009e);
      if (s != 0) {
        MemCopyAsm(s, buf, 0x13);
        buf[0x12] = 0;
      }
      if (b != 0)
        label = 1;
      if (b != 0) {
        active = 1;
        show = 1;
      }
    } else if (DATA[n + 0x6cc] == 0) {
      show = 1;
      anim = 0x9e;
      if (b != 0)
        active = 1;
    } else {
      active = 1;
      show = 1;
      anim = 0x9d;
    }
    if (show != 0) {
      SetControlVisibility(spr, 1);
      if (active == 0)
        SetEntryAnimation(spr, 2, 0);
      if (target_021a2b84 < 0 && active != 0) {
        UpdateTransferChoiceWidgets(self, spr, 1, 0);
        target_021a2b84 = i;
        W(0x255c) = 0;
        if (b != 0)
          DrawTransferEntryStatusText(self);
      }
    }
    xoff = -0x1e;
    mode = 1;
    if (label != 0) {
      Size sz = DrawTextWithRect(self + 0x28c18, buf);
      xoff = -(sz.w / 2);
      mode = 3;
    }
    {
      int y = H(spr, 0x16) - 5;
      int x = H(spr, 0x14);
      NNSi_G2dTextCanvasDrawTaggedText(self + 0x28c18, x + xoff, y, mode, buf,
                      HandleResourceChunk1A, 0, NNSi_G2dGetTextDirection(W(0x28c1c)));
    }
    icon = self + 0xa274 + i * 0x170;
    if (anim >= 0)
      SetSpriteAnimationIndex(icon + 0xc8, anim);
    SetControlVisibility(icon, anim >= 0);
    DisplayTransferEntryNumber(self, i, n, b);
    for (j = 0; j < 3; j++) {
      for (k = 0; k < 2; k++) {
        u8 *o = self + 0xb804 + i * 0x8a0 + j * 0x2e0 + k * 0x170;
        vis = 0; if (none && active && SLOT(n, j, k) != 0) vis = 1;
        SetControlVisibility(o, vis);
        r = 0;
        if (none) r = SLOT(n, j, k) != 0;
        if (r != 0)
          r = FindTransferRecordSlot(self, j,
                              DATA + 0x31c8 + n * 0x600 + j * 0x200 + k * 0x100,
                              0);
        SetSpriteAnimationIndex(o + 0xc8, (s16)((r != 0 ? 0xa4 : 0xa1) + j));
      }
    }
  }
  CopyTilesWithDefault(self + 0x28bd8, 0x16, 0x20);
  HideTransferPanelControls4(self);
  if (target_021a2b84 >= 0)
    UpdateTransferEntrySprites(self, self + 0x9b44 + target_021a2b84 * 0x170);
}
