/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpRecordPlayer ov007_021defec_usa_Function
#define FillTilemapRange target_02008e20
#define SetControlVisibility target_0200ea20
#define CopyTilemapRectangle target_0200906c
#define LoadScreenTilemap target_02009380
#define ClearVramTile target_020085c0
#define InitCanvasSurface target_01ff82f0
#define NNS_G2dTextCanvasInit target_0203734c
#define DrawOrientedText target_020175e4
#define _s32_div_f target_020b3f68
#define gFont target_021a0a38
#define gNoCallback target_020bfc00
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define gScreens target_020c94f4
#define LoadCharacterGraphicsFile target_020088e0
#define LoadObjCharFile target_0200aff0
#define SetSpriteAnimationIndex target_0200aa2c
#define MI_CpuCopy8 target_020956d8
#define str_RRoomB_NCLR target_021e6e4c
#define str_RRoomO_NCLR target_021e6e58
#define str_RRoomB_NCGR_P target_021e6e64
#define str_RRoomO_NCGR_P target_021e6e74
#define str_RRoomScroll_NSCR target_021e6e90
#define gSaveManager target_021a2d24
#define ShutdownSceneResources_021e009c target_021e009c
#define InitializeScenePromptControls target_02035678
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define SetRomDirectory target_0200136c
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFile target_02007a58
#define ResetBackgroundLayers target_02009b20
#define SetTilemapFormatAndSize target_02008ddc
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define AttachSpriteWidgetToVector target_020114b0
#define AddDisplayChild target_02010eb0
#define LoadCreationHeader target_0202bddc
#define FinishCreationLoad target_0202c1a4
#define IsCreationHeaderValid target_0202da58
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define GetBackgroundMapAddress target_02009d54
#define NNS_G2dMapScrToCharText target_0208b14c
#define FormatTwoLineText target_0202d44c
#define BuildRecordBankPlaylist target_021e39ac
#define BuildRecordPlayOrder target_021e3be4
#define LoadPlaylistRecord target_021e2be8
#define DrawRecordCardLabels target_021e30b0
#define InitTempoTiming target_020346e8
#define SetRecordBeatSpeed target_021e40bc
#define UpdateRecordList target_021e2c84
#define sprintf target_020ab084
#define StartDisplayFade target_02012198
#define str_Menu_RRoom target_021e6e40
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define str_RRoom1_NSCR target_021e6e84
#define str_RRoom0_NSCR target_021e6ea4
#define str_RRoom_NCER target_021e6eb0
#define str_RRoom_NANR target_021e6ebc
#define gRecordButtonLayout target_021e57c0
#define gRecordClockLayout target_021e59c0
#define gRecordBankLayout target_021e5c00
#define gRecordListLayout target_021e5f00
#define SetUpRecordPlayer_data_021e4240 target_021e4240
#define SetUpRecordPlayer_data_021e42c0 target_021e42c0
#define SetUpRecordPlayer_data_021e4200 target_021e4200
#define SetUpRecordPlayer_data_021e44c0 target_021e44c0
#define SetUpRecordPlayer_data_021e48c0 target_021e48c0
#define SetUpRecordPlayer_data_021e4340 target_021e4340
#define gSaveWorkBuffer target_021a5d24
#define gRecordBankX target_021e5478
#define SetUpRecordPlayer_data_021e6ec8 target_021e6ec8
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
void ResetScreenSettings(void *);
void ApplyDisplaySettings(void *);
void SetRomDirectory(void *);
int GetPaletteIndexForTarget(int);
void LoadPaletteFile(void *, void *, int);
void LoadCharacterGraphicsFile(int, void *, int, int);
void LoadObjCharFile(int, void *, int, int);
void ResetBackgroundLayers(void *);
void SetTilemapFormatAndSize(void *, int, int);
void FillTilemapRange(void *, int);
void LoadScreenTilemap(void *, void *, int, int);
int LoadCellBankFile(void *, void *, int);
int LoadAnimationBankFile(void *, void *, int);
void ClearVramTile(int, int);
void AttachSpriteWidgetToVector(void *, void *, void *, int, void *, int, int, int);
void AddDisplayChild(void *, void *);
void SetSpriteAnimationIndex(void *, int);
int LoadCreationHeader(void *, void *, int, int, int);
void FinishCreationLoad(void *, void *);
int IsCreationHeaderValid(void *);
void MI_CpuCopy8(void *, void *, int);
void InitCanvasSurface(void *, int, int);
void NNS_G2dCharCanvasInitForBG(VObj *, int, int, int, int);
void *GetBackgroundMapAddress(int);
void NNS_G2dMapScrToCharText(void *, int, int, int, int, int, int, int);
void NNS_G2dTextCanvasInit(Text *, VObj *, void *, int, int);
void FormatTwoLineText(void *, u16 *);
void DrawOrientedText(Text *, int, int, int, int, void *);
void SetControlVisibility(void *, int);
void BuildRecordBankPlaylist(void *, int);
void BuildRecordPlayOrder(void *, int);
int LoadPlaylistRecord(void *, int, int, void *);
void DrawRecordCardLabels(void *);
void InitTempoTiming(void *, int);
void SetRecordBeatSpeed(void *);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void UpdateRecordList(void *);
void NNS_G2dCharCanvasInitForOBJ1D(VObj *, int, int, int, int);
u64 _s32_div_f(int, int);
void sprintf(char *, void *, int, int, int);
void StartDisplayFade(void *, int, int, int, int);

