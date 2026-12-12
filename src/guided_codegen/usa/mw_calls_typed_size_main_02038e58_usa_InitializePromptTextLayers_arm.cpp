/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializePromptTextLayers main_02038e58_usa_InitializePromptTextLayers
#define gSceneSteps target_020c1478
#define gSubBg1 target_021a0b34
#define gBgLayers target_021a0ad0
#define gScreens target_020c94f4
#define gFont target_021a0a38
#define InitCanvasSurface target_01ff82f0
#define FillTilemapRange target_02008e20
#define CopyTilemapRectangle target_0200906c
#define FillTilemapSequence target_02009770
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadTwoResources target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define QueueCanvasToVram target_01ff87cc
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct ScenePrimary {
  u8 bytes[56];
};
struct Receiver {
  u8 active;
};
struct Scene : ScenePrimary, Receiver {};
struct Flags {
  u8 active : 1;
};
struct Canvas {
  u8 data[20];
  void (**methods)(Canvas *, int);
};
extern "C" {
extern u8 target_020c1a88[], target_020c1ae4[], gBgLayers[],
    target_021a0b48[], gSubBg1[], gScreens[], gFont[];
extern MemberCallbackRecord gSceneSteps[];
void LoadTwoResources(u8 *), InitCanvasSurface(u8 *, int, int),
    LoadCharacterGraphicsFile(int, u8 *, int, int), FillTilemapRange(u8 *, int),
    CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    FillTilemapSequence(u8 *, int, int, int, int, int),
    NNS_G2dCharCanvasInitForBG(Canvas *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(u8 *, Canvas *, u8 *, int, int),
    QueueCanvasToVram(u8 *, int, int), MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    AttachChildToVector_02010eb0(u8 *, u8 *);
}

extern "C" void InitializePromptTextLayers(u8 *s, int message,
                                                             u8 alternate,
                                                             int attach) {
  LoadTwoResources(target_020c1a88);
  s[0x23e5] = alternate;
  InitCanvasSurface(s + 0x233c, 27, 3);
  InitCanvasSurface(s + 0x2364, 27, 3);
  LoadCharacterGraphicsFile(38, target_020c1ae4, 0, 0);
  gBgLayers[136] = 1;
  FillTilemapRange(target_021a0b48, 0);
  CopyTilemapRectangle(target_021a0b48, 0, 20, 32, 4, s + 0x238c, 0,
                  ((s[0x23e5] != 0) << 2));
  FillTilemapSequence(target_021a0b48, 4, 21, 53264, 27, 3);
  gBgLayers[116] = 1;
  FillTilemapRange(gSubBg1, 0);
  CopyTilemapRectangle(gSubBg1, 0, 20, 32, 4, s + 0x238c, 0, 8);
  FillTilemapSequence(gSubBg1, 4, 21, 53360, 27, 3);
  *(int *)(gScreens + 0x1e4) = -2;
  *(int *)(gScreens + 0x1ec) = -2;
  *(short *)(s + 0xe28) = 2;
  *(short *)(s + 0xe2a) = 32;
  *(u8 **)(s + 0xe6c) = (u8 *)static_cast<Receiver *>((Scene *)s);
  *(MemberCallbackRecord *)(s + 0xe70) = gSceneSteps[12];
  MemberCallbackRecord cb0 = gSceneSteps[13];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 3768) = cb0;
  MemberCallbackRecord cb1 = gSceneSteps[2];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 3784) = cb1;
  NNS_G2dCharCanvasInitForBG((Canvas *)(s + 0x23a0), *(u8 **)(s + 0x2340), 27, 3, 4);
  NNS_G2dTextCanvasInit(s + 0x23b8, (Canvas *)(s + 0x23a0), gFont, 0, 4);
  Canvas canvas;
  u8 text[16];
  NNS_G2dCharCanvasInitForBG(&canvas, *(u8 **)(s + 0x2340), 27, 3, 4);
  NNS_G2dTextCanvasInit(text, &canvas, gFont, 0, 0);
  canvas.methods[1](&canvas, 1);
  *(int *)(s + 0x23d0) = message;
  QueueCanvasToVram(s + 0x233c, 38, 512);
  if (attach) {
    *(short *)(s + 0xd60) = 2;
    *(u8 **)(s + 0xda4) = (u8 *)static_cast<Receiver *>((Scene *)s);
    *(MemberCallbackRecord *)(s + 0xda8) = gSceneSteps[24];
    MoveWidgetToAbsolutePositionAlt(s + 0xd4c, 2, 32, 16, 1);
    ((Flags *)(s + 0xd78))->active = 1;
    AttachChildToVector_02010eb0(s + 0x38, s + 0xd4c);
  }
  AttachChildToVector_02010eb0(s + 0x38, s + 0xe14);
}
