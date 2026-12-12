/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillTilemapRange target_02008e20
#define SetControlVisibility target_0200ea20
#define CopyTilemapRectangle target_0200906c
#define LoadScreenTilemap target_02009380
#define LoadBgPaletteSlot target_020085c0
#define InitCanvasSurface target_01ff82f0
#define SetRect_0203734c target_0203734c
#define DrawOrientedText target_020175e4
#define _s32_div_f target_020b3f68
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define LoadCharacterGraphicsFile target_020088e0
#define LoadSceneCharResource target_0200aff0
#define SetSpriteAnimationIndex target_0200aa2c
#define MemCopyAsm target_020956d8
#define HandleCreationSceneModeRequest target_021e6e4c
#define CheckTransferDoneAndRestore target_021e6e64
#define SelectPresetRoundEntry_021e6e74 target_021e6e74
#define ShutdownSceneResources_021e009c target_021e009c
#define InitializeScenePromptControls target_02035678
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define LoadTwoResources target_0200136c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define ResetBackgroundLayers target_02009b20
#define SetSceneLayerParams target_02008ddc
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define AttachSpriteWidgetToVector target_020114b0
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadValidatedArchiveRecordB target_0202bddc
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define IsValidArchiveHeader target_0202da58
#define DrawTextDefaultFont target_0208b098
#define GetBackgroundMapAddress target_02009d54
#define NNS_G2dMapScrToCharText target_0208b14c
#define FormatTwoLineText target_0202d44c
#define BuildRecordBankPlaylist target_021e39ac
#define BuildRecordPlayOrder target_021e3be4
#define OpenSelectedRecordSlot target_021e2be8
#define DrawRecordCardLabels target_021e30b0
#define InitTempoTiming target_020346e8
#define ComputePlaybackTempoStep target_021e40bc
#define RefreshVisibleRecordRows target_021e2c84
#define sprintf target_020ab084
#define ShowControlWithParams target_02012198
#define RefreshEditorPlaybackControls target_021e42c0
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;

struct VObj;
typedef void (*VFunc)(VObj *, int);
struct VObj {
  u8 data[0x14];
  VFunc *vt;
};
struct Text {
  u8 data[0x10];
};
struct Pair {
  u32 a;
  u32 b;
};

extern "C" {
void ShutdownSceneResources_021e009c(void *);
void InitializeScenePromptControls(void *);
void DestructSceneBase(void *);
void ApplyDisplaySettings(void *);
void LoadTwoResources(void *);
int GetSpriteShapeSizeIndex(int);
void LoadSceneResourceDefault(void *, void *, int);
void LoadCharacterGraphicsFile(int, void *, int, int);
void LoadSceneCharResource(int, void *, int, int);
void ResetBackgroundLayers(void *);
void SetSceneLayerParams(void *, int, int);
void FillTilemapRange(void *, int);
void LoadScreenTilemap(void *, void *, int, int);
int LoadAndRegisterPaletteFile(void *, void *, int);
int LoadAndRegisterTextureFile(void *, void *, int);
void LoadBgPaletteSlot(int, int);
void AttachSpriteWidgetToVector(void *, void *, void *, int, void *, int, int, int);
void AttachChildToVector_02010eb0(void *, void *);
void SetSpriteAnimationIndex(void *, int);
int LoadValidatedArchiveRecordB(void *, void *, int, int, int);
void CloseSceneFileAndWaitDevice(void *, void *);
int IsValidArchiveHeader(void *);
void MemCopyAsm(void *, void *, int);
void InitCanvasSurface(void *, int, int);
void DrawTextDefaultFont(VObj *, int, int, int, int);
void *GetBackgroundMapAddress(int);
void NNS_G2dMapScrToCharText(void *, int, int, int, int, int, int, int);
void SetRect_0203734c(Text *, VObj *, void *, int, int);
void FormatTwoLineText(void *, u16 *);
void DrawOrientedText(Text *, int, int, int, int, void *);
void SetControlVisibility(void *, int);
void BuildRecordBankPlaylist(void *, int);
void BuildRecordPlayOrder(void *, int);
int OpenSelectedRecordSlot(void *, int, int, void *);
void DrawRecordCardLabels(void *);
void InitTempoTiming(void *, int);
void ComputePlaybackTempoStep(void *);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void RefreshVisibleRecordRows(void *);
void NNS_G2dCharCanvasInitForOBJ1D(VObj *, int, int, int, int);
u64 _s32_div_f(int, int);
void sprintf(char *, void *, int, int, int);
void ShowControlWithParams(void *, int, int, int, int);

extern u8 target_020c94f4[];
extern u8 target_021e6e40[];
extern u8 target_021a0a6c[];
extern u8 HandleCreationSceneModeRequest[];
extern u8 target_021e6e58[];
extern u8 CheckTransferDoneAndRestore[];
extern u8 SelectPresetRoundEntry_021e6e74[];
extern u8 target_021a0ad0[];
extern u8 target_021e6e84[];
extern u8 target_021e6e90[];
extern u8 target_021e6ea4[];
extern u8 target_021e6eb0[];
extern u8 target_021e6ebc[];
extern u8 target_021e57c0[];
extern u8 target_021e59c0[];
extern u8 target_021e5c00[];
extern u8 target_021e5f00[];
extern u8 target_021e4240[];
extern u8 RefreshEditorPlaybackControls[];
extern u8 target_021e4200[];
extern u8 target_021e44c0[];
extern u8 target_021e48c0[];
extern u8 target_021e4340[];
extern u8 target_021a5d24[];
extern u8 target_021a2d24[];
extern u8 target_021a0a38[];
extern Pair target_020bfc00;
extern s16 *target_021e5478[];
extern u8 target_021e6ec8[];
}

