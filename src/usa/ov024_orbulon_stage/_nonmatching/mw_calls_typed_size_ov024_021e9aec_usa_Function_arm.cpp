/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_IsIntroDone ov024_021e9aec_usa_Function
#define PlaySoundEffect target_02005ba4
#define SetAnimationIfChanged target_0200aa6c
#define gSubBg1 target_021a0b34
#define CopyTilemapRectangle target_0200906c
#define SetControlVisibility target_0200ea20
#define ClearMotion target_0200d814
#define PushShownMotionKeyframe target_0200d75c
#define PushMotionKeyframe target_0200d78c
#define PushAnimationKeyframe target_0200d7bc
#define PlaySoundIfEnabled target_02005b84
#define QueueObjCharData target_0200b1c0
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define FillTileRect_02008ec0 target_02008ec0
#define GetMessageString target_0200c3cc
#define BuildTextGlyphs target_020123a0
#define SelectPrimaryResource target_021ef100
#define SetPrimarySceneVariant target_021ef200
#define SelectLowerBackgroundLayer target_021ef180
#define UpdateLowerBackgroundLayer target_021ef2e0
#define UpdateSceneScrollOffset_021ef5f8 target_021ef5f8
#define SelectPrimaryEntry target_021ef3c0
#define LoadTileResourcePairMain target_021ef4d0
#define SelectSecondaryEntry target_021ef448
#define LoadTileResourcePairSub target_021ef564
#define gScreens target_020c94f4
#define gOamSystem target_021a0b70
#define gPalettes target_021a0a6c
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

struct Entry5 {
  s32 a, b, c, d, e;
};

extern "C" void SetControlVisibility(void *, int);
extern "C" void ClearMotion(void *);
extern "C" void PushShownMotionKeyframe(void *, int, int, int, int, int);
extern "C" void PushMotionKeyframe(void *, int, int, int, int, int, int);
extern "C" void PushAnimationKeyframe(void *, int, int, int, int, int, int, int);
extern "C" void PlaySoundEffect(void *, int);
extern "C" void PlaySoundIfEnabled(void *, int);
extern "C" void QueueObjCharData(void *, int, void *, int, int);
extern "C" int GetSpriteShapeSizeIndex(int);
extern "C" void LoadPaletteFromBuffer(void *, u32, int);
extern "C" void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
extern "C" void FillTileRect_02008ec0(void *, int, int, int, int, int);
extern "C" void SetAnimationIfChanged(void *, int);
extern "C" int GetMessageString(void *, int);
extern "C" void BuildTextGlyphs(void *, u32, int, int, int, int, int, int, int,
                                int, int, void *, int, int, int);
extern "C" void SelectPrimaryResource(u8 *, s32);
extern "C" void SetPrimarySceneVariant(u8 *, s32);
extern "C" void SelectLowerBackgroundLayer(u8 *, s32);
extern "C" void UpdateLowerBackgroundLayer(u8 *, s32);
extern "C" void UpdateSceneScrollOffset_021ef5f8(u8 *, int);
extern "C" void SelectPrimaryEntry(u8 *, s32);
extern "C" void LoadTileResourcePairMain(u8 *, s32);
extern "C" void SelectSecondaryEntry(u8 *, s32);
extern "C" void LoadTileResourcePairSub(u8 *, s32);

extern "C" u8 gScreens[];
extern "C" u8 gOamSystem[];
extern "C" u8 target_021f2df0[];
extern "C" u8 gPalettes[];
extern "C" u32 target_021f04b8[];
extern "C" u8 gSubBg1[];
extern "C" u8 gMessageBank[];
extern "C" Entry5 target_021efe58[];
extern "C" Entry5 target_021efd40[];

