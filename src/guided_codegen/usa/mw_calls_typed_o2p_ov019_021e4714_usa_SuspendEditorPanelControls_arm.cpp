/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SuspendEditorPanelControls ov019_021e4714_usa_SuspendEditorPanelControls
#define SetAnimationActive target_0200ee2c
#define SetControlVisibility target_0200ea20
#define StopSoundHandle_02005be0 target_02005be0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
#define HideEditorPanelWithMotion target_02039864
#define FillTilemapRange target_02008e20
#define SetAnimationCallback target_0200ee5c
#define GetEditorToolbarOffset target_02203634
#define SetEntryAnimation target_02011960
#define IsObjectRuleSlotUsed target_02030a34
#define ResetEditorIdleTimer target_02039d3c
#define InvalidateEditorListItems target_021fc764
#define SetupSuspendPanelSlide target_02202e2c
#define SlideEditorControl_02202ecc target_02202ecc
#define PositionEditorPanel_0220421c target_0220421c
#define PositionEditorPanel_02204278 target_02204278
#define SetEditorInputMode1 target_022043bc
#define SetEditorBlendMode1 target_022043e8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef int s32;
#define M2C_FIELD(ptr, t, k) (*(t)((u8 *)(ptr) + (k)))
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_0220b5e0[];
int StopSoundHandle_02005be0(u8 *, int);
int FillTilemapRange(void *, int);
int SetControlVisibility(u8 *, int);
int SetAnimationActive(u8 *, int);
int SetAnimationCallback(u8 *, int, MemberCallbackRecord);
int MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int);
int SetEntryAnimation(u8 *, int, int);
int IsObjectRuleSlotUsed(void *, int, int);
int ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int);
int HideEditorPanelWithMotion(u8 *);
int ResetEditorIdleTimer(u8 *);
extern int target_021a0ad0;
extern int target_021a0b0c;
extern int target_021cad24;
int InvalidateEditorListItems(u8 *);
int SetupSuspendPanelSlide(u8 *, u8 *);
int SlideEditorControl_02202ecc(...);
int GetEditorToolbarOffset(u8 *);
int PositionEditorPanel_0220421c(u8 *, MemberCallbackRecord);
int PositionEditorPanel_02204278(u8 *, MemberCallbackRecord);
int SetEditorInputMode1(u8 *);
int SetEditorBlendMode1(u8 *);
}
static inline MemberCallbackRecord adjustedCallback(int i) {
  MemberCallbackRecord c = target_0220b5e0[i];
  c.encodedThisAdjustment -= 112;
  return c;
}
struct PanelState {
  u8 gap177968[1840];
  int mode;
  u8 gap178028[56];
  int slotIndex;
  u8 gap178196[164];
  int selectedObject;
  u8 gap178256[56];
  int savedPosition;
  u8 gap178264[4];
  int scrollPosition;
};

