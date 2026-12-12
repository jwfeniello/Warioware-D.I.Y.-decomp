/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayDecimalDigits target_021df950
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadScreenTilemap target_02009380
#define AttachSpriteWidgetToVector target_020114b0
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTwoResources target_0200136c
#define LoadSceneCharResource target_0200aff0
#define IsSceneEntryTypeSelectable target_021dffe4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSelectionAndStopAnim target_021e7c18
#define ConfirmAllEntriesAndPlaySound target_021e7c28
#define SetSpriteAnimationFromGlobalOffset target_021e7c48
#define RefreshCreationModeStatusDisplay target_021e7c8c
#define Thunk_SceneDestructor_021e0328 target_021e0328
#define ReleaseSceneResources target_021df424
#define InitializeScenePromptControls target_02035678
#define LoadMessageBank target_0200c2e0
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ResetBackgroundLayers target_02009b20
#define FillTilemapRange target_02008e20
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define UpdateUnlockFlags target_02028c98
#define IsSceneGridEntryEmpty target_021dffc8
#define IsEntryType5Or6 target_021e0018
#define ShowSceneGridEntryDetails target_021dfa3c
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowControlWithParams target_02012198
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct V2 {
  s32 x, y;
};

extern "C" {
extern u8 target_021a2760[];
extern u8 target_020c94f4[];
extern u8 target_021e7bd0[];
extern u8 target_021a0a6c[];
extern u8 target_021e7bdc[];
extern u8 target_021e7bec[];
extern u8 target_021e7bfc[];
extern u8 target_021e7c08[];
extern u8 SetSelectionAndStopAnim[];
extern u8 ConfirmAllEntriesAndPlaySound[];
extern u8 target_021e7c38[];
extern u8 target_021a0ad0[];
extern u8 SetSpriteAnimationFromGlobalOffset[];
extern u8 target_021e7c58[];
extern u8 target_021e7c68[];
extern u8 target_021e7c7c[];
extern u8 RefreshCreationModeStatusDisplay[];
extern u8 target_021e7c98[];
extern u8 target_021e7ca4[];
extern u8 target_021e7cb0[];
extern u8 Thunk_SceneDestructor_021e0328[];
extern u8 target_021e0128[];
extern u8 target_021e2190[];
extern u8 target_021e1ed8[];
extern u8 target_021e1d50[];
extern u8 target_021a2d24[];
extern u8 target_021a4d24[];
extern u8 target_021cad24[];
extern s8 target_021e00b0[];
extern V2 target_020bfc00;
extern u8 target_021e1920[];

void ReleaseSceneResources(u8 *);
void InitializeScenePromptControls(u8 *);
void LoadMessageBank(void *, int);
void DestructSceneBase(void *);
void ApplyDisplaySettings(void *);
void LoadTwoResources(void *);
int GetSpriteShapeSizeIndex(int);
void LoadSceneResourceDefault(void *, void *, int);
void LoadCharacterGraphicsFile(int, void *, int, int);
void LoadSceneCharResource(int, void *, int, int);
void ResetBackgroundLayers(void *);
void FillTilemapRange(void *, int);
void LoadScreenTilemap(void *, void *, int, int);
int LoadAndRegisterPaletteFile(void *, void *, int);
int LoadAndRegisterTextureFile(void *, void *, int);
void AttachSpriteWidgetToVector(void *, void *, void *, int, void *, int, int, int);
void AttachChildToVector_02010eb0(void *, void *);
void DisplayDecimalDigits(u8 *, u32, int, int);
int UpdateUnlockFlags(void *);
void SetControlVisibility(void *, int);
int IsSceneGridEntryEmpty(u8 *, int);
int IsSceneEntryTypeSelectable(u8 *, int);
void SetSpriteAnimationIndex(void *, int);
int IsEntryType5Or6(u8 *, int);
void ShowSceneGridEntryDetails(u8 *);
void CommitSaveWithWorkerSync(void *);
void ShowControlWithParams(void *, int, int, int, int);
void *GetMessageString(void *, int);
void SizePromptToText(u8 *, void *, void *, int, int, int, int, int);
void ConfigurePromptWindow_02038514(u8 *, V2, V2);
}