#define AT(off) (p + (off))
#define W32(off) (*(s32 *)(p + (off)))
#define H16(off) (*(u16 *)(p + (off)))
#define SHOW(off, v) SetControlVisibility(AT(off), (v))
#define RESET(h) (H16(h) = 0, H16((h) + 2) = 0, ClearMotion(AT((h) + 0x10)))
#define K(o, a, b, c, d, e) PushShownMotionKeyframe(AT(o), a, b, c, d, e)
#define K7(o, a, b, c, d, e, f) PushMotionKeyframe(AT(o), a, b, c, d, e, f)
#define K8(o, a, b, c, d, e, f, g) PushAnimationKeyframe(AT(o), a, b, c, d, e, f, g)
#define CLR2(off) (p[off] &= ~2)
#define G32(off) (*(s32 *)(gScreens + (off)))

extern "C" int OrbulonStage_IsIntroDone(u8 *p, int arg) {
  int t = arg >> 12;

  switch (W32(0x45bb4)) {
  case 0:
    if (t > 0x78) {
      W32(0x45bb4) = 1;
      G32(0x1e8) = 0;
      G32(0x1e4) = 0;
      SHOW(0x44998, 1);
      RESET(0x44c8c);
      K(0x44c9c, 0, -1, -128, -128, 0);
      K(0x44c9c, 0x1d, -1, -128, -128, 0);
      K(0x44c9c, 0x1e, 0xd, 0x18c, 0x5a, 4);
      K(0x44c9c, 0x2d, 0xd, 0xb9, 0x5a, 4);
      K(0x44c9c, 0x5a, 0xf, 0xb9, 0x5a, 0);
      K(0x44c9c, 0x10e, 0xd, 0xb9, 0x5a, 0);
      K(0x44c9c, 0x12c, 0xe, 0xb9, 0x5a, 0);
      K(0x44c9c, 0x136, 0xd, 0xb9, 0x5a, 0);
      K(0x44c9c, 0x168, 0xe, 0xb9, 0x5a, 0);
      K(0x44c9c, 0x172, 0xd, 0xb9, 0x5a, 0);
      K(0x44c9c, 0x1a4, 0xe, 0xb9, 0x5a, 0);
      K(0x44c9c, 0x1ae, 0xd, 0xb9, 0x5a, 0);
      CLR2(0x44ca4);
      SHOW(0x44c78, 1);
      RESET(0x44dfc);
      K(0x44e0c, 0, 0xc, 0x80, 0xa0, 1);
      K(0x44e0c, 0xa, 0xc, 0x80, 0x60, 0);
      CLR2(0x44e14);
      SHOW(0x44de8, 1);
      RESET(0x44f6c);
      K(0x44f7c, 0, 0x11, 0x4b, 0x50, 0);
      K(0x44f7c, 0x1a4, 0x12, 0x4b, 0x50, 0);
      CLR2(0x44f84);
      SHOW(0x44f58, 1);
      RESET(0x4524c);
      K(0x4525c, 0xd2, 9, -16, 0x94, 1);
      K(0x4525c, 0x140, 0xa, 0x4b, 0x94, 1);
      K(0x4525c, 0x168, 0xb, 0x4b, 0x94, 0);
      CLR2(0x45264);
      SHOW(0x45238, 1);
      RESET(0x4569c);
      K(0x456ac, 0, 0x15, -32, -32, 0);
      K(0x456ac, 0x162, 0x15, -32, -32, 0);
      K8(0x456ac, 0x163, 0x15, 0x4b, 0x76, 4, 1, 0x128);
      K(0x456ac, 0x168, 0x15, 0x4b, 0x76, 4);
      K(0x456ac, 0x16d, 0x15, 0x4b, 0x5f, 4);
      K8(0x456ac, 0x190, 0x15, 0x4b, 0x5f, 2, 1, 0x129);
      K(0x456ac, 0x1a4, 0x15, 0x4b, 0x11e, 2);
      K8(0x456ac, 0x1a5, -1, -32, -32, 2, 1, 0x12a);
      CLR2(0x456b4);
      SHOW(0x45688, 1);
      RESET(0x4552c);
      K(0x4553c, 0, 0x15, -32, -0x120, 0);
      K(0x4553c, 0x162, 0x15, -32, -0x120, 0);
      K(0x4553c, 0x163, 0x15, 0x4b, -0x8a, 4);
      K(0x4553c, 0x168, 0x15, 0x4b, -0x8a, 4);
      K(0x4553c, 0x16d, 0x15, 0x4b, -0xa1, 4);
      K(0x4553c, 0x190, 0x15, 0x4b, -0xa1, 2);
      K(0x4553c, 0x1a4, 0x15, 0x4b, 0x1e, 2);
      K(0x4553c, 0x1a5, -1, -32, -32, 0);
      CLR2(0x45544);
      SHOW(0x45518, 1);
    }
    break;
  case 1:
    if (t > 0x258) {
      W32(0x45bb4) = 2;
      SHOW(0x44998, 0);
      SHOW(0x44b08, 0);
      SHOW(0x44c78, 0);
      SHOW(0x44de8, 0);
      SHOW(0x44f58, 0);
      SHOW(0x450c8, 0);
      SHOW(0x45238, 0);
      SHOW(0x453a8, 0);
      for (int i = 0; i < 2; i++)
        SHOW(0x45518 + i * 0x170, 0);
      SHOW(0x45ad8, 0);
    }
    break;
  case 2:
    if (t > 0x2d0) {
      W32(0x45bb4) = 3;
      SHOW(0x44998, 1);
      RESET(0x44c8c);
      K(0x44c9c, 0, 0xd, 0xb9, 0x5a, 0);
      K(0x44c9c, 5, 0xe, 0xb9, 0x5a, 0);
      K(0x44c9c, 0x14, 0xd, 0xb9, 0x5a, 0);
      CLR2(0x44ca4);
      SHOW(0x44c78, 1);
      RESET(0x44f6c);
      K(0x44f7c, 0, 0x13, 0x4b, 0x50, 0);
      K8(0x44f7c, 0x3c, 0x13, 0x4b, 0x50, 1, 1, 0x244);
      K(0x44f7c, 0x78, 0x13, 0x4b, -0x28, 0);
      CLR2(0x44f84);
      SHOW(0x44f58, 1);
      RESET(0x450dc);
      K(0x450ec, 0, 0x13, 0x4b, 0x150, 0);
      K(0x450ec, 0x3c, 0x13, 0x4b, 0x150, 1);
      K(0x450ec, 0x78, 0x13, 0x4b, 0xd8, 0);
      CLR2(0x450f4);
      SHOW(0x450c8, 1);
      RESET(0x4580c);
      K(0x4581c, 0, 0x14, 0x4b, 0xb2, 0);
      K(0x4581c, 0x3c, 0x14, 0x4b, 0xb2, 1);
      K(0x4581c, 0x78, 0x14, 0x4b, 0x3a, 0);
      CLR2(0x45824);
      SHOW(0x457f8, 1);
      SHOW(0x44de8, 1);
    }
    break;
  case 3:
    if (t > 0x348) {
      RESET(0x44f6c);
      K(0x44f7c, 0, -1, -32, -32, 0);
      K7(0x44f7c, 0x44, 2, 0x80, 0x11c, 1, 1);
      K(0x44f7c, 0x79, 2, 0x80, 0x76, 1);
      K(0x44f7c, 0x81, 2, 0x80, 0x5e, 1);
      K(0x44f7c, 0x88, 2, 0x80, 0x46, 1);
      K(0x44f7c, 0x90, 2, 0x80, 0x2e, 1);
      K(0x44f7c, 0x97, 2, 0x80, 0x16, 1);
      K(0x44f7c, 0x9f, 2, 0x80, -2, 1);
      K(0x44f7c, 0xa6, 2, 0x80, -0x1a, 1);
      K(0x44f7c, 0xae, 2, 0x80, -0x32, 1);
      K(0x44f7c, 0xb5, 2, 0x80, -0x4a, 1);
      K(0x44f7c, 0xbd, 2, 0x80, -0x62, 1);
      K(0x44f7c, 0xc4, 2, 0x80, -0x7a, 1);
      K(0x44f7c, 0xce, 2, 0x80, -0x8e, 1);
      K(0x44f7c, 0xd8, 3, 0x80, -0x8e, 1);
      K(0x44f7c, 0xe2, 4, 0x80, -0x8e, 1);
      CLR2(0x44f84);
      SHOW(0x44f58, 1);
      RESET(0x450dc);
      K(0x450ec, 0, -1, -32, -32, 0);
      K(0x450ec, 0x44, 2, 0x80, 0x21c, 1);
      K(0x450ec, 0x79, 2, 0x80, 0x176, 1);
      K(0x450ec, 0x81, 2, 0x80, 0x15e, 1);
      K(0x450ec, 0x88, 2, 0x80, 0x146, 1);
      K(0x450ec, 0x90, 2, 0x80, 0x12e, 1);
      K(0x450ec, 0x97, 2, 0x80, 0x116, 1);
      K(0x450ec, 0x9f, 2, 0x80, 0xfe, 1);
      K(0x450ec, 0xa6, 2, 0x80, 0xe6, 1);
      K(0x450ec, 0xae, 2, 0x80, 0xce, 1);
      K(0x450ec, 0xb5, 2, 0x80, 0xb6, 1);
      K(0x450ec, 0xbd, 2, 0x80, 0x9e, 1);
      K(0x450ec, 0xc4, 2, 0x80, 0x86, 1);
      K(0x450ec, 0xce, 2, 0x80, 0x72, 1);
      K(0x450ec, 0xd8, 3, 0x80, 0x72, 1);
      K(0x450ec, 0xe2, 4, 0x80, 0x72, 1);
      CLR2(0x450f4);
      SHOW(0x450c8, 1);
      W32(0x45bb4) = 4;
      SHOW(0x44b08, 0);
      SHOW(0x44c78, 0);
      SHOW(0x44de8, 0);
      SHOW(0x457f8, 0);
      PlaySoundEffect(AT(0x462fc), 0x245);
      PlaySoundIfEnabled(AT(0x411c8), 0x1fa);
    }
    break;
  case 4: {
    s16 sum = (s16)(*(s16 *)AT(0x44f6e) + *(s16 *)AT(0x44f92));
    if (sum < -64) {
      if (p[0x45bc0] == 0) {
        QueueObjCharData(gOamSystem, 0x10, target_021f2df0, 0, 0);
        p[0x45bc0] = 1;
      } else if (p[0x45bc1] == 0) {
        int r = GetSpriteShapeSizeIndex(0x18);
        LoadPaletteFromBuffer(gPalettes + r * 12,
                        target_021f04b8[W32(0x4475c)], 0);
        p[0x45bc1] = 1;
      }
    }
    break;
  }
  }

  switch (W32(0x45bb4)) {
  case 0:
    if (t <= 10) {
      int v = (10 - t) * 0x13333;
      W32(0x45bbc) = v;
      int a = v >> 12;
      int b = a / 8;
      CopyTilemapRectangle(gSubBg1, 0, 0, 0x20, 0x18 - b, AT(0x44880), 0,
                      b);
      G32(0x1e8) = a % 8;
      G32(0x1e4) = 0;
    } else if (t <= 0x6e) {
      G32(0x1e8) = 0;
      G32(0x1e4) = 0;
    } else if (t <= 0x78) {
      int v = (t - 0x6e) * 0x19999;
      W32(0x45bbc) = v;
      int a = v >> 12;
      int b = a / 8;
      FillTileRect_02008ec0(gSubBg1, 0, 0, b, 0x18, 0);
      CopyTilemapRectangle(gSubBg1, b, 0, 0x20 - b, 0x18, AT(0x44880), 0,
                      0);
      G32(0x1e8) = 0;
      G32(0x1e4) = (-a) % 8;
    }
    break;
  case 1:
    if (t >= 0x1b9 && p[0x46304] == 0) {
      PlaySoundEffect(AT(0x462fc), 0x243);
      p[0x46304] = 1;
    }
    if (t >= 0x1c3)
      SetAnimationIfChanged(AT(0x44bd0), 7);
    else if (t >= 0x187)
      SetAnimationIfChanged(AT(0x44bd0), 6);
    if (t >= 0x1cd) {
      SHOW(0x453a8, 1);
      SetAnimationIfChanged(AT(0x45470), 8);
    }
    if (t >= 0x227) {
      SHOW(0x45968, 1);
      SetAnimationIfChanged(AT(0x45a30), 0x10);
    }
    break;
  case 2:
    if (p[0x46305] == 0 && t >= 0x262) {
      PlaySoundEffect(AT(0x462fc), 0x12b);
      p[0x46305] = 1;
    }
    if (p[0x46306] == 0 && t >= 0x2a3) {
      PlaySoundEffect(AT(0x462fc), 0x12b);
      p[0x46306] = 1;
    }
    break;
  }

  int flag = 0;
  int id = 0x380000;
  switch (W32(0x45bb8)) {
  case 0:
    SHOW(0x45ad8, 0);
    if (t > 0xd2) {
      flag = 1;
      W32(0x45bb8) = 1;
    }
    break;
  case 1:
    SHOW(0x45ad8, t == 0xf0 ? 0 : 1);
    if (t > 0xf0) {
      flag = 1;
      W32(0x45bb8) = 2;
      id = 0x380001;
    }
    break;
  case 2:
    SHOW(0x45ad8, t == 0x12c ? 0 : 1);
    if (t > 0x12c) {
      W32(0x45bb8) = 3;
      flag = 1;
      id = 0x380002;
    }
    break;
  case 3:
    SHOW(0x45ad8, t == 0x186 ? 0 : 1);
    if (t > 0x186)
      W32(0x45bb8) = 4;
    break;
  case 4:
    SHOW(0x45ad8, 0);
    if (t > 0x1a4) {
      W32(0x45bb8) = 5;
      flag = 1;
      id = 0x380003;
    }
    break;
  case 5:
    SHOW(0x45ad8, t == 0x1a4 ? 0 : 1);
    if (t > 0x1e0) {
      W32(0x45bb8) = 6;
      flag = 1;
      id = 0x380004;
    }
    break;
  case 6:
    SHOW(0x45ad8, t == 0x21c ? 0 : 1);
    if (t > 0x21c) {
      W32(0x45bb8) = 7;
      flag = 1;
      id = 0x380005;
    }
    break;
  case 7:
    SHOW(0x45ad8, 1);
    if (t > 0x258)
      W32(0x45bb8) = 8;
    break;
  case 8:
    SHOW(0x45ad8, 0);
    if (t > 0x2d0) {
      W32(0x45bb8) = 9;
      flag = 1;
      id = 0x380006;
    }
    break;
  case 9:
    SHOW(0x45ad8, 1);
    if (t > 0x30c)
      W32(0x45bb8) = 10;
    break;
  case 10:
    SHOW(0x45ad8, 0);
    break;
  }

  if (flag) {
    int r = GetMessageString(gMessageBank, id);
    BuildTextGlyphs(AT(0x45ad8), *(u32 *)AT(0x422f4), 0, 0x20, 5, 0, 0x10,
                    0x20, 0x20, r, 0, AT(0x41218), 0xc, 2, 1);
    SHOW(0x45ad8, 1);
  }

  if (W32(0x45bb4) == 4) {
    int d = t - 0x348;
    for (int i = 0; i < 15; i++) {
      if (d <= target_021efe58[i].a) {
        SelectPrimaryResource(p, target_021efe58[i].b);
        SetPrimarySceneVariant(p, target_021efe58[i].c);
        SelectLowerBackgroundLayer(p, target_021efe58[i].d);
        UpdateLowerBackgroundLayer(p, target_021efe58[i].e);
        UpdateSceneScrollOffset_021ef5f8(p, 1);
        break;
      }
    }
  } else {
    for (int i = 0; i < 14; i++) {
      if (t <= target_021efd40[i].a) {
        SelectPrimaryEntry(p, target_021efd40[i].b);
        LoadTileResourcePairMain(p, target_021efd40[i].c);
        if (t > 0x78)
          SelectSecondaryEntry(p, target_021efd40[i].d);
        LoadTileResourcePairSub(p, target_021efd40[i].e);
        break;
      }
    }
  }
  return t >= 0x438;
}