extern "C" void SuspendEditorPanelControls(u8 *editor,
                                                              u8 *panel) {

  s32 occupied;
  s32 empty;

  if (IsObjectRuleSlotUsed(M2C_FIELD(&target_021cad24, void **, 0xB2C),
                      ((PanelState *)(editor + 0x2b000))->selectedObject,
                      0) == 0) {
    empty = 1;
  } else {
    empty = 0;
  }
  switch (((PanelState *)(editor + 0x2b000))->mode) {
  case 0x0:
    ActivateButtonAndPlaySound(editor, panel, 0, 1, 0);
    M2C_FIELD(editor, u8 *, 0x58) = (u8)(M2C_FIELD(editor, u8 *, 0x58) | 0x80);
    StopSoundHandle_02005be0(editor + 0x29E0, 0);
    MoveWidgetToAbsolutePositionAlt(editor + 0x7BC8, 0, 0, 8, 4);
    *(MemberCallbackRecord *)(editor + 0x7c7c) = adjustedCallback(130);
    PositionEditorPanel_02204278(editor, target_020bfc00);
    SetAnimationActive(editor + 0x2AC8, 0);
    SetAnimationActive(editor + 0x2C38, 0);
    SetAnimationActive(editor + 0x3088, 0);
    SetAnimationActive(editor + 0x31F8, 0);
    if (empty == 0) {
      occupied = 1;
    } else {
      occupied = 0;
    }
    SetAnimationActive(editor + 0x2DA8, occupied);
    SetAnimationActive(editor + 0x3648, empty);
    SetAnimationActive(editor + 0x3D78, 0);
    SetAnimationActive(editor + 0x4618, 0);
    SetAnimationActive(editor + 0x4788, 0);
    SetAnimationActive(editor + 0x48F8, 0);
    SetAnimationActive(editor + 0x4A68, 0);
    SetAnimationActive(editor + 0x4BD8, 0);
    SetAnimationActive(editor + 0x4D48, 0);
    SetAnimationActive(editor + 0x4EB8, 0);
    SetAnimationActive(editor + 0x55E8, 0);
    SetAnimationActive(editor + 0x63B0, 0);
    SetEntryAnimation(editor + 0x2DA8, 0, 0);
    HideEditorPanelWithMotion(editor);
    SetControlVisibility(editor + 0x7BC8, 0);
    SetControlVisibility(editor + 0xA9F8, 0);
    SetControlVisibility(editor + 0x5028, 0);
    SetControlVisibility(editor + 0x5198, 0);
    FillTilemapRange(&target_021a0ad0, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    break;
  case 0x40:
  case 0x1:
    ActivateButtonAndPlaySound(editor, panel, 0, 1, 0);
    M2C_FIELD(editor, u8 *, 0x58) = (u8)(M2C_FIELD(editor, u8 *, 0x58) | 0x80);
    StopSoundHandle_02005be0(editor + 0x29E0, 0);
    SetEditorInputMode1(editor);
    SetupSuspendPanelSlide(editor, editor + 0x147E0);
    MoveWidgetToAbsolutePositionAlt(editor + 0xD8D0, 0x100, GetEditorToolbarOffset(editor), 8, 4);
    SetAnimationCallback(editor + 0xD8D0, 0, target_020bfc00);
    PositionEditorPanel_0220421c(editor, target_020bfc00);
    HideEditorPanelWithMotion(editor);
    SetAnimationActive(editor + 0x4618, 0);
    SetAnimationActive(editor + 0x4788, 0);
    SetAnimationActive(editor + 0x48F8, 0);
    SetAnimationActive(editor + 0x4A68, 0);
    SetAnimationActive(editor + 0x2DA8, 0);
    if ((((PanelState *)(editor + 0x2b000))->mode == 0x40) ||
        (((PanelState *)(editor + 0x2b000))->slotIndex != 0)) {
      SetAnimationActive(editor + 0x2F18, 0);
    }
    break;
  case 0x41:
  case 0xD:
    ActivateButtonAndPlaySound(editor, panel, 0, 1, 0);
    M2C_FIELD(editor, u8 *, 0x58) = (u8)(M2C_FIELD(editor, u8 *, 0x58) | 0x80);
    StopSoundHandle_02005be0(editor + 0x29E0, 0);
    ((PanelState *)(editor + 0x2b000))->savedPosition =
        (s32)((PanelState *)(editor + 0x2b000))->scrollPosition;
    SetEditorBlendMode1(editor);
    SlideEditorControl_02202ecc(editor, editor + 0x15438);
    MoveWidgetToAbsolutePositionAlt(editor + 0xD8D0, 0x100, GetEditorToolbarOffset(editor), 8, 4);
    SetAnimationCallback(editor + 0xD8D0, 0, target_020bfc00);
    SetAnimationActive(editor + 0xC84, 0);
    HideEditorPanelWithMotion(editor);
    SetAnimationActive(editor + 0x4618, 0);
    SetAnimationActive(editor + 0x4788, 0);
    SetAnimationActive(editor + 0x48F8, 0);
    SetAnimationActive(editor + 0x4A68, 0);
    InvalidateEditorListItems(editor);
    break;
  }
  ResetEditorIdleTimer(editor);
}
