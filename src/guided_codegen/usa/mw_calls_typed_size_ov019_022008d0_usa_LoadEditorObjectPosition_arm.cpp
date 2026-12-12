/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorObjectPosition ov019_022008d0_usa_LoadEditorObjectPosition
#define ReadSignedRuleBits target_0202d6f8
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define SetControlVisibility target_0200ea20
#define SetEditorControlByIndex target_02206510
#define SetEntryAnimation target_02011960
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define GetObjectAnimationByte target_02030fec
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define DrawEditorPromptBackground target_02038ca0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define GetMessageString target_0200c3cc
#define RestartMicrogameRuntime target_01ff9d5c
#define ConfigureEditorCursor target_02203a44
#define GetSpriteTileOffsetForEngine target_020168f8
#define LoadEditorRegionTilemap_021f81ac target_021f81ac
#define SetObjectAnimationPreviewParams target_02032f98
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define SetEditorObjectPositionClamped target_021fb9cc
#define CheckObjectOrder target_02031b7c
#define GetAbsoluteX target_0200eed4
#define IsObjectRuleSlotUsed target_02030a34
#define IsSceneEnabled target_02039dbc
#define SetEditorInputMode1 target_022043bc
#define MoveControlToControl target_0200ef78
#define ShowSlidingEditorControl_02203498 target_02203498
#define ShowEditorCursorWidget target_02203568
#define SetAnimationActive target_0200ee2c
#define SeekControlAnimationToEnd target_0200e360
#define LoadEditorBackgrounds target_021f168c
#define ApplySpriteIfEnabled target_02005b84
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define LoadEditorToolbarTilesTop target_021f72fc
#define LoadEditorRowTilesNext target_021f7370
#define LoadEditorModePanelTilemapA target_021f7d38
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshObjectAnimationSlotPreviews target_021f8e24
#define RefreshEditorRangeControls target_021fb614
#define PositionEditorList target_02203818
#define LoadEditorFrameTilemap target_021f80b0
#define GetObjectAnimationByte15 target_020310a4
#define ActivateEditorPanel_02203dd0 target_02203dd0
#define DrawObjectAnimationName target_021f1790
#define DrawMenuLabels_021f6f14 target_021f6f14
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RefreshAnimationFrameControls target_021f9654
#define StartEditorObjectMotionPreview target_021f908c
#define UpdateRegionPopupButtons target_021fc8a0
#define DrawEditorRegionPreviewBox target_022018bc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
int ReadRuleBits(u8 *, int, int), ClampUnsigned_021e389c(int, int, int),
    ReadSignedRuleBits(u8 *, int, int), GetAbsoluteX(u8 *),
    IsObjectRuleSlotUsed(u8 *, int, int), IsSceneEnabled();