extern u8 gScreens[];
extern u8 str_Menu_RRoom[];
extern u8 gPalettes[];
extern u8 str_RRoomB_NCLR[];
extern u8 str_RRoomO_NCLR[];
extern u8 str_RRoomB_NCGR_P[];
extern u8 str_RRoomO_NCGR_P[];
extern u8 gBgLayers[];
extern u8 str_RRoom1_NSCR[];
extern u8 str_RRoomScroll_NSCR[];
extern u8 str_RRoom0_NSCR[];
extern u8 str_RRoom_NCER[];
extern u8 str_RRoom_NANR[];
extern u8 gRecordButtonLayout[];
extern u8 gRecordClockLayout[];
extern u8 gRecordBankLayout[];
extern u8 gRecordListLayout[];
extern u8 SetUpRecordPlayer_data_021e4240[];
extern u8 SetUpRecordPlayer_data_021e42c0[];
extern u8 SetUpRecordPlayer_data_021e4200[];
extern u8 SetUpRecordPlayer_data_021e44c0[];
extern u8 SetUpRecordPlayer_data_021e48c0[];
extern u8 SetUpRecordPlayer_data_021e4340[];
extern u8 gSaveWorkBuffer[];
extern u8 gSaveManager[];
extern u8 gFont[];
extern Pair gNoCallback;
extern s16 *gRecordBankX[];
extern u8 SetUpRecordPlayer_data_021e6ec8[];
}

#define W(o) (*(s32 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define G(o) (*(s32 *)(gScreens + (o)))
#define BASE() (self ? self + 0x38 : (u8 *)0)
#define REG(a, tbl, n) \
  AttachSpriteWidgetToVector(self + (a), self + (a) + 0xd8, tbl, n, BASE(), W(0x24d0), W(0x24d4), 0)
#define SLOT(o) AddDisplayChild(self + 0x38, self + (o))
#define LOADRES(id, name) \
  LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(id) * 12, name, 0)
#define LAYER(o) (gBgLayers + (o))
#define ROW(i) (self + (i) * 12)

/* Builds the record room: loads the fonts, palettes, pictures and messages
 * of both screens, attaches every list and button to its layout table, fills
 * the record list and starts with the state the player left. */