#define W(o) (*(s32 *)(self + (o)))
#define H(o) (*(u16 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define G(o) (*(s32 *)(target_020c94f4 + (o)))
#define D(o) (*(u32 *)(target_021a4d24 + (o)))
#define C(o) (*(u32 *)(target_021a2d24 + (o)))
#define MINU(v, m) ((v) > (u32)(m) ? (u32)(m) : (v))
#define BASE (self ? self + 0x38 : (u8 *)0)

typedef void (*VFn)(void *, int);

extern "C" void ov010_021dea88_usa_Function(u8 *self) {
  u8 *a = target_021a0ad0;
  int i;
  int flag;

  ReleaseSceneResources(self);
  InitializeScenePromptControls(self);
  LoadMessageBank(target_021a2760, 0x39);
  DestructSceneBase(target_020c94f4);
  G(0x148) = 1;
  G(0x158) = 4;
  G(0x64) = 1;
  G(0x6c) = 2;
  G(0x18c) = 1;
  G(0x190) = 2;
  G(0x10) = 0x17;
  G(0x138) = 0x13;
  ApplyDisplaySettings(target_020c94f4);
  LoadTwoResources(target_021e7bd0);
  LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(0x14) * 0xc, target_021e7bdc, 0);
  LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(0x24) * 0xc, target_021e7bec, 0);
  LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(0x18) * 0xc, target_021e7bfc, 0);
  LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(0x28) * 0xc, target_021e7bfc, 0);
  LoadCharacterGraphicsFile(0x14, target_021e7c08, 0, 1);
  LoadCharacterGraphicsFile(0x24, SetSelectionAndStopAnim, 0, 1);
  LoadCharacterGraphicsFile(0x25, ConfirmAllEntriesAndPlaySound, 0, 1);
  LoadSceneCharResource(0x10, target_021e7c38, 0, 1);
  LoadSceneCharResource(0x20, target_021e7c38, 0, 1);
  ResetBackgroundLayers(a);
  for (i = 0; i < 8; i++)
    a[0x10 + i * 0x14] = 1;
  for (i = 1; i < 7; i++)
    FillTilemapRange(a + i * 0x14, 0);
  LoadScreenTilemap(a, SetSpriteAnimationFromGlobalOffset, 0, 0);
  LoadScreenTilemap(a + 0x28, target_021e7c58, 0, 0);
  LoadScreenTilemap(a + 0x50, target_021e7c68, 0, 0);
  LoadScreenTilemap(a + 0x64, target_021e7c7c, 0, 0);
  a[0x10] = 1;
  a[0x38] = 1;
  a[0x60] = 1;
  a[0x74] = 1;
  W(0x24c8) = LoadAndRegisterPaletteFile(self + 0x24d0, RefreshCreationModeStatusDisplay, 0);
  W(0x24cc) = LoadAndRegisterTextureFile(self + 0x24d4, target_021e7c98, 0);
  LoadTwoResources(target_021e7ca4);
  LoadScreenTilemap(self + 0x24d8, target_021e7cb0, 0, 0);

  AttachSpriteWidgetToVector(self + 0x28a4, self + 0x297c, Thunk_SceneDestructor_021e0328, 0x21, BASE,
                  W(0x24d0), W(0x24d4), 0);
  AttachSpriteWidgetToVector(self + 0x58ec, self + 0x59c4, target_021e0128, 8, BASE,
                  W(0x24d0), W(0x24d4), 0);
  AttachSpriteWidgetToVector(self + 0x6544, self + 0x661c, target_021e2190, 0x169, BASE,
                  W(0x24d0), W(0x24d4), 0);
  AttachSpriteWidgetToVector(self + 0x26d0c, self + 0x26de4, target_021e1ed8, 3, BASE,
                  W(0x24d0), W(0x24d4), 0);
  AttachSpriteWidgetToVector(self + 0x24ec, self + 0x25c4, target_021e1d50, 2, BASE,
                  W(0x24d0), W(0x24d4), 0);
  AttachChildToVector_02010eb0(self + 0x38, self + 0x28a4);
  AttachChildToVector_02010eb0(self + 0x38, self + 0x58ec);
  AttachChildToVector_02010eb0(self + 0x38, self + 0x6544);
  AttachChildToVector_02010eb0(self + 0x38, self + 0x26d0c);
  AttachChildToVector_02010eb0(self + 0x38, self + 0x24ec);
  AttachChildToVector_02010eb0(self + 0x38, self + 0x19c);
  AttachChildToVector_02010eb0(self + 0x38, self + 0x27234);
  *(u8 **)(self + 0x2728c) = BASE;
  B(0x27255) = (B(0x27255) & ~1) | 1;

  u32 c0 = C(0x6bc);
  u32 c1 = C(0x6c0);
  u32 c2 = C(0x6c4);
  u32 sum = c2 + (c0 + c1);
  DisplayDecimalDigits(self, MINU(D(0xcac), 0xf423f), 6, 0);
  DisplayDecimalDigits(self, MINU(sum, 0x1869f), 5, 0x12);
  DisplayDecimalDigits(self, MINU(c0, 0x270f), 4, 6);
  DisplayDecimalDigits(self, MINU(c1, 0x270f), 4, 0xa);
  DisplayDecimalDigits(self, MINU(c2, 0x270f), 4, 0xe);
  DisplayDecimalDigits(self, MINU(D(0xcc8), 0x3e7), 3, 0x17);
  DisplayDecimalDigits(self, MINU(D(0xcbc), 0x3e7), 3, 0x1a);
  DisplayDecimalDigits(self, MINU(D(0xcc0), 0x270f), 4, 0x1d);
  if (UpdateUnlockFlags(target_021a2d24))
    target_021cad24[0xb08] = 1;
  W(0x27310) = 0;
  W(0x27314) = 0;
  SetControlVisibility(self + 0x26f54, 0);
  W(0x27318) = 0;
  W(0x2731c) = 0;
  W(0x27320) = 0;
  W(0x27324) = 0;
  G(0xb8) = 0;

  u8 *objs = self + 0x661c;
  flag = 1;
  for (i = 0; i < 0x78; i++) {
    u8 *o;
    if (IsSceneGridEntryEmpty(self, i)) {
      SetSpriteAnimationIndex(objs + i * 0x170 + 0xc8, 0x24);
      flag = 0;
    }
    if (IsSceneEntryTypeSelectable(self, i)) {
      B(0x27328 + i) = 1;
      o = objs + (i + 0xf1) * 0x170;
      SetControlVisibility(o, 1);
    } else {
      B(0x27328 + i) = 0;
      o = objs + (i + 0xf1) * 0x170;
      SetControlVisibility(o, 0);
    }
    if (i > 0x1e) {
      SetControlVisibility(objs + i * 0x170, 0);
      SetControlVisibility(objs + (i + 0x79) * 0x170, 0);
      SetControlVisibility(o, 0);
    }
  }
  if (IsSceneEntryTypeSelectable(self, 0)) {
    if (target_021a4d24[0xc31] == 1)
      target_021a4d24[0xc31] = 2;
    if (target_021a4d24[0xc31] == 3)
      target_021a4d24[0xc31] = 4;
    if (target_021a4d24[0xc31] == 5)
      target_021a4d24[0xc31] = 6;
    target_021cad24[0xb08] = 1;
  }
  SetControlVisibility(self + 0x63d4, 0);
  if (IsEntryType5Or6(self, 0)) {
    int v = target_021e00b0[W(0x27314)];
    if (v >= 0) {
      SetSpriteAnimationIndex(self + 0x649c, (s16)(v + 0xbb));
      SetControlVisibility(self + 0x63d4, 1);
    }
  }
  H(0x5c98) = (H(0x5c98) & ~0xf000) | 0x3000;
  H(0x5e08) = (H(0x5e08) & ~0xf000) | 0x3000;
  H(0x5f78) = (H(0x5f78) & ~0xf000) | 0x3000;
  {
    u8 *o = self + 0x59c4;
    (*(VFn **)o)[4](o, 0xe000);
  }
  ShowSceneGridEntryDetails(self);
  if (target_021cad24[0xb08])
    CommitSaveWithWorkerSync(target_021a2d24);
  ShowControlWithParams(self + 0x27234, 1, 0x10, 1, 1);
  W(0x272e8) = target_020bfc00.x;
  W(0x272ec) = target_020bfc00.y;
  if (flag && !(D(0xb2c) & 0x800)) {
    SizePromptToText(self, self + 0x24d8,
                    GetMessageString(target_021a2760, 0x390000), 0x200, 1, 0xb,
                    0xc, 0x14);
    V2 p;
    p.x = *(s32 *)(target_021e1920 + 0xa8);
    p.y = *(s32 *)(target_021e1920 + 0xac) - 0x70;
    ConfigurePromptWindow_02038514(self, p, target_020bfc00);
  }
}