void SetEditorInputMode1(u8 *), SetControlVisibility(u8 *, int),
    MoveControlToControl(u8 *, u8 *), ShowSlidingEditorControl_02203498(u8 *, u8 *, int, int),
    ShowEditorCursorWidget(u8 *), SetAnimationActive(u8 *, int), SeekControlAnimationToEnd(u8 *),
    LoadEditorBackgrounds(u8 *, int), ApplySpriteIfEnabled(u8 *, int),
    DrawMenuRowMessages_021f6a54(u8 *), LoadEditorToolbarTilesTop(u8 *), LoadEditorRowTilesNext(u8 *),
    LoadEditorModePanelTilemapA(u8 *), RefreshObjectSlotEditButtons(u8 *), RefreshObjectAnimationSlotPreviews(u8 *);
}
struct Flags {
  unsigned char low : 7, active : 1;
};
extern "C" {
extern u8 target_021cad24[], target_021a2760[];
void ShowSlidingEditorControl_022032e4(u8 *, u8 *, int, int), RefreshEditorRangeControls(u8 *),
    PositionEditorList(u8 *), DrawEditorPromptBackground(u8 *, u8 *, int),
    ResetEditorPanelControlVisibility(u8 *), LoadEditorFrameTilemap(u8 *);
int GetMessageString(u8 *, int), SetEditorControlByIndex(u8 *, int, int, int);
}
extern "C" {
int GetObjectAnimationByte15(u8 *, int, int);
void ActivateEditorPanel_02203dd0(u8 *), DrawObjectAnimationName(u8 *, int, int),
    DrawMenuLabels_021f6f14(u8 *), LoadEditorOptionTilemap_021f80f8(u8 *), RefreshAnimationFrameControls(u8 *);
}
struct OptionFlag {
  unsigned char set : 1;
};
extern "C" {
void RestartMicrogameRuntime(u8 *), StartEditorObjectMotionPreview(u8 *), ConfigureEditorCursor(u8 *),
    UpdateRegionPopupButtons(u8 *), GetSpriteTileOffsetForEngine(u8 *), LoadEditorRegionTilemap_021f81ac(u8 *, int),
    DrawEditorRegionPreviewBox(u8 *);
}
#include "src/guided_codegen/usa/member_callback.h"
struct ToolFlags {
  unsigned char a : 3, active : 1;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
void SetObjectAnimationPreviewParams(u8 *, u8 *, int, int, int),
    UpdateEditorObjectAnimationRecord(u8 *, u8 *, int), SetEntryAnimation(u8 *, int, int),
    SetEditorObjectPositionClamped(u8 *, int, int, int), ClearFlagAndRefresh_0200d49c(u8 *);
int CheckObjectOrder(u8 *, int, int), GetObjectAnimationByte(u8 *, int);
}
struct Placement {
  u8 header[20];
  short x, y;
  u8 rest[256];
};
static inline void translate(Placement *dst, int x, int y) {
  dst->x = x - 128;
  dst->y = y - 96;
}

