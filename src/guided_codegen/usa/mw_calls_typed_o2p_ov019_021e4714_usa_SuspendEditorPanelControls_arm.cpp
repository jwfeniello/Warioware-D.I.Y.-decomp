#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef int s32;
#define M2C_FIELD(ptr, t, k) (*(t)((u8 *)(ptr) + (k)))
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_0220b5e0[];
int target_02005be0(u8 *, int);
int target_02008e20(void *, int);
int target_0200ea20(u8 *, int);
int target_0200ee2c(u8 *, int);
int target_0200ee5c(u8 *, int, MemberCallbackRecord);
int target_0200f084(u8 *, int, int, int, int);
int target_02011960(u8 *, int, int);
int target_02030a34(void *, int, int);
int target_02037bd4(u8 *, u8 *, int, int, int);
int target_02039864(u8 *);
int target_02039d3c(u8 *);
extern int target_021a0ad0;
extern int target_021a0b0c;
extern int target_021cad24;
int target_021fc764(u8 *);
int target_02202e2c(u8 *, u8 *);
int target_02202ecc(...);
int target_02203634(u8 *);
int target_0220421c(u8 *, MemberCallbackRecord);
int target_02204278(u8 *, MemberCallbackRecord);
int target_022043bc(u8 *);
int target_022043e8(u8 *);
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

extern "C" void ov019_021e4714_usa_SuspendEditorPanelControls(u8 *editor,
                                                              u8 *panel) {

  s32 occupied;
  s32 empty;

  if (target_02030a34(M2C_FIELD(&target_021cad24, void **, 0xB2C),
                      ((PanelState *)(editor + 0x2b000))->selectedObject,
                      0) == 0) {
    empty = 1;
  } else {
    empty = 0;
  }
  switch (((PanelState *)(editor + 0x2b000))->mode) {
  case 0x0:
    target_02037bd4(editor, panel, 0, 1, 0);
    M2C_FIELD(editor, u8 *, 0x58) = (u8)(M2C_FIELD(editor, u8 *, 0x58) | 0x80);
    target_02005be0(editor + 0x29E0, 0);
    target_0200f084(editor + 0x7BC8, 0, 0, 8, 4);
    *(MemberCallbackRecord *)(editor + 0x7c7c) = adjustedCallback(130);
    target_02204278(editor, target_020bfc00);
    target_0200ee2c(editor + 0x2AC8, 0);
    target_0200ee2c(editor + 0x2C38, 0);
    target_0200ee2c(editor + 0x3088, 0);
    target_0200ee2c(editor + 0x31F8, 0);
    if (empty == 0) {
      occupied = 1;
    } else {
      occupied = 0;
    }
    target_0200ee2c(editor + 0x2DA8, occupied);
    target_0200ee2c(editor + 0x3648, empty);
    target_0200ee2c(editor + 0x3D78, 0);
    target_0200ee2c(editor + 0x4618, 0);
    target_0200ee2c(editor + 0x4788, 0);
    target_0200ee2c(editor + 0x48F8, 0);
    target_0200ee2c(editor + 0x4A68, 0);
    target_0200ee2c(editor + 0x4BD8, 0);
    target_0200ee2c(editor + 0x4D48, 0);
    target_0200ee2c(editor + 0x4EB8, 0);
    target_0200ee2c(editor + 0x55E8, 0);
    target_0200ee2c(editor + 0x63B0, 0);
    target_02011960(editor + 0x2DA8, 0, 0);
    target_02039864(editor);
    target_0200ea20(editor + 0x7BC8, 0);
    target_0200ea20(editor + 0xA9F8, 0);
    target_0200ea20(editor + 0x5028, 0);
    target_0200ea20(editor + 0x5198, 0);
    target_02008e20(&target_021a0ad0, 0);
    target_02008e20(&target_021a0b0c, 0);
    break;
  case 0x40:
  case 0x1:
    target_02037bd4(editor, panel, 0, 1, 0);
    M2C_FIELD(editor, u8 *, 0x58) = (u8)(M2C_FIELD(editor, u8 *, 0x58) | 0x80);
    target_02005be0(editor + 0x29E0, 0);
    target_022043bc(editor);
    target_02202e2c(editor, editor + 0x147E0);
    target_0200f084(editor + 0xD8D0, 0x100, target_02203634(editor), 8, 4);
    target_0200ee5c(editor + 0xD8D0, 0, target_020bfc00);
    target_0220421c(editor, target_020bfc00);
    target_02039864(editor);
    target_0200ee2c(editor + 0x4618, 0);
    target_0200ee2c(editor + 0x4788, 0);
    target_0200ee2c(editor + 0x48F8, 0);
    target_0200ee2c(editor + 0x4A68, 0);
    target_0200ee2c(editor + 0x2DA8, 0);
    if ((((PanelState *)(editor + 0x2b000))->mode == 0x40) ||
        (((PanelState *)(editor + 0x2b000))->slotIndex != 0)) {
      target_0200ee2c(editor + 0x2F18, 0);
    }
    break;
  case 0x41:
  case 0xD:
    target_02037bd4(editor, panel, 0, 1, 0);
    M2C_FIELD(editor, u8 *, 0x58) = (u8)(M2C_FIELD(editor, u8 *, 0x58) | 0x80);
    target_02005be0(editor + 0x29E0, 0);
    ((PanelState *)(editor + 0x2b000))->savedPosition =
        (s32)((PanelState *)(editor + 0x2b000))->scrollPosition;
    target_022043e8(editor);
    target_02202ecc(editor, editor + 0x15438);
    target_0200f084(editor + 0xD8D0, 0x100, target_02203634(editor), 8, 4);
    target_0200ee5c(editor + 0xD8D0, 0, target_020bfc00);
    target_0200ee2c(editor + 0xC84, 0);
    target_02039864(editor);
    target_0200ee2c(editor + 0x4618, 0);
    target_0200ee2c(editor + 0x4788, 0);
    target_0200ee2c(editor + 0x48F8, 0);
    target_0200ee2c(editor + 0x4A68, 0);
    target_021fc764(editor);
    break;
  }
  target_02039d3c(editor);
}