#define W(o) (*(s32 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define G(o) (*(s32 *)(target_020c94f4 + (o)))
#define BASE() (self ? self + 0x38 : (u8 *)0)
#define REG(a, tbl, n) \
  AttachSpriteWidgetToVector(self + (a), self + (a) + 0xd8, tbl, n, BASE(), W(0x24d0), W(0x24d4), 0)
#define SLOT(o) AttachChildToVector_02010eb0(self + 0x38, self + (o))
#define LOADRES(id, name) \
  LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(id) * 12, name, 0)
#define LAYER(o) (target_021a0ad0 + (o))
#define ROW(i) (self + (i) * 12)

extern "C" void ov007_021defec_usa_Function(u8 *self) {
  ShutdownSceneResources_021e009c(self);
  InitializeScenePromptControls(self);
  DestructSceneBase(target_020c94f4);
  G(0x130) = 0;
  G(0x188) = 1;
  G(0x14c) = 0;
  G(0x158) = 4;
  G(0x190) = 1;
  G(0x64) = 1;
  G(0x174) = 0;
  G(0x60) = 1;
  G(0x70) = 3;
  G(0x10) = 0x19;
  G(0x138) = 0x11;
  ApplyDisplaySettings(target_020c94f4);
  LoadTwoResources(target_021e6e40);
  LOADRES(0x14, HandleCreationSceneModeRequest);
  LOADRES(0x24, HandleCreationSceneModeRequest);
  LOADRES(0x18, target_021e6e58);
  LOADRES(0x28, target_021e6e58);
  LoadCharacterGraphicsFile(0x14, CheckTransferDoneAndRestore, 0, 1);
  LoadCharacterGraphicsFile(0x24, CheckTransferDoneAndRestore, 0, 1);
  LoadSceneCharResource(0x10, SelectPresetRoundEntry_021e6e74, 0, 1);
  LoadSceneCharResource(0x20, SelectPresetRoundEntry_021e6e74, 0, 1);
  ResetBackgroundLayers(LAYER(0));
  SetSceneLayerParams(LAYER(0x64), 1, 0);
  for (int k = 0; k < 8; k++) {
    LAYER(0x10)[k * 0x14] = 1;
  }
  FillTilemapRange(LAYER(0x14), 0);
  FillTilemapRange(LAYER(0x28), 0);
  FillTilemapRange(LAYER(0x3c), 0);
  FillTilemapRange(LAYER(0x50), 0);
  FillTilemapRange(LAYER(0x64), 0);
  FillTilemapRange(LAYER(0x78), 0);
  LoadScreenTilemap(LAYER(0), target_021e6e84, 0, 0);
  LoadScreenTilemap(LAYER(0x3c), target_021e6e90, 0, 0);
  LoadScreenTilemap(LAYER(0x50), target_021e6ea4, 0, 0);
  LAYER(0x10)[0] = 1;
  LAYER(0x4c)[0] = 1;
  LAYER(0x60)[0] = 1;
  LoadScreenTilemap(self + 0x24d8, target_021e6e90, 0, 0);
  W(0x24c8) = LoadAndRegisterPaletteFile(self + 0x24d0, target_021e6eb0, 0);
  W(0x24cc) = LoadAndRegisterTextureFile(self + 0x24d4, target_021e6ebc, 0);
  LoadBgPaletteSlot(0x14, 0);
  LoadBgPaletteSlot(0x15, 0);
  LoadBgPaletteSlot(0x16, 0);
  LoadBgPaletteSlot(0x17, 0);

  REG(0x24ec, target_021e57c0, 8);
  REG(0x3144, target_021e59c0, 9);
  REG(0x3f0c, target_021e5c00, 0xc);
  REG(0x5124, target_021e5f00, 0x3d);
  REG(0xa9ac, target_021e4240, 2);
  REG(0xad64, RefreshEditorPlaybackControls, 2);
  REG(0xb11c, target_021e4200, 1);
  REG(0xb364, target_021e44c0, 0x10);
  REG(0xcb3c, target_021e48c0, 0x14);
  REG(0xe8d4, target_021e4340, 6);
  SLOT(0x24ec);
  SLOT(0x3144);
  SLOT(0x3f0c);
  SLOT(0x5124);
  SLOT(0xa9ac);
  SLOT(0xad64);
  SLOT(0xb11c);
  SLOT(0xb364);
  SLOT(0xcb3c);
  SLOT(0xe8d4);
  SLOT(0xf24c);

  *(u8 **)(self + 0xf2a4) = BASE();
  B(0xf26d) |= 1;

  for (int i = 0; i < 10; i++) {
    s32 kind = *(s32 *)(ROW(i) + 0xf360);
    if (kind != -1) {
      u8 *icon = self + 0x3fe4 + (i + 1) * 0x170 + 0xc8;
      if (kind == 0) {
        SetSpriteAnimationIndex(icon, (s16)(*(s32 *)(ROW(i) + 0xf364) + 0x62));
      } else {
        SetSpriteAnimationIndex(icon, (s16)(*(s32 *)(ROW(i) + 0xf364) + 0x67));
      }
    }
  }

  int any = 0;
  W(0xf3d8) = 0;
  for (int i = 0; i < 10; i++) {
    u8 *row = ROW(i);
    if (*(s32 *)(row + 0xf360) == -1) {
      continue;
    }
    int found = 0;
    u8 *f = target_021a5d24;
    u8 *nick = f + 0x5b;
    for (int j = 0; j < 0x12; j++) {
      VObj obj;
      Text text;
      u16 name[0x26];
      if (LoadValidatedArchiveRecordB(target_021a2d24, f, 1, *(s32 *)(row + 0xf360) == 1,
                          *(s32 *)(row + 0xf364) * 0x12 + j) == 0) {
        continue;
      }
      CloseSceneFileAndWaitDevice(target_021a2d24, f);
      if (IsValidArchiveHeader(f) == 0) {
        continue;
      }
      u8 *slot = self + i * 0x32a + j * 0x2d;
      MemCopyAsm(f + 0x1c, slot + 0xf3dc, 0x19);
      MemCopyAsm(f + 0x48, slot + 0xf3f5, 0x13);
      slot[0xf408] = f[0xce];
      u8 *cell = self + (i * 0x12 + j) * 0x28;
      InitCanvasSurface(cell + 0x17418, 0x18, 4);
      DrawTextDefaultFont(&obj, *(s32 *)(cell + 0x1741c), 0x18, 4, 4);
      NNS_G2dMapScrToCharText(GetBackgroundMapAddress(0x24), 0x18, 4, 5, 0x14, 0x20, 0x180, 0);
      SetRect_0203734c(&text, &obj, target_021a0a38, 0, 1);
      obj.vt[1](&obj, 1);
      f[0xa3] = 0;
      if (nick != 0 && *(s8 *)nick != 0) {
        FormatTwoLineText(nick, name);
        DrawOrientedText(&text, 0x60, 4, 0xf, 0x211, name);
      }
      found = 1;
    }
    if (found == 0) {
      u8 *icon = self + i * 0x170;
      *(u32 *)(icon + 0x41c0) = target_020bfc00.a;
      *(u32 *)(icon + 0x41c4) = target_020bfc00.b;
      SetControlVisibility(self + 0x3fe4 + (i + 1) * 0x170, 0);
    } else {
      *(s32 *)(row + 0xf368) = W(0xf3d8);
      any = 1;
      W(0xf3d8) = W(0xf3d8) + 1;
    }
  }

  for (int i = 0; i < 10; i++) {
    s32 rank = *(s32 *)(ROW(i) + 0xf368);
    if (rank >= 0) {
      *(s16 *)(self + i * 0x170 + 0x4168) = target_021e5478[W(0xf3d8) - 1][rank];
      *(u8 *)(self + (i + 1) * 0x170 + 0x40c2) = *(s32 *)(ROW(i) + 0xf368) + 1;
    }
  }

  BuildRecordBankPlaylist(self, 0);
  BuildRecordPlayOrder(self, B(0x11f3c));
  if (any) {
    /* r3 is not a real argument; the emulator reads the leftover from retail's conditional moveq/movne */
    if (OpenSelectedRecordSlot(self, *(s32 *)(self + W(0x11c40) * 4 + 0x11c44), 0, self + 0xf000) != 0) {
      DrawRecordCardLabels(self);
    }
    InitTempoTiming(self + 0x11f14, 0);
    W(0x11f18) = (*(u8 **)(self + 0x11fb0))[0x100];
    u32 t = (*(u8 **)(self + 0x11fb0))[0x101];
    W(0x11f1c) = t == 0xffffffff ? 0x78 : t * 10 + 0x3c;
    ComputePlaybackTempoStep(self);
  } else {
    B(0x2754) |= 0x80;
    B(0x28c4) |= 0x80;
    B(0x2a34) |= 0x80;
    B(0x2ba4) |= 0x80;
    B(0x2d14) |= 0x80;
    B(0x2e84) |= 0x80;
    B(0x2ff4) |= 0x80;
    B(0x3164) |= 0x80;
    B(0x3f2c) |= 0x80;
    B(0x5144) |= 0x80;
    SetControlVisibility(self + 0x85bc, 0);
    SetControlVisibility(self + 0x872c, 0);
    SetControlVisibility(self + 0xe8d4, 0);
  }

  G(0xcc) = -4;
  G(0xd0) = -0x52;
  CopyTilemapRectangle(LAYER(0x3c), 0, 0, 0x1d, 4, self + 0x24d8, 0, 0);
  CopyTilemapRectangle(LAYER(0x3c), 0, 4, 0x1d, 4, self + 0x24d8, 0, 0);
  CopyTilemapRectangle(LAYER(0x3c), 0, 8, 0x1d, 4, self + 0x24d8, 0, 0);
  CopyTilemapRectangle(LAYER(0x3c), 0, 0xc, 0x1d, 4, self + 0x24d8, 0, 0);
  CopyTilemapRectangle(LAYER(0x3c), 0, 0x1c, 0x1d, 4, self + 0x24d8, 0, 0);
  RefreshVisibleRecordRows(self);
  for (int k = 0x2b; k <= 0x2e; k++) {
    SetControlVisibility(self + 0x51fc + k * 0x170, 0);
  }

  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 0x12; j++) {
      VObj obj;
      Text text;
      u8 *cell = self + (i * 0x12 + j) * 0x28;
      InitCanvasSurface(cell + 0x11fb8, 0xa, 2);
      NNS_G2dCharCanvasInitForOBJ1D(&obj, *(s32 *)(cell + 0x11fbc), 0xa, 2, 4);
      obj.vt[1](&obj, 0);
      SetRect_0203734c(&text, &obj, target_021a0a38, 0, 1);
      DrawOrientedText(&text, 0, 9, 1, 0x20a, self + 0xf3dc + i * 0x32a + j * 0x2d);
    }
  }

  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 0x12; j++) {
      VObj obj;
      Text text;
      char buf[8];
      u8 *cell = self + (i * 0x12 + j) * 0x28;
      InitCanvasSurface(cell + 0x13bd8, 4, 2);
      int secs = *(u8 *)(self + i * 0x32a + j * 0x2d + 0xf408);
      int rem = (int)(_s32_div_f(secs, 0x3c) >> 32);
      int mins = (int)_s32_div_f(secs, 0x3c);
      int tens = (int)_s32_div_f(rem, 10);
      int ones = (int)(_s32_div_f(rem, 10) >> 32);
      sprintf(buf, target_021e6ec8, mins, tens, ones);
      NNS_G2dCharCanvasInitForOBJ1D(&obj, *(s32 *)(cell + 0x13bdc), 4, 2, 4);
      obj.vt[1](&obj, 0);
      SetRect_0203734c(&text, &obj, target_021a0a38, 0, 1);
      DrawOrientedText(&text, 0x10, 9, 1, 0x212, buf);
    }
  }

  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 0x12; j++) {
      VObj obj;
      Text text;
      u8 *cell = self + (i * 0x12 + j) * 0x28;
      InitCanvasSurface(cell + 0x157f8, 8, 2);
      NNS_G2dCharCanvasInitForOBJ1D(&obj, *(s32 *)(cell + 0x157fc), 8, 2, 4);
      obj.vt[1](&obj, 0);
      SetRect_0203734c(&text, &obj, target_021a0a38, 0, 1);
      DrawOrientedText(&text, 0, 9, 1, 0x20a, self + 0xf3f5 + i * 0x32a + j * 0x2d);
    }
  }

  B(0xa9cc) &= ~0x20;
  B(0xad84) &= ~0x20;
  B(0xb13c) &= ~0x20;
  B(0xb384) &= ~0x20;
  B(0xcb5c) &= ~0x20;
  B(0xe8f4) &= ~0x20;
  ShowControlWithParams(self + 0xf24c, 1, 0x10, 1, 1);
  *(u32 *)(self + 0xf300) = target_020bfc00.a;
  *(u32 *)(self + 0xf304) = target_020bfc00.b;
}
