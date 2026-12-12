/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTileResourceAt target_02008fac
#define SetSpriteAnimationIndex target_0200aa2c
#define ShowTimedIntroCaption target_021e126c
#define HideControlsIfIndexBelowLimit target_021e13bc
#define CopyTilemapRectangle target_0200906c
#define SetFadeLevelNegative target_021e1208
#define LoadTilePanelSmall target_021e1058
#define SetControlVisibility target_0200ea20
#define SetAnimationIfChanged target_0200aa6c
#define LoadScreenGraphicsByIndex target_021e1d7c
#define LoadTilePanelSmallAlt target_021e1130
#define SetSceneLayerParams target_02008ddc
#define PlaySoundEffect target_02005ba4
#define LoadTilePanelLarge target_021e10c4
#define CopyTilesWithDefault target_01ff87cc
#define StartInterpolationReversed target_0200c558
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define LoadTilePanelLargeAlt target_021e119c
#define LinearInterpolate target_0200c4b8
#define GetTouchPosition target_020059b4
#define SetWidgetSpritePriority target_0200a90c
#define SetFadeLevelPositive target_021e1228
#define ScrollIntroScreenLayers target_021e1408
#define SetSpritePosition_021e0834 target_021e0834
#define ResetMenuSoundState target_02005f8c
#define InterpolateQuadratic target_0200c4e8
#define FillTilemapRange target_02008e20
#define HandleEditorPromptButtonWithSelection target_021e33f8
#define NextMicrogameRandomValue target_01ff8024
#define AdvanceSequenceCounter target_02001c50
#define LayoutTitleScreen target_021e16cc
#define ScrollIntroBackgroundRows target_021e1948
#define LoadMenuTilePanels target_021e1a88
#define LayoutIntroScreen target_021e1b7c
#define StartScreenFadeOnce target_02005f30
#define GetInputStateByte811 target_020059e0
#define GetInputStateByte810 target_020059d8
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define LoadSceneCharResource target_0200aff0
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

extern "C" {
extern u8 target_01ffe200[], target_020c94f4[], target_021a0b20[],
    target_021a0ad0[], target_021a0b34[], target_021a0ae4[], target_020ca010[],
    target_021a0a6c[], target_020c97d8[], target_021e33ec[], HandleEditorPromptButtonWithSelection[];
extern s32 target_021e1e68[], target_021e2a20[];
void NextMicrogameRandomValue(void *);
void AdvanceSequenceCounter(void *, s32);
int RandomRangeInclusive_01ff80b4(void *, int, int);
void SetFadeLevelNegative(u8 *, int, int);
void SetFadeLevelPositive(u8 *, int, int);
void ShowTimedIntroCaption(u8 *, int, int);
void HideControlsIfIndexBelowLimit(u8 *, int, int);
void LoadScreenGraphicsByIndex(u8 *, int, int);
void LoadTilePanelSmall(u8 *, int);
void LoadTilePanelLarge(u8 *, int);
void LoadTilePanelSmallAlt(u8 *, int);
void LoadTilePanelLargeAlt(u8 *, int);
void ScrollIntroScreenLayers(u8 *);
void LayoutTitleScreen(u8 *);
void ScrollIntroBackgroundRows(u8 *);
void LoadMenuTilePanels(u8 *);
void LayoutIntroScreen(u8 *);
void SetSpritePosition_021e0834(void *, int, int);
void CopyTilesWithDefault(void *, int, int);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void ResetMenuSoundState(void *, int);
void StartScreenFadeOnce(void *, int);
int InterpolateQuadratic(int, int, int, int, int);
int StartInterpolationReversed(int, int, int, int, int);
int LinearInterpolate(int, int, int, int, int);
void SetControlVisibility(void *, int);
void SetWidgetSpritePriority(void *);
void SetAnimationIfChanged(void *, int);
void SetSpriteAnimationIndex(void *, int);
void SetSceneLayerParams(void *, int, int);
void FillTilemapRange(void *, int);
void LoadTileResourceAt(void *, int, void *);
void PlaySoundEffect(void *, int);
u16 *GetTouchPosition(void *);
int GetInputStateByte811(void *);
int GetInputStateByte810(void *);
int GetSpriteShapeSizeIndex(int);
void LoadSceneResourceDefault(void *, void *, int);
void LoadSceneCharResource(int, void *, int, int);
void ShowControlWithParams(void *, int, int, int, int);
}

