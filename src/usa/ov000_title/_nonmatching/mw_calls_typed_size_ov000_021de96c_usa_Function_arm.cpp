/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTitleSequence ov000_021de96c_usa_Function
#define CopyWholeTilemap target_02008fac
#define gBgLayers target_021a0ad0
#define SetSpriteAnimationIndex target_0200aa2c
#define ShowOpeningCaption target_021e126c
#define HideOpeningCaptions target_021e13bc
#define CopyTilemapRectangle target_0200906c
#define SetTitleBrightnessDark target_021e1208
#define LoadTitlePanelMainBg0 target_021e1058
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIfChanged target_0200aa6c
#define LoadTitlePalette target_021e1d7c
#define LoadTitlePanelMainBg1 target_021e1130
#define gTouchInput target_020c97d8
#define SetTilemapFormatAndSize target_02008ddc
#define PlaySoundEffect target_02005ba4
#define gRandom target_01ffe200
#define gPalettes target_021a0a6c
#define LoadTitlePanelSubBg0 target_021e10c4
#define QueueCanvasToVram target_01ff87cc
#define InterpolateQuadraticOut target_0200c558
#define gSubBg1 target_021a0b34
#define gMainBg1 target_021a0ae4
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define LoadTitlePanelSubBg1 target_021e119c
#define LinearInterpolate target_0200c4b8
#define GetTouchPosition target_020059b4
#define gSound target_020ca010
#define UpdateSpriteImageMatrix target_0200a90c
#define gTitleCallbacks target_021e2a20
#define SetTitleBrightnessLight target_021e1228
#define ScrollIntroScreenLayers target_021e1408
#define MoveTitleSprite target_021e0834
#define StopMusic target_02005f8c
#define InterpolateQuadratic target_0200c4e8
#define FillTilemapRange target_02008e20
#define gScreens target_020c94f4
#define str_TitleO_NCLR target_021e33ec
#define str_TitleO_NCGR_P target_021e33f8
#define UpdateTitleSequence_data_021e1e68 target_021e1e68
#define NextMicrogameRandomValue target_01ff8024
#define AdvanceStepSequence target_02001c50
#define LayoutTitleScreen target_021e16cc
#define ScrollIntroBackgroundRows target_021e1948
#define ShowTitle target_021e1a88
#define LayoutIntroScreen target_021e1b7c
#define PlayMusicOnce target_02005f30
#define WasTouchReleased target_020059e0
#define WasTouchPressed target_020059d8
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFile target_02007a58
#define LoadObjCharFile target_0200aff0
#define StartDisplayFade target_02012198
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

extern "C" {
extern u8 gRandom[], gScreens[], target_021a0b20[],
    gBgLayers[], gSubBg1[], gMainBg1[], gSound[],
    gPalettes[], gTouchInput[], str_TitleO_NCLR[], str_TitleO_NCGR_P[];
extern s32 UpdateTitleSequence_data_021e1e68[], gTitleCallbacks[];
void NextMicrogameRandomValue(void *);
void AdvanceStepSequence(void *, s32);
int RandomRangeInclusive_01ff80b4(void *, int, int);
void SetTitleBrightnessDark(u8 *, int, int);
void SetTitleBrightnessLight(u8 *, int, int);
void ShowOpeningCaption(u8 *, int, int);
void HideOpeningCaptions(u8 *, int, int);
void LoadTitlePalette(u8 *, int, int);
void LoadTitlePanelMainBg0(u8 *, int);
void LoadTitlePanelSubBg0(u8 *, int);
void LoadTitlePanelMainBg1(u8 *, int);
void LoadTitlePanelSubBg1(u8 *, int);
void ScrollIntroScreenLayers(u8 *);
void LayoutTitleScreen(u8 *);
void ScrollIntroBackgroundRows(u8 *);
void ShowTitle(u8 *);
void LayoutIntroScreen(u8 *);
void MoveTitleSprite(void *, int, int);
void QueueCanvasToVram(void *, int, int);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void StopMusic(void *, int);
void PlayMusicOnce(void *, int);
int InterpolateQuadratic(int, int, int, int, int);
int InterpolateQuadraticOut(int, int, int, int, int);
int LinearInterpolate(int, int, int, int, int);
void SetControlVisibility(void *, int);
void UpdateSpriteImageMatrix(void *);
void SetSpriteAnimationIfChanged(void *, int);
void SetSpriteAnimationIndex(void *, int);
void SetTilemapFormatAndSize(void *, int, int);
void FillTilemapRange(void *, int);
void CopyWholeTilemap(void *, int, void *);
void PlaySoundEffect(void *, int);
u16 *GetTouchPosition(void *);
int WasTouchReleased(void *);
int WasTouchPressed(void *);
int GetPaletteIndexForTarget(int);
void LoadPaletteFile(void *, void *, int);
void LoadObjCharFile(int, void *, int, int);
void StartDisplayFade(void *, int, int, int, int);
}

