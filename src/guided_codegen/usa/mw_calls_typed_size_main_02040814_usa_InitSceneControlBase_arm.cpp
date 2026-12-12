/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneControlBase main_02040814_usa_InitSceneControlBase
#define ConstructImageBuffer target_01ff81c4
#define ConstructSceneControlBase target_02008c18
#define gNoCallback target_020bfc00
#define ConstructMenuControlBase target_0200fe84
#define ConstructPaletteResource target_02007930
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_020c209c[];
extern MemberCallbackRecord gNoCallback;
void ConstructMenuControlBase(u8 *), ConstructPaletteResource(u8 *), ConstructImageBuffer(u8 *),
    ConstructSceneControlBase(u8 *);
}

extern "C" u8 *InitSceneControlBase(u8 *control) {
  ConstructMenuControlBase(control);
  *(u8 **)control = target_020c209c;
  ConstructPaletteResource(control + 0xdc);
  ConstructImageBuffer(control + 0xe8);
  ConstructImageBuffer(control + 0x110);
  ConstructImageBuffer(control + 0x138);
  ConstructImageBuffer(control + 0x160);
  ConstructSceneControlBase(control + 0x188);
  ConstructSceneControlBase(control + 0x19c);
  *(int *)(control + 0xd8) = 0;
  *(int *)(control + 0x1b0) = 0;
  *(int *)(control + 0x1b4) = 0;
  *(int *)(control + 0x1b8) = 255;
  *(int *)(control + 0x1bc) = 0;
  *(int *)(control + 0x1c0) = 192;
  control[0x1c4] = 0;
  control[0x1c5] = 0;
  control[0x1c6] = 0;
  *(int *)(control + 0x1c8) = 0;
  *(int *)(control + 0x1cc) = 2;
  control[0x1d0] = 0;
  control[0x1d1] = 0;
  control[0x1d2] = 0;
  control[0x1d3] = 0;
  *(int *)(control + 0x220) = 0;
  *(int *)(control + 0x224) = 0;
  *(int *)(control + 0x228) = 0;
  *(int *)(control + 0x22c) = 0;
  *(int *)(control + 0x230) = 0;
  for (int i = 0; i < 15; i++)
    *(int *)(control + i * 4 + 0x234) = 0;
  for (int i = 0; i < 6; i++)
    *(int *)(control + i * 4 + 0x270) = 0;
  for (int i = 0; i < 3; i++)
    *(int *)(control + i * 4 + 0x288) = 0;
  for (int i = 0; i < 6; i++)
    *(int *)(control + i * 4 + 0x294) = 0;
  *(int *)(control + 0x2ac) = 0;
  *(int *)(control + 0x2b0) = 0;
  *(MemberCallbackRecord *)(control + 0x2b4) = gNoCallback;
  return control;
}