typedef void (*VFunc)(void *, s32);

#define W(o) (*(s32 *)(self + (o)))
#define H(o) (*(s16 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define G(o) (*(s32 *)(target_020c94f4 + (o)))
#define P(o) (self + (o))
#define STATE W(0x97fc)
#define LIMIT target_021e1e68[STATE]
#define SHOW(o, v) SetControlVisibility(self + (o), (v))
#define SPR(i) (self + 0x2cc0 + (i) * 0x170)
#define SPRH(i) (*(s16 *)(self + 0x2cd4 + (i) * 0x170))
#define VBASE (*(s32 *)(*(u8 **)self - 0xc))
#define STAR(i, o) (*(s32 *)(self + (i) * 0x18 + (o)))

extern "C" void ov000_021de96c_usa_Function(u8 *self) {
  s32 t;
  int i;
  NextMicrogameRandomValue(target_01ffe200);
  AdvanceSequenceCounter(self + 0x97fc, *(s32 *)(self + VBASE + 0x1c));
  t = W(0x9808) >> 12;
  switch ((unsigned)STATE) {
  case 0:
    if (t >= LIMIT - 0x1e)
      SetFadeLevelNegative(self, 0x13, (LIMIT - t) / 2 - 0x10);
    if (t < LIMIT)
      break;
    G(0xb8) = 0;
    G(0x1e0) = 0;
    CopyTilesWithDefault(P(0x2510), 0x34, 0);
    LoadScreenGraphicsByIndex(self, 0x14, 1);
    LoadScreenGraphicsByIndex(self, 0x24, 1);
    CopyTilemapRectangle(target_021a0b20, 0, 0, 0x20, 0x33, P(0x28f8), 0, 0);
    CopyTilemapRectangle(target_021a0ad0, 0, 0, 0x20, 0x33, P(0x28f8), 0, 0x18);
    ResetMenuSoundState(target_020ca010, 0);
    StartScreenFadeOnce(target_020ca010, 0x14d);
    W(0x9800) = 1;
    break;
  case 1:
    ShowTimedIntroCaption(self, 1, 0x53);
    HideControlsIfIndexBelowLimit(self, 1, 0xb3);
    ShowTimedIntroCaption(self, 3, 0x18a);
    if (t < 0x40)
      SetFadeLevelNegative(self, 0x13, t / 4 - 0x10);
    if (t < 0x10e && t > 0xb3)
      G(0xb8) = InterpolateQuadratic(t, 0xb3, 0x10e, 0, 0x67);
    if (t >= 0x10e && t < 0x18a)
      G(0xb8) = StartInterpolationReversed(t, 0x10e, 0x18a, 0x67, 0xce);
    if (G(0xb8) > 0xce)
      G(0xb8) = 0xce;
    G(0x1e0) = G(0xb8);
    if (t < LIMIT)
      break;
    HideControlsIfIndexBelowLimit(self, 3, 0);
    G(0xb8) = 0;
    G(0x1e0) = 0;
    LoadTilePanelSmall(self, 0xa);
    LoadTilePanelLarge(self, 0x12);
    G(0x10) = 0x13;
    LoadTilePanelSmallAlt(self, 3);
    SHOW(0x2cc0, 1);
    W(0x9800) = 2;
    break;
  case 2:
    if (t < LIMIT)
      break;
    LoadTilePanelSmall(self, 0xb);
    G(0x10) = 0x11;
    SHOW(0x2cc0, 0);
    W(0x9800) = 3;
    break;
  case 3:
    ShowTimedIntroCaption(self, 4, 0x1e);
    if (t < LIMIT)
      break;
    HideControlsIfIndexBelowLimit(self, 4, 0);
    LoadTilePanelSmall(self, 0xa);
    G(0x10) = 0x13;
    LoadTilePanelSmallAlt(self, 3);
    SHOW(0x2cc0, 1);
    for (i = 0; i < 0x20; i++) {
      u8 *s;
      STAR(i, 0x9344) = RandomRangeInclusive_01ff80b4(target_01ffe200, 0xa0, 0xe0) << 12;
      STAR(i, 0x9348) = RandomRangeInclusive_01ff80b4(target_01ffe200, 0x1e, 0x50) << 12;
      STAR(i, 0x934c) = RandomRangeInclusive_01ff80b4(target_01ffe200, -0x6000, -0x2000);
      STAR(i, 0x9350) = RandomRangeInclusive_01ff80b4(target_01ffe200, 0, 0x4000);
      STAR(i, 0x9354) = 0x200;
      STAR(i, 0x9358) = i * 4;
      s = self + 0x6158 + i * 0x170;
      SetSpritePosition_021e0834(s, (STAR(i, 0x9344) << 4) >> 16,
                      (STAR(i, 0x9348) << 4) >> 16);
      *(s32 *)(s + 0xd4) = STAR(i, 0x9354);
      *(s32 *)(s + 0xd8) = STAR(i, 0x9354);
      SetWidgetSpritePriority(s + 0xc8);
      SetControlVisibility(s, 0);
    }
    W(0x9800) = 4;
    break;
  case 4:
    if (t >= 0x50) {
      SetAnimationIfChanged(P(0x2d88), 2);
      SHOW(0x6080, 1);
      for (i = 0; i < 0x20; i++) {
        u8 *s;
        if (STAR(i, 0x9358) != 0) {
          STAR(i, 0x9358) = STAR(i, 0x9358) - 1;
        } else {
          STAR(i, 0x9344) =
              (STAR(i, 0x934c) >> 12) * STAR(i, 0x9354) + STAR(i, 0x9344);
          STAR(i, 0x9348) =
              (STAR(i, 0x9350) >> 12) * STAR(i, 0x9354) + STAR(i, 0x9348);
          s = self + 0x6158 + i * 0x170;
          STAR(i, 0x9354) = STAR(i, 0x9354) + 0x80;
          SetControlVisibility(s, 1);
          SetSpritePosition_021e0834(s, (STAR(i, 0x9344) << 4) >> 16,
                          (STAR(i, 0x9348) << 4) >> 16);
          *(s32 *)(s + 0xd4) = STAR(i, 0x9354);
          *(s32 *)(s + 0xd8) = STAR(i, 0x9354);
          SetWidgetSpritePriority(s + 0xc8);
        }
      }
    }
    if (t >= 0x55) {
      if ((t - 0x55) % 0xc < 6)
        LoadTilePanelSmallAlt(self, 4);
      else
        LoadTilePanelSmallAlt(self, 5);
    }
    if (t < LIMIT)
      break;
    LoadTilePanelSmall(self, 0xc);
    LoadTilePanelLarge(self, 0x13);
    G(0x10) = 0x11;
    SHOW(0x6080, 0);
    SHOW(0x2cc0, 0);
    W(0x9800) = 5;
    SetFadeLevelPositive(self, 0x13, 0x10);
    break;
  case 5:
    if (t <= 0x30)
      SetFadeLevelPositive(self, 0x13, 0x10 - t / 3);
    if (t >= LIMIT - 0x20)
      SetFadeLevelNegative(self, 0x13, (LIMIT - t) / 2 - 0x10);
    if (t >= 0x78)
      LoadTilePanelSmall(self, 0xd);
    if (t >= 0xd2) {
      SHOW(0x2e30, 1);
      SHOW(0x2fa0, 1);
    }
    if (t < LIMIT)
      break;
    SetFadeLevelNegative(self, 3, -0x10);
    SHOW(0x2e30, 0);
    SHOW(0x2fa0, 0);
    W(0x9800) = 6;
    break;
  case 6:
    if (!(B(0x3130) & 8) && t >= 5) {
      SHOW(0x3110, 1);
      SetSpriteAnimationIndex(P(0x31d8), 0x11);
    }
    if (!(B(0x32a0) & 8) && t >= 0x46) {
      SHOW(0x3280, 1);
      SetSpriteAnimationIndex(P(0x3348), 0x10);
    }
    if (!(B(0x32a0) & 8) && t >= 0x8f) {
      SHOW(0x3280, 1);
      SetSpriteAnimationIndex(P(0x3348), 0x11);
    }
    if (!(B(0x3580) & 8) && t >= 0x18) {
      SHOW(0x3560, 1);
      SetSpriteAnimationIndex(P(0x3628), 0x11);
    }
    if (!(B(0x36f0) & 8) && t >= 0xa2) {
      SHOW(0x36d0, 1);
      SetSpriteAnimationIndex(P(0x3798), 0x10);
    }
    if (!(B(0x3860) & 8) && t >= 0xb2) {
      SHOW(0x3840, 1);
      SetSpriteAnimationIndex(P(0x3908), 0x11);
    }
    if (t >= 0x8c) {
      SHOW(0x39b0, 1);
      H(0x39c4) = H(0x39c4) - 4;
      H(0x39c6) = H(0x39c6) - 1;
    }
    if (t < LIMIT)
      break;
    LoadTilePanelSmall(self, 0xe);
    LoadTilePanelLarge(self, 0x14);
    for (i = 3; i <= 9; i++)
      SetControlVisibility(SPR(i), 0);
    W(0x9800) = 7;
    break;
  case 7:
    ShowTimedIntroCaption(self, 5, 0x34);
    if (t <= 0x20)
      SetFadeLevelNegative(self, 0x13, t / 2 - 0x10);
    if (t >= LIMIT - 0x20)
      SetFadeLevelNegative(self, 0x13, (LIMIT - t) / 2 - 0x10);
    if (t < LIMIT)
      break;
    HideControlsIfIndexBelowLimit(self, 5, 0);
    LoadTilePanelSmall(self, 0xf);
    LoadTilePanelLarge(self, 0x15);
    for (i = 10; i <= 0x11; i++)
      SetControlVisibility(SPR(i), 1);
    SHOW(0x5da0, 1);
    SHOW(0x5f10, 1);
    H(0x4264) = H(0x4264) + 0x96;
    H(0x43d4) = H(0x43d4) + 0x96;
    W(0x9800) = 8;
    break;
  case 8: {
    int odd;
    if (t >= 0xa5 && t < 0xf0) {
      H(0x4264) = H(0x4264) - 2;
      H(0x43d4) = H(0x43d4) - 2;
      if (H(0x4264) < 0xbe)
        H(0x4264) = 0xbe;
      if (H(0x43d4) < 0xbe)
        H(0x43d4) = 0xbe;
      SHOW(0x4250, 0);
    } else if (t >= 0xf0) {
      SHOW(0x4250, 1);
      SHOW(0x43c0, 0);
    }
    odd = t % 2;
    for (i = 0xb; i <= 0xe; i++) {
      if (odd)
        SPRH(i) = SPRH(i) + 1;
      if (SPRH(i) > 0x120)
        SPRH(i) = SPRH(i) - 0x190;
    }
    if (t <= 0x20)
      SetFadeLevelNegative(self, 0x13, t / 2 - 0x10);
    if (t < LIMIT)
      break;
    SetSpriteAnimationIndex(P(0x4488), 0x17);
    SHOW(0x43c0, 1);
    W(0x9800) = 9;
    break;
  }
  case 9: {
    int odd;
    ShowTimedIntroCaption(self, 6, 0);
    HideControlsIfIndexBelowLimit(self, 6, 0x73);
    ShowTimedIntroCaption(self, 7, 0x17d);
    HideControlsIfIndexBelowLimit(self, 7, 0x1e7);
    ShowTimedIntroCaption(self, 8, 0x233);
    HideControlsIfIndexBelowLimit(self, 8, 0x283);
    if (t >= 0x17c) {
      SetAnimationIfChanged(P(0x4488), 0x19);
      SHOW(0x43c0, 1);
    } else if (t >= 0x12c) {
      SHOW(0x43c0, 0);
    } else if (t >= 0xcd && t < 0x12c) {
      SetAnimationIfChanged(P(0x4488), 0x18);
      SHOW(0x43c0, 1);
    } else if (t >= 0x73) {
      SHOW(0x43c0, 0);
    }
    if (t >= 0x283) {
      SHOW(0x46a0, 0);
    } else if (t >= 0x233) {
      SetAnimationIfChanged(P(0x45f8), 0xd);
      SetAnimationIfChanged(P(0x4768), 0xe);
      SHOW(0x46a0, 1);
    } else if (t >= 0x1fd) {
      SetAnimationIfChanged(P(0x45f8), 0xf);
    }
    if (t >= 0x2f1)
      SHOW(0x4810, 1);
    odd = t % 2;
    for (i = 0xb; i <= 0xe; i++) {
      s32 lim = LIMIT;
      if (t >= lim - 0x12c) {
        SPRH(i) = StartInterpolationReversed(t, lim - 0x12c, lim, 0, 0x58) + 0x28 +
                  (i - 0xb) * 0x64;
      } else if (odd) {
        SPRH(i) = SPRH(i) + 1;
      }
      if (SPRH(i) > 0x120)
        SPRH(i) = SPRH(i) - 0x190;
    }
    if (t >= LIMIT - 0xe)
      SHOW(0x3b20, 0);
    if (t < LIMIT)
      break;
    SHOW(0x4810, 0);
    SHOW(0x3b20, 0);
    W(0x9800) = 0xa;
    break;
  }
  case 10:
    ShowTimedIntroCaption(self, 9, 0x228);
    HideControlsIfIndexBelowLimit(self, 9, 0x293);
    if (t <= 4) {
      G(0x138) = 0x13;
      LoadTilePanelLargeAlt(self, 0x16);
    } else if (t <= 8) {
      for (i = 0xc; i <= 0xe; i++)
        SetControlVisibility(SPR(i), 0);
      G(0x10) = 0x13;
      LoadTilePanelSmallAlt(self, 0x10);
      LoadTilePanelLargeAlt(self, 0x17);
    } else if (t <= 0xc) {
      LoadTilePanelSmallAlt(self, 0x11);
      LoadTilePanelLargeAlt(self, 0x18);
    }
    if (t <= 0x13d) {
      if (t >= 0x50)
        SHOW(0x4980, 1);
      if (t >= 0x9f)
        SHOW(0x4af0, 1);
      if (t >= 0xec)
        SHOW(0x4c60, 1);
    } else {
      SHOW(0x4980, 0);
      SHOW(0x4af0, 0);
      SHOW(0x4c60, 0);
    }
    if ((t >= 0x50 && t < 0x89) || (t >= 0x9f && t < 0xda) ||
        (t >= 0xec && t < 0x129) || (t >= 0x146 && t < 0x17e))
      SHOW(0x46a0, 1);
    else
      SHOW(0x46a0, 0);
    if (t >= 0x1f7) {
      SetAnimationIfChanged(P(0x4488), 0x1a);
      SHOW(0x43c0, 1);
      SetAnimationIfChanged(P(0x48d8), 0x22);
      SHOW(0x4810, 1);
      SHOW(0x4f40, 1);
      SHOW(0x4250, 0);
      SHOW(0x4dd0, 0);
    } else if (t >= 0x146) {
      SHOW(0x4dd0, 1);
    }
    if (t < LIMIT)
      break;
    W(0x9814) = 0x38000;
    W(0x9818) = 0xb8000;
    W(0x981c) = 0x100000;
    G(0xb8) = 0;
    G(0x1e0) = 0;
    G(0xc0) = 0;
    G(0x1e8) = 0;
    G(0xb4) = W(0x981c) >> 12;
    G(0x1dc) = W(0x981c) >> 12;
    G(0xbc) = 0;
    G(0x1e4) = 0;
    G(0x10) = 0x13;
    G(0x138) = 0x13;
    CopyTilesWithDefault(P(0x25b0), 0x35, 0);
    CopyTilesWithDefault(P(0x25d8), 0x34, 0);
    LoadScreenGraphicsByIndex(self, 0x14, 5);
    LoadScreenGraphicsByIndex(self, 0x14, 4);
    LoadScreenGraphicsByIndex(self, 0x24, 5);
    LoadScreenGraphicsByIndex(self, 0x24, 4);
    G(0x14) = 1;
    G(0x13c) = 1;
    G(0x24) = 1;
    G(0x14c) = 1;
    SetSceneLayerParams(target_021a0b20, 3, 0);
    SetSceneLayerParams(target_021a0ad0, 3, 0);
    SetSceneLayerParams(target_021a0b34, 3, 0);
    SetSceneLayerParams(target_021a0ae4, 3, 0);
    CopyTilemapRectangle(target_021a0b20, 0x20, 0, 0x20, 0x18, P(0x295c), 0, 0);
    CopyTilemapRectangle(target_021a0ad0, 0x20, 0, 0x20, 0x18, P(0x295c), 0, 0x18);
    ScrollIntroScreenLayers(self);
    for (i = 10; i <= 0x18; i++)
      SetControlVisibility(SPR(i), 0);
    SHOW(0x50b0, 1);
    SHOW(0x5220, 1);
    W(0x9800) = 0xb;
    break;
  case 11:
    ShowTimedIntroCaption(self, 0xa, 0x26);
    HideControlsIfIndexBelowLimit(self, 0xa, 0xcb);
    if (t <= 0x73) {
      W(0x9814) = LinearInterpolate(t, 0, 0x73, 0x38000, 0);
      W(0x9818) = StartInterpolationReversed(t, 0, 0x73, 0xb8000, 0x8000);
    }
    if (t >= 0xe2 && t <= 0x107) {
      W(0x981c) = StartInterpolationReversed(t, 0xe2, 0x107, 0x100000, -0x48000);
      CopyTilemapRectangle(target_021a0b20, 0, 0, 0x20, 0x18, P(0x2970), 0, 0);
      CopyTilemapRectangle(target_021a0ad0, 0, 0, 0x20, 0x18, P(0x2970), 0, 0x18);
    }
    G(0xb4) = W(0x981c) >> 12;
    G(0x1dc) = W(0x981c) >> 12;
    if (W(0x981c) < 0) {
      CopyTilemapRectangle(target_021a0b20, 0x37, 0, 9, 0x18, P(0x2984), 0x17, 0);
      CopyTilemapRectangle(target_021a0ad0, 0x37, 0, 9, 0x18, P(0x2984), 0x17,
                      0x18);
    }
    ScrollIntroScreenLayers(self);
    if (t >= 0xc0) {
      SHOW(0x50b0, 0);
      SHOW(0x5220, 0);
    }
    {
      s32 lim = LIMIT;
      if (t >= lim - 0xa) {
        int r = LinearInterpolate(t, lim - 0xa, lim, 0, 0x18);
        H(0x5db6) = r + 0xb4;
        H(0x5f26) = 0xc - r;
      }
    }
    if (t < LIMIT)
      break;
    G(0xb8) = 0;
    G(0x1e0) = 0;
    G(0xc0) = 0;
    G(0x1e8) = 0;
    G(0xb4) = 0;
    G(0x1dc) = 0;
    G(0xbc) = 0;
    G(0x1e4) = 0;
    G(0x10) = 0x12;
    G(0x138) = 0x12;
    G(0x24) = 2;
    G(0x14c) = 2;
    SetSceneLayerParams(target_021a0b34, 2, 0);
    SetSceneLayerParams(target_021a0ae4, 2, 0);
    FillTilemapRange(target_021a0ae4, 0);
    FillTilemapRange(target_021a0b34, 0);
    LoadTilePanelSmallAlt(self, 0x1a);
    LoadTilePanelLargeAlt(self, 0x1e);
    SHOW(0x50b0, 0);
    SHOW(0x5220, 0);
    SHOW(0x5da0, 0);
    SHOW(0x5f10, 0);
    **(u16 **)(target_021a0a6c + 4) = 0x7fff;
    **(u16 **)(target_021a0a6c + 0x1c) = 0x7fff;
    for (i = 0; i < 3; i++)
      B(0x9835 + i) = 0;
    B(0x9838) = 0;
    W(0x9800) = 0xc;
    break;
  case 12:
    if (t <= 0x1e) {
      LoadTilePanelSmall(self, 0x1c);
      LoadTilePanelLarge(self, 0x20);
      **(u16 **)(target_021a0a6c + 4) = 0x7fff;
      **(u16 **)(target_021a0a6c + 0x1c) = 0x7fff;
    } else if (t <= 0x50) {
      G(0x10) = 0x13;
      G(0x138) = 0x13;
      if (t % 10 < 5) {
        LoadTileResourceAt(target_021a0ad0, 0, P(0x2b00));
        LoadTileResourceAt(target_021a0ad0 + 0x14, 0, P(0x2ad8));
        LoadTileResourceAt(target_021a0ad0 + 0x50, 0, P(0x2b50));
        LoadTileResourceAt(target_021a0ad0 + 0x64, 0, P(0x2b28));
      } else {
        LoadTileResourceAt(target_021a0ad0, 0, P(0x2b14));
        LoadTileResourceAt(target_021a0ad0 + 0x14, 0, P(0x2aec));
        LoadTileResourceAt(target_021a0ad0 + 0x50, 0, P(0x2b64));
        LoadTileResourceAt(target_021a0ad0 + 0x64, 0, P(0x2b3c));
      }
    } else if (t <= 0x6e) {
      G(0x10) = 0x12;
      G(0x138) = 0x12;
      LoadTileResourceAt(target_021a0ad0, 0, P(0x2b00));
      LoadTileResourceAt(target_021a0ae4, 0, P(0x2ad8));
      LoadTileResourceAt(target_021a0b20, 0, P(0x2b50));
      LoadTileResourceAt(target_021a0b34, 0, P(0x2b28));
    } else if (t <= 0x8c) {
      int r = LinearInterpolate(t, 0x6e, 0x8c, 0, 0xc6);
      s16 v;
      G(0xc0) = r;
      G(0x1e8) = r;
      v = 0x13a - r;
      H(0x53a6) = v;
      SHOW(0x5390, 1);
      H(0x57f6) = v;
      SHOW(0x57e0, 1);
      H(0x5966) = v;
      SHOW(0x5950, 1);
      H(0x5ad6) = 0x124 - r;
      SHOW(0x5ac0, 1);
      SetSpriteAnimationIndex(P(0x55c8), 0x26);
    } else if (t <= 0xa0) {
      SHOW(0x5500, 1);
      SHOW(0x5670, 1);
    } else if (t > 0xf9 && t <= 0x103) {
      int r = LinearInterpolate(t, 0xf9, 0x103, 0, 0x10);
      H(0x57f6) = 0x74 - r;
      H(0x5966) = r + 0x74;
      if (B(0x9838) == 0) {
        PlaySoundEffect(P(0x120), 0xf8);
        B(0x9838) = 1;
      }
    }
    if (B(0x9835) == 0 && t >= 0xa0) {
      PlaySoundEffect(P(0x120), 0xf5);
      B(0x9835) = 1;
    }
    if (B(0x9836) == 0 && t >= 0xba) {
      PlaySoundEffect(P(0x120), 0xf6);
      B(0x9836) = 1;
    }
    if (B(0x9837) == 0 && t >= 0xd4) {
      PlaySoundEffect(P(0x120), 0xf7);
      B(0x9837) = 1;
    }
    if (t < LIMIT)
      break;
    G(0x10) = 0x10;
    G(0x138) = 0x11;
    LoadTileResourceAt(target_021a0b20, 0, P(0x2b78));
    for (i = 0x1b; i <= 0x20; i++)
      SetControlVisibility(SPR(i), 0);
    SHOW(0x5c30, 1);
    W(0x9800) = 0xd;
    break;
  case 13:
    if (t % 0x1e < 0xf)
      LoadTileResourceAt(target_021a0b20, 0, P(0x2b78));
    else
      LoadTileResourceAt(target_021a0b20, 0, P(0x2b8c));
    if (t < LIMIT)
      break;
    LayoutTitleScreen(self);
    break;
  case 14:
    if (t <= 7)
      H(0x5686) = InterpolateQuadratic(t, 0, 7, 0x75, 0xc8);
    else
      SHOW(0x5670, 0);
    if (t >= 6) {
      W(0x9820) = W(0x9820) + W(0x9824);
      W(0x9824) = W(0x9824) + 0x1000;
      if (W(0x9820) >= 0xc8000) {
        W(0x9820) = 0xc8000;
        if (t < 0x2e) {
          W(0x9824) = W(0x9824) * -1;
          W(0x9824) = (W(0x9824) / 5) << 1;
          W(0x9828) = W(0x9828) + 1;
        }
      }
    }
    if (t >= 0x34 && t <= 0x55) {
      int r = StartInterpolationReversed(t, 0x34, 0x55, 0, 0x100);
      H(0x2bfc) = -r;
      G(0x1dc) = r;
      G(0x1e4) = r;
    }
    if (B(0x983a) == 0) {
      CopyTilesWithDefault(P(0x28a8), 0x24, 0);
      CopyTilemapRectangle(target_021a0b20, 0x20, 0, 0x20, 0x18, P(0x2bc8), 0, 0);
      B(0x983a) = 1;
    } else if (B(0x983b) == 0) {
      G(0x10) = 0x13;
      LoadScreenGraphicsByIndex(self, 0x14, 0x13);
      CopyTilesWithDefault(P(0x28a8), 0x14, 0);
      B(0x983b) = 1;
    }
    ScrollIntroBackgroundRows(self);
    if (t < LIMIT)
      break;
    LoadMenuTilePanels(self);
    break;
  case 15:
    SetWidgetSpritePriority(P(0x90f8));
    if (B(0x982d) == 0) {
      if (t < 0xb40) {
        u16 a, b;
        if (B(0x982c) != 0) {
          a = GetTouchPosition(target_020c97d8)[0];
          b = GetTouchPosition(target_020c97d8)[1];
          SetSpriteAnimationIndex(P(0x90f8), 0);
          *(u16 *)(self + 0x9044) = a;
          *(u16 *)(self + 0x9046) = b;
          if (GetInputStateByte811(target_020c97d8) == 0)
            break;
          SHOW(0x9030, 0);
          PlaySoundEffect(P(0x120), 0x131);
          B(0x982d) = 1;
          W(0x9830) = 0;
          B(0x9834) = 0;
          B(0x9839) = 0;
        } else {
          if (GetInputStateByte810(target_020c97d8) == 0)
            break;
          B(0x982c) = 1;
          LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(0x18) * 0xc,
                          target_021e33ec, 0);
          LoadSceneCharResource(0x10, HandleEditorPromptButtonWithSelection, 0, 1);
          a = GetTouchPosition(target_020c97d8)[0];
          b = GetTouchPosition(target_020c97d8)[1];
          SetSpriteAnimationIndex(P(0x90f8), 0);
          *(u16 *)(self + 0x9044) = a;
          *(u16 *)(self + 0x9046) = b;
          SHOW(0x9030, 1);
        }
      } else {
        s32 v = -0x10 - (t - 0xb50);
        SetFadeLevelNegative(self, 0x13, v);
        if (v <= -0x10)
          LayoutIntroScreen(self);
      }
    } else {
      SHOW(0x9030, 1);
      if (B(0x9834) == 0) {
        W(0x9830) = W(0x9830) + 1;
        if (B(0x9839) == 0 && W(0x9830) >= 0x28) {
          PlaySoundEffect(P(0x120), 0x132);
          B(0x9839) = 1;
        }
        if (W(0x9830) >= 0x78) {
          s32 x, y;
          ShowControlWithParams(P(0x9268), 2, 0x10, 1, 1);
          x = target_021e2a20[0];
          y = target_021e2a20[1] - 0x70;
          W(0x931c) = x;
          W(0x9320) = y;
          ResetMenuSoundState(target_020ca010, 0x10);
          B(0x9834) = 1;
        }
      }
    }
    break;
  }
  {
    u8 *obj = self + 0x38;
    ((VFunc *)(*(u8 **)obj))[3](obj, *(s32 *)(self + VBASE + 0x1c));
  }
}