typedef void (*VFunc)(void *, s32);

#define W(o) (*(s32 *)(self + (o)))
#define H(o) (*(s16 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define G(o) (*(s32 *)(gScreens + (o)))
#define P(o) (self + (o))
#define STATE W(0x97fc)
#define LIMIT UpdateTitleSequence_data_021e1e68[STATE]
#define SHOW(o, v) SetControlVisibility(self + (o), (v))
#define SPR(i) (self + 0x2cc0 + (i) * 0x170)
#define SPRH(i) (*(s16 *)(self + 0x2cd4 + (i) * 0x170))
#define VBASE (*(s32 *)(*(u8 **)self - 0xc))
#define STAR(i, o) (*(s32 *)(self + (i) * 0x18 + (o)))

/* Vtable slot 5, every frame: the opening as a sequence of 16 steps
 * (TitleScreen.sequence), each with its time limit. A step moves its layers
 * and sprites and shows its captions by the time since it began, and at the
 * limit sets up the pictures of the next one. Step 15 is the title itself.
 * */
extern "C" void UpdateTitleSequence(u8 *self) {
  s32 t;
  int i;
  NextMicrogameRandomValue(gRandom);
  AdvanceStepSequence(self + 0x97fc, *(s32 *)(self + VBASE + 0x1c));
  t = W(0x9808) >> 12;
  switch ((unsigned)STATE) {
  case 0:
    if (t >= LIMIT - 0x1e)
      SetTitleBrightnessDark(self, 0x13, (LIMIT - t) / 2 - 0x10);
    if (t < LIMIT)
      break;
    G(0xb8) = 0;
    G(0x1e0) = 0;
    QueueCanvasToVram(P(0x2510), 0x34, 0);
    LoadTitlePalette(self, 0x14, 1);
    LoadTitlePalette(self, 0x24, 1);
    CopyTilemapRectangle(target_021a0b20, 0, 0, 0x20, 0x33, P(0x28f8), 0, 0);
    CopyTilemapRectangle(gBgLayers, 0, 0, 0x20, 0x33, P(0x28f8), 0, 0x18);
    StopMusic(gSound, 0);
    PlayMusicOnce(gSound, 0x14d);
    W(0x9800) = 1;
    break;
  case 1:
    ShowOpeningCaption(self, 1, 0x53);
    HideOpeningCaptions(self, 1, 0xb3);
    ShowOpeningCaption(self, 3, 0x18a);
    if (t < 0x40)
      SetTitleBrightnessDark(self, 0x13, t / 4 - 0x10);
    if (t < 0x10e && t > 0xb3)
      G(0xb8) = InterpolateQuadratic(t, 0xb3, 0x10e, 0, 0x67);
    if (t >= 0x10e && t < 0x18a)
      G(0xb8) = InterpolateQuadraticOut(t, 0x10e, 0x18a, 0x67, 0xce);
    if (G(0xb8) > 0xce)
      G(0xb8) = 0xce;
    G(0x1e0) = G(0xb8);
    if (t < LIMIT)
      break;
    HideOpeningCaptions(self, 3, 0);
    G(0xb8) = 0;
    G(0x1e0) = 0;
    LoadTitlePanelMainBg0(self, 0xa);
    LoadTitlePanelSubBg0(self, 0x12);
    G(0x10) = 0x13;
    LoadTitlePanelMainBg1(self, 3);
    SHOW(0x2cc0, 1);
    W(0x9800) = 2;
    break;
  case 2:
    if (t < LIMIT)
      break;
    LoadTitlePanelMainBg0(self, 0xb);
    G(0x10) = 0x11;
    SHOW(0x2cc0, 0);
    W(0x9800) = 3;
    break;
  case 3:
    ShowOpeningCaption(self, 4, 0x1e);
    if (t < LIMIT)
      break;
    HideOpeningCaptions(self, 4, 0);
    LoadTitlePanelMainBg0(self, 0xa);
    G(0x10) = 0x13;
    LoadTitlePanelMainBg1(self, 3);
    SHOW(0x2cc0, 1);
    for (i = 0; i < 0x20; i++) {
      u8 *s;
      STAR(i, 0x9344) = RandomRangeInclusive_01ff80b4(gRandom, 0xa0, 0xe0) << 12;
      STAR(i, 0x9348) = RandomRangeInclusive_01ff80b4(gRandom, 0x1e, 0x50) << 12;
      STAR(i, 0x934c) = RandomRangeInclusive_01ff80b4(gRandom, -0x6000, -0x2000);
      STAR(i, 0x9350) = RandomRangeInclusive_01ff80b4(gRandom, 0, 0x4000);
      STAR(i, 0x9354) = 0x200;
      STAR(i, 0x9358) = i * 4;
      s = self + 0x6158 + i * 0x170;
      MoveTitleSprite(s, (STAR(i, 0x9344) << 4) >> 16,
                      (STAR(i, 0x9348) << 4) >> 16);
      *(s32 *)(s + 0xd4) = STAR(i, 0x9354);
      *(s32 *)(s + 0xd8) = STAR(i, 0x9354);
      UpdateSpriteImageMatrix(s + 0xc8);
      SetControlVisibility(s, 0);
    }
    W(0x9800) = 4;
    break;
  case 4:
    if (t >= 0x50) {
      SetSpriteAnimationIfChanged(P(0x2d88), 2);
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
          MoveTitleSprite(s, (STAR(i, 0x9344) << 4) >> 16,
                          (STAR(i, 0x9348) << 4) >> 16);
          *(s32 *)(s + 0xd4) = STAR(i, 0x9354);
          *(s32 *)(s + 0xd8) = STAR(i, 0x9354);
          UpdateSpriteImageMatrix(s + 0xc8);
        }
      }
    }
    if (t >= 0x55) {
      if ((t - 0x55) % 0xc < 6)
        LoadTitlePanelMainBg1(self, 4);
      else
        LoadTitlePanelMainBg1(self, 5);
    }
    if (t < LIMIT)
      break;
    LoadTitlePanelMainBg0(self, 0xc);
    LoadTitlePanelSubBg0(self, 0x13);
    G(0x10) = 0x11;
    SHOW(0x6080, 0);
    SHOW(0x2cc0, 0);
    W(0x9800) = 5;
    SetTitleBrightnessLight(self, 0x13, 0x10);
    break;
  case 5:
    if (t <= 0x30)
      SetTitleBrightnessLight(self, 0x13, 0x10 - t / 3);
    if (t >= LIMIT - 0x20)
      SetTitleBrightnessDark(self, 0x13, (LIMIT - t) / 2 - 0x10);
    if (t >= 0x78)
      LoadTitlePanelMainBg0(self, 0xd);
    if (t >= 0xd2) {
      SHOW(0x2e30, 1);
      SHOW(0x2fa0, 1);
    }
    if (t < LIMIT)
      break;
    SetTitleBrightnessDark(self, 3, -0x10);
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
    LoadTitlePanelMainBg0(self, 0xe);
    LoadTitlePanelSubBg0(self, 0x14);
    for (i = 3; i <= 9; i++)
      SetControlVisibility(SPR(i), 0);
    W(0x9800) = 7;
    break;
  case 7:
    ShowOpeningCaption(self, 5, 0x34);
    if (t <= 0x20)
      SetTitleBrightnessDark(self, 0x13, t / 2 - 0x10);
    if (t >= LIMIT - 0x20)
      SetTitleBrightnessDark(self, 0x13, (LIMIT - t) / 2 - 0x10);
    if (t < LIMIT)
      break;
    HideOpeningCaptions(self, 5, 0);
    LoadTitlePanelMainBg0(self, 0xf);
    LoadTitlePanelSubBg0(self, 0x15);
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
      SetTitleBrightnessDark(self, 0x13, t / 2 - 0x10);
    if (t < LIMIT)
      break;
    SetSpriteAnimationIndex(P(0x4488), 0x17);
    SHOW(0x43c0, 1);
    W(0x9800) = 9;
    break;
  }
  case 9: {
    int odd;
    ShowOpeningCaption(self, 6, 0);
    HideOpeningCaptions(self, 6, 0x73);
    ShowOpeningCaption(self, 7, 0x17d);
    HideOpeningCaptions(self, 7, 0x1e7);
    ShowOpeningCaption(self, 8, 0x233);
    HideOpeningCaptions(self, 8, 0x283);
    if (t >= 0x17c) {
      SetSpriteAnimationIfChanged(P(0x4488), 0x19);
      SHOW(0x43c0, 1);
    } else if (t >= 0x12c) {
      SHOW(0x43c0, 0);
    } else if (t >= 0xcd && t < 0x12c) {
      SetSpriteAnimationIfChanged(P(0x4488), 0x18);
      SHOW(0x43c0, 1);
    } else if (t >= 0x73) {
      SHOW(0x43c0, 0);
    }
    if (t >= 0x283) {
      SHOW(0x46a0, 0);
    } else if (t >= 0x233) {
      SetSpriteAnimationIfChanged(P(0x45f8), 0xd);
      SetSpriteAnimationIfChanged(P(0x4768), 0xe);
      SHOW(0x46a0, 1);
    } else if (t >= 0x1fd) {
      SetSpriteAnimationIfChanged(P(0x45f8), 0xf);
    }
    if (t >= 0x2f1)
      SHOW(0x4810, 1);
    odd = t % 2;
    for (i = 0xb; i <= 0xe; i++) {
      s32 lim = LIMIT;
      if (t >= lim - 0x12c) {
        SPRH(i) = InterpolateQuadraticOut(t, lim - 0x12c, lim, 0, 0x58) + 0x28 +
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
    ShowOpeningCaption(self, 9, 0x228);
    HideOpeningCaptions(self, 9, 0x293);
    if (t <= 4) {
      G(0x138) = 0x13;
      LoadTitlePanelSubBg1(self, 0x16);
    } else if (t <= 8) {
      for (i = 0xc; i <= 0xe; i++)
        SetControlVisibility(SPR(i), 0);
      G(0x10) = 0x13;
      LoadTitlePanelMainBg1(self, 0x10);
      LoadTitlePanelSubBg1(self, 0x17);
    } else if (t <= 0xc) {
      LoadTitlePanelMainBg1(self, 0x11);
      LoadTitlePanelSubBg1(self, 0x18);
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
      SetSpriteAnimationIfChanged(P(0x4488), 0x1a);
      SHOW(0x43c0, 1);
      SetSpriteAnimationIfChanged(P(0x48d8), 0x22);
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
    QueueCanvasToVram(P(0x25b0), 0x35, 0);
    QueueCanvasToVram(P(0x25d8), 0x34, 0);
    LoadTitlePalette(self, 0x14, 5);
    LoadTitlePalette(self, 0x14, 4);
    LoadTitlePalette(self, 0x24, 5);
    LoadTitlePalette(self, 0x24, 4);
    G(0x14) = 1;
    G(0x13c) = 1;
    G(0x24) = 1;
    G(0x14c) = 1;
    SetTilemapFormatAndSize(target_021a0b20, 3, 0);
    SetTilemapFormatAndSize(gBgLayers, 3, 0);
    SetTilemapFormatAndSize(gSubBg1, 3, 0);
    SetTilemapFormatAndSize(gMainBg1, 3, 0);
    CopyTilemapRectangle(target_021a0b20, 0x20, 0, 0x20, 0x18, P(0x295c), 0, 0);
    CopyTilemapRectangle(gBgLayers, 0x20, 0, 0x20, 0x18, P(0x295c), 0, 0x18);
    ScrollIntroScreenLayers(self);
    for (i = 10; i <= 0x18; i++)
      SetControlVisibility(SPR(i), 0);
    SHOW(0x50b0, 1);
    SHOW(0x5220, 1);
    W(0x9800) = 0xb;
    break;
  case 11:
    ShowOpeningCaption(self, 0xa, 0x26);
    HideOpeningCaptions(self, 0xa, 0xcb);
    if (t <= 0x73) {
      W(0x9814) = LinearInterpolate(t, 0, 0x73, 0x38000, 0);
      W(0x9818) = InterpolateQuadraticOut(t, 0, 0x73, 0xb8000, 0x8000);
    }
    if (t >= 0xe2 && t <= 0x107) {
      W(0x981c) = InterpolateQuadraticOut(t, 0xe2, 0x107, 0x100000, -0x48000);
      CopyTilemapRectangle(target_021a0b20, 0, 0, 0x20, 0x18, P(0x2970), 0, 0);
      CopyTilemapRectangle(gBgLayers, 0, 0, 0x20, 0x18, P(0x2970), 0, 0x18);
    }
    G(0xb4) = W(0x981c) >> 12;
    G(0x1dc) = W(0x981c) >> 12;
    if (W(0x981c) < 0) {
      CopyTilemapRectangle(target_021a0b20, 0x37, 0, 9, 0x18, P(0x2984), 0x17, 0);
      CopyTilemapRectangle(gBgLayers, 0x37, 0, 9, 0x18, P(0x2984), 0x17,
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
    SetTilemapFormatAndSize(gSubBg1, 2, 0);
    SetTilemapFormatAndSize(gMainBg1, 2, 0);
    FillTilemapRange(gMainBg1, 0);
    FillTilemapRange(gSubBg1, 0);
    LoadTitlePanelMainBg1(self, 0x1a);
    LoadTitlePanelSubBg1(self, 0x1e);
    SHOW(0x50b0, 0);
    SHOW(0x5220, 0);
    SHOW(0x5da0, 0);
    SHOW(0x5f10, 0);
    **(u16 **)(gPalettes + 4) = 0x7fff;
    **(u16 **)(gPalettes + 0x1c) = 0x7fff;
    for (i = 0; i < 3; i++)
      B(0x9835 + i) = 0;
    B(0x9838) = 0;
    W(0x9800) = 0xc;
    break;
  case 12:
    if (t <= 0x1e) {
      LoadTitlePanelMainBg0(self, 0x1c);
      LoadTitlePanelSubBg0(self, 0x20);
      **(u16 **)(gPalettes + 4) = 0x7fff;
      **(u16 **)(gPalettes + 0x1c) = 0x7fff;
    } else if (t <= 0x50) {
      G(0x10) = 0x13;
      G(0x138) = 0x13;
      if (t % 10 < 5) {
        CopyWholeTilemap(gBgLayers, 0, P(0x2b00));
        CopyWholeTilemap(gBgLayers + 0x14, 0, P(0x2ad8));
        CopyWholeTilemap(gBgLayers + 0x50, 0, P(0x2b50));
        CopyWholeTilemap(gBgLayers + 0x64, 0, P(0x2b28));
      } else {
        CopyWholeTilemap(gBgLayers, 0, P(0x2b14));
        CopyWholeTilemap(gBgLayers + 0x14, 0, P(0x2aec));
        CopyWholeTilemap(gBgLayers + 0x50, 0, P(0x2b64));
        CopyWholeTilemap(gBgLayers + 0x64, 0, P(0x2b3c));
      }
    } else if (t <= 0x6e) {
      G(0x10) = 0x12;
      G(0x138) = 0x12;
      CopyWholeTilemap(gBgLayers, 0, P(0x2b00));
      CopyWholeTilemap(gMainBg1, 0, P(0x2ad8));
      CopyWholeTilemap(target_021a0b20, 0, P(0x2b50));
      CopyWholeTilemap(gSubBg1, 0, P(0x2b28));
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
    CopyWholeTilemap(target_021a0b20, 0, P(0x2b78));
    for (i = 0x1b; i <= 0x20; i++)
      SetControlVisibility(SPR(i), 0);
    SHOW(0x5c30, 1);
    W(0x9800) = 0xd;
    break;
  case 13:
    if (t % 0x1e < 0xf)
      CopyWholeTilemap(target_021a0b20, 0, P(0x2b78));
    else
      CopyWholeTilemap(target_021a0b20, 0, P(0x2b8c));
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
      int r = InterpolateQuadraticOut(t, 0x34, 0x55, 0, 0x100);
      H(0x2bfc) = -r;
      G(0x1dc) = r;
      G(0x1e4) = r;
    }
    if (B(0x983a) == 0) {
      QueueCanvasToVram(P(0x28a8), 0x24, 0);
      CopyTilemapRectangle(target_021a0b20, 0x20, 0, 0x20, 0x18, P(0x2bc8), 0, 0);
      B(0x983a) = 1;
    } else if (B(0x983b) == 0) {
      G(0x10) = 0x13;
      LoadTitlePalette(self, 0x14, 0x13);
      QueueCanvasToVram(P(0x28a8), 0x14, 0);
      B(0x983b) = 1;
    }
    ScrollIntroBackgroundRows(self);
    if (t < LIMIT)
      break;
    ShowTitle(self);
    break;
  case 15:
    UpdateSpriteImageMatrix(P(0x90f8));
    if (B(0x982d) == 0) {
      if (t < 0xb40) {
        u16 a, b;
        if (B(0x982c) != 0) {
          a = GetTouchPosition(gTouchInput)[0];
          b = GetTouchPosition(gTouchInput)[1];
          SetSpriteAnimationIndex(P(0x90f8), 0);
          *(u16 *)(self + 0x9044) = a;
          *(u16 *)(self + 0x9046) = b;
          if (WasTouchReleased(gTouchInput) == 0)
            break;
          SHOW(0x9030, 0);
          PlaySoundEffect(P(0x120), 0x131);
          B(0x982d) = 1;
          W(0x9830) = 0;
          B(0x9834) = 0;
          B(0x9839) = 0;
        } else {
          if (WasTouchPressed(gTouchInput) == 0)
            break;
          B(0x982c) = 1;
          LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(0x18) * 0xc,
                          str_TitleO_NCLR, 0);
          LoadObjCharFile(0x10, str_TitleO_NCGR_P, 0, 1);
          a = GetTouchPosition(gTouchInput)[0];
          b = GetTouchPosition(gTouchInput)[1];
          SetSpriteAnimationIndex(P(0x90f8), 0);
          *(u16 *)(self + 0x9044) = a;
          *(u16 *)(self + 0x9046) = b;
          SHOW(0x9030, 1);
        }
      } else {
        s32 v = -0x10 - (t - 0xb50);
        SetTitleBrightnessDark(self, 0x13, v);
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
          StartDisplayFade(P(0x9268), 2, 0x10, 1, 1);
          x = gTitleCallbacks[0];
          y = gTitleCallbacks[1] - 0x70;
          W(0x931c) = x;
          W(0x9320) = y;
          StopMusic(gSound, 0x10);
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
