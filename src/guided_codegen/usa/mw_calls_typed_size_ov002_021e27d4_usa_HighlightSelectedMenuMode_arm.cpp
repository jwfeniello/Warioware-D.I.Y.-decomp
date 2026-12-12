/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HighlightSelectedMenuMode ov002_021e27d4_usa_HighlightSelectedMenuMode
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define ComputeMenuWindowCoordinates target_02046830
#define MoveControlToControl target_0200ef78
#define SetMenuControlsVisibility target_020463c0
#define gNoCallback target_020bfc00
#define UnlockFinalMenuEntries target_021e26b0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gNoCallback, target_021ef7c0[];
extern int gScreens[];
void SetControlVisibility(u8 *, int), ComputeMenuWindowCoordinates(u8 *, int, int),
    MoveControlToControl(u8 *, u8 *), SetMenuControlsVisibility(u8 *, int, int, int),
    UnlockFinalMenuEntries(u8 *, u8 *);
}

extern "C" void HighlightSelectedMenuMode(u8 *scene,
                                                             u8 *widget) {
  *(MemberCallbackRecord *)(widget + 180) = gNoCallback;
  scene[88] |= 128;
  switch (*(int *)(scene + 0x2dc4c)) {
  case 5: {
    SetControlVisibility(scene + 0x21c9c, 1);
    ComputeMenuWindowCoordinates(scene + 0x21c9c, 16, 1);
    MoveControlToControl(scene + 0x21c9c, scene + 0xb774);
    scene[0x21d66] = 1;
    *(short *)(scene + 0x21cb6) = 20;
    *(short *)(scene + 0x21cb8) = 20;
    *(short *)(scene + 0x21d68) = 20;
    scene[0x21d64] |= 4;
    SetMenuControlsVisibility(scene + 0x21c9c, 1, 16, -1);
    MemberCallbackRecord p = target_021ef7c0[128];
    p.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x21d50) = p;
    gScreens[69] |= 1;
    break;
  }
  case 6: {
    SetControlVisibility(scene + 0x21c9c, 1);
    ComputeMenuWindowCoordinates(scene + 0x21c9c, 16, 1);
    MoveControlToControl(scene + 0x21c9c, scene + 0xb8e4);
    scene[0x21d66] = 1;
    *(short *)(scene + 0x21cb6) = 20;
    *(short *)(scene + 0x21cb8) = 20;
    *(short *)(scene + 0x21d68) = 20;
    scene[0x21d64] |= 4;
    SetMenuControlsVisibility(scene + 0x21c9c, 1, 16, -1);
    MemberCallbackRecord p = target_021ef7c0[2];
    p.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x21d50) = p;
    gScreens[69] |= 1;
    break;
  }
  case 18:
    UnlockFinalMenuEntries(scene, widget);
    break;
  }
}