extern "C" void LoadEditorObjectPosition(u8 *s,
                                                            int refresh) {
  *(u8 **)(s + 0x2b9a0) = s + 0x5ed08;
  RestartMicrogameRuntime(s + 0x2b99c);
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2])) {
    switch ((*(int *)(s + 177968))) {
    case 34:
    case 44:
      (*(short *)(s + 0x2b82e)) =
          *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178676) / 4096;
      (*(short *)(s + 0x2b830)) =
          *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178680) / 4096;
      break;
    case 38:
      switch (ClampUnsigned_021e389c(
          ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 2), 0,
          1)) {
      case 0:
        (*(short *)(s + 0x2b82e)) =
            *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178676) / 4096;
        (*(short *)(s + 0x2b830)) =
            *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178680) / 4096;
        break;
      case 1:
        (*(short *)(s + 0x2b82e)) =
            ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 16, 10);
        (*(short *)(s + 0x2b830)) =
            ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 26, 10);
        break;
      }
      break;
    case 8:
      (*(short *)(s + 0x2b82e)) =
          96 +
          *(signed char *)((target_021cb850 + (*(int *)(s + 178024)) * 136) +
                           0xb189);
      (*(short *)(s + 0x2b830)) =
          64 +
          *(signed char *)((target_021cb850 + (*(int *)(s + 178024)) * 136) +
                           0xb18a);
      break;
    default:
      (*(short *)(s + 0x2b82e)) = 96;
      (*(short *)(s + 0x2b830)) = 64;
      break;
    }
  } else {
    switch ((*(int *)(s + 177968))) {
    case 8:
    case 11:
      (*(short *)(s + 0x2b82e)) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 17, 10);
      (*(short *)(s + 0x2b830)) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 27, 10);
      break;
    case 44:
    case 47:
      (*(short *)(s + 0x2b82e)) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 22, 10);
      (*(short *)(s + 0x2b830)) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 32, 10);
      break;
    case 34:
    case 36:
      (*(short *)(s + 0x2b82e)) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 16, 10);
      (*(short *)(s + 0x2b830)) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 26, 10);
      break;
    case 38:
      (*(short *)(s + 0x2b82e)) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 38, 10);
      (*(short *)(s + 0x2b830)) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 48, 10);
      break;
    case 54:
      (*(short *)(s + 0x2b82e)) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 10);
      (*(short *)(s + 0x2b830)) =
          ReadSignedRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 22, 10);
      break;
    }
  }
  (*(int *)(s + 178216)) = 0;
  ShowSlidingEditorControl_022032e4(s, s + 0x1ede8, refresh, 1);
  u8 *widget = s + 0x1f310;
  short px = (*(short *)(s + 0x2b82e)) + 32,
        py = (*(short *)(s + 0x2b830)) + 32;
  int object;
  u8 **const model = &target_021cb850;
  *(MemberCallbackRecord *)(s + 0x1f384) = target_020bfc00;
  SetObjectAnimationPreviewParams(widget, (*model), (*(int *)(s + 178024)),
                  (*(int *)(s + 178164)), 0);
  *(short *)(s + 0x1f324) = px;
  *(short *)(s + 0x1f326) = py;
  SetControlVisibility(s + 0x1f428, 0);
  object = -1;
  switch ((*(int *)(s + 177968))) {
  case 11:
    object = ClampUnsigned_021e389c(
        ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 13, 4), 0,
        14);
    break;
  case 47:
    object = ClampUnsigned_021e389c(
        ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 18, 4), 0,
        14);
    break;
  case 36:
    object = ClampUnsigned_021e389c(
        ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 4), 0,
        14);
    break;
  case 54:
    object = ClampUnsigned_021e389c(
        ReadRuleBits(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 4), 0,
        14);
    break;
  }
  SetControlVisibility(s + 0x1f030, 0);
  if (object != -1) {
    SetControlVisibility(s + 0x1f428, 1);
    UpdateEditorObjectAnimationRecord(s + 0x1f428, (*model), object);
    *(short *)(s + 0x1f4fc) =
        CheckObjectOrder((*model), (*(int *)(s + 178024)), object) ? 2 : 1;
    SetControlVisibility(s + 0x1f030, 1);
    SetEntryAnimation(s + 0x1f030, 0, GetObjectAnimationByte((*model), object));
  }
  SetEntryAnimation(s + 0x1f1a0, 0,
                  GetObjectAnimationByte((*model), (*(int *)(s + 178024))));
  *(short *)(s + 0x1f1b4) = px;
  *(short *)(s + 0x1f1b6) = py;
  SetEditorObjectPositionClamped(s, (*(short *)(s + 0x2b82e)), (*(short *)(s + 0x2b830)), 0);
  if (object != -1) {
    u8 *table = s + 0x5ed20;
    u8 *src = table + *(int *)(s + 0x1f508) * 280;
    int ax = px + *(short *)(src + 20);
    int ay = py + *(short *)(src + 22);
    u8 *dst = table + (*(int *)(s + 178024)) * 280;
    *(short *)(dst + 20) = ax - 128;
    *(short *)(dst + 22) = ay - 96;
  }
  ConfigureEditorCursor(s);
  int msg;
  switch ((*(int *)(s + 177968))) {
  case 44:
    msg = 1310820;
    break;
  case 47:
    msg = 1310818;
    break;
  case 34:
    msg = 1310829;
    break;
  case 36:
    msg = 1310828;
    break;
  case 38:
    msg = 1310824;
    break;
  case 54:
    msg = 1310814;
    break;
  default:
    msg = 0x140095;
    break;
  }
  DrawEditorPromptBackground(s, s + 0x2528, GetMessageString(target_021a2760, msg));
  ResetEditorPanelControlVisibility(s);
  ((OptionFlag *)(s + 14308))->set = 1;
  ((OptionFlag *)(s + 15044))->set = 1;
  ((OptionFlag *)(s + 14676))->set = 0;
  ((OptionFlag *)(s + 15412))->set = 0;
  ClearFlagAndRefresh_0200d49c(s + 0x394c);
  ClearFlagAndRefresh_0200d49c(s + 0x3c2c);
  GetSpriteTileOffsetForEngine(s + 0x2b978);
  LoadEditorRegionTilemap_021f81ac(s, !((ToolFlags *)(s + 0x1f448))->active);
  {
    int active =
        SetEditorControlByIndex(s, (*(int *)(s + 178024)), (*(int *)(s + 178028)),
                        (*(int *)(s + 178184)));
    s[127792] = (s[127792] & ~128) | ((active & 1) << 7);
  }
  {
    int active =
        SetEditorControlByIndex(s, (*(int *)(s + 178024)), (*(int *)(s + 178028)),
                        (*(int *)(s + 178184)));
    s[126688] = (s[126688] & ~128) | ((active & 1) << 7);
  }
}