extern "C" void SetUpRecordPlayer(u8 *self) {
  ShutdownSceneResources_021e009c(self);
  InitializeScenePromptControls(self);
  ResetScreenSettings(gScreens);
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
  ApplyDisplaySettings(gScreens);
  SetRomDirectory(str_Menu_RRoom);
  LOADRES(0x14, str_RRoomB_NCLR);
  LOADRES(0x24, str_RRoomB_NCLR);
  LOADRES(0x18, str_RRoomO_NCLR);
  LOADRES(0x28, str_RRoomO_NCLR);
  LoadCharacterGraphicsFile(0x14, str_RRoomB_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(0x24, str_RRoomB_NCGR_P, 0, 1);
  LoadObjCharFile(0x10, str_RRoomO_NCGR_P, 0, 1);
  LoadObjCharFile(0x20, str_RRoomO_NCGR_P, 0, 1);
  ResetBackgroundLayers(LAYER(0));
  SetTilemapFormatAndSize(LAYER(0x64), 1, 0);
  for (int k = 0; k < 8; k++) {
    LAYER(0x10)[k * 0x14] = 1;
  }
  FillTilemapRange(LAYER(0x14), 0);
  FillTilemapRange(LAYER(0x28), 0);
  FillTilemapRange(LAYER(0x3c), 0);
  FillTilemapRange(LAYER(0x50), 0);
  FillTilemapRange(LAYER(0x64), 0);
  FillTilemapRange(LAYER(0x78), 0);
  LoadScreenTilemap(LAYER(0), str_RRoom1_NSCR, 0, 0);
  LoadScreenTilemap(LAYER(0x3c), str_RRoomScroll_NSCR, 0, 0);
  LoadScreenTilemap(LAYER(0x50), str_RRoom0_NSCR, 0, 0);
  LAYER(0x10)[0] = 1;
  LAYER(0x4c)[0] = 1;
  LAYER(0x60)[0] = 1;
  LoadScreenTilemap(self + 0x24d8, str_RRoomScroll_NSCR, 0, 0);
  W(0x24c8) = LoadCellBankFile(self + 0x24d0, str_RRoom_NCER, 0);
  W(0x24cc) = LoadAnimationBankFile(self + 0x24d4, str_RRoom_NANR, 0);
  ClearVramTile(0x14, 0);
  ClearVramTile(0x15, 0);
  ClearVramTile(0x16, 0);
  ClearVramTile(0x17, 0);

  REG(0x24ec, gRecordButtonLayout, 8);
  REG(0x3144, gRecordClockLayout, 9);
  REG(0x3f0c, gRecordBankLayout, 0xc);
  REG(0x5124, gRecordListLayout, 0x3d);
  REG(0xa9ac, SetUpRecordPlayer_data_021e4240, 2);
  REG(0xad64, SetUpRecordPlayer_data_021e42c0, 2);
  REG(0xb11c, SetUpRecordPlayer_data_021e4200, 1);
  REG(0xb364, SetUpRecordPlayer_data_021e44c0, 0x10);
  REG(0xcb3c, SetUpRecordPlayer_data_021e48c0, 0x14);
  REG(0xe8d4, SetUpRecordPlayer_data_021e4340, 6);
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
    u8 *f = gSaveWorkBuffer;
    u8 *nick = f + 0x5b;
    for (int j = 0; j < 0x12; j++) {
      VObj obj;
      Text text;
      u16 name[0x26];
      if (LoadCreationHeader(gSaveManager, f, 1, *(s32 *)(row + 0xf360) == 1,
                          *(s32 *)(row + 0xf364) * 0x12 + j) == 0) {
        continue;
      }
      FinishCreationLoad(gSaveManager, f);
      if (IsCreationHeaderValid(f) == 0) {
        continue;
      }
      u8 *slot = self + i * 0x32a + j * 0x2d;
      MI_CpuCopy8(f + 0x1c, slot + 0xf3dc, 0x19);
      MI_CpuCopy8(f + 0x48, slot + 0xf3f5, 0x13);
      slot[0xf408] = f[0xce];
      u8 *cell = self + (i * 0x12 + j) * 0x28;
      InitCanvasSurface(cell + 0x17418, 0x18, 4);
      NNS_G2dCharCanvasInitForBG(&obj, *(s32 *)(cell + 0x1741c), 0x18, 4, 4);
      NNS_G2dMapScrToCharText(GetBackgroundMapAddress(0x24), 0x18, 4, 5, 0x14, 0x20, 0x180, 0);
      NNS_G2dTextCanvasInit(&text, &obj, gFont, 0, 1);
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
      *(u32 *)(icon + 0x41c0) = gNoCallback.a;
      *(u32 *)(icon + 0x41c4) = gNoCallback.b;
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
      *(s16 *)(self + i * 0x170 + 0x4168) = gRecordBankX[W(0xf3d8) - 1][rank];
      *(u8 *)(self + (i + 1) * 0x170 + 0x40c2) = *(s32 *)(ROW(i) + 0xf368) + 1;
    }
  }

  BuildRecordBankPlaylist(self, 0);
  BuildRecordPlayOrder(self, B(0x11f3c));
  if (any) {
    /* r3 is not a real argument; the emulator reads the leftover from retail's conditional moveq/movne */
    if (LoadPlaylistRecord(self, *(s32 *)(self + W(0x11c40) * 4 + 0x11c44), 0, self + 0xf000) != 0) {
      DrawRecordCardLabels(self);
    }
    InitTempoTiming(self + 0x11f14, 0);
    W(0x11f18) = (*(u8 **)(self + 0x11fb0))[0x100];
    u32 t = (*(u8 **)(self + 0x11fb0))[0x101];
    W(0x11f1c) = t == 0xffffffff ? 0x78 : t * 10 + 0x3c;
    SetRecordBeatSpeed(self);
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
  UpdateRecordList(self);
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
      NNS_G2dTextCanvasInit(&text, &obj, gFont, 0, 1);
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
      sprintf(buf, SetUpRecordPlayer_data_021e6ec8, mins, tens, ones);
      NNS_G2dCharCanvasInitForOBJ1D(&obj, *(s32 *)(cell + 0x13bdc), 4, 2, 4);
      obj.vt[1](&obj, 0);
      NNS_G2dTextCanvasInit(&text, &obj, gFont, 0, 1);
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
      NNS_G2dTextCanvasInit(&text, &obj, gFont, 0, 1);
      DrawOrientedText(&text, 0, 9, 1, 0x20a, self + 0xf3f5 + i * 0x32a + j * 0x2d);
    }
  }

  B(0xa9cc) &= ~0x20;
  B(0xad84) &= ~0x20;
  B(0xb13c) &= ~0x20;
  B(0xb384) &= ~0x20;
  B(0xcb5c) &= ~0x20;
  B(0xe8f4) &= ~0x20;
  StartDisplayFade(self + 0xf24c, 1, 0x10, 1, 1);
  *(u32 *)(self + 0xf300) = gNoCallback.a;
  *(u32 *)(self + 0xf304) = gNoCallback.b;
}
