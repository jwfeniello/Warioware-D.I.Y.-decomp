/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSongGenerator ov018_021f7b48_usa_InitializeSongGenerator
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBase target_0200fe84
#define ConstructSceneControlBase target_02008c18
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_0220c528[];
void ConstructMenuControlBase(u8 *), ConstructSceneControlBase(u8 *), ConstructMenuControlBaseB(u8 *),
    ConstructWidgetList_02011758(u8 *), DestructWidget_02012898(u8 *);
void ConstructArrayElements(void *, int, int, void (*)(u8 *), void (*)(u8 *));
}
#define I(o) (*(int *)(s + (o)))
#define S(o) (*(short *)(s + (o)))

extern "C" u8 *InitializeSongGenerator(u8 *s) {
  int j;
  int k;
  ConstructMenuControlBase(s);
  *(u8 **)s = target_0220c528;
  ConstructSceneControlBase(s + 0xec);
  ConstructMenuControlBaseB(s + 0x104);
  ConstructMenuControlBaseB(s + 476);
  ConstructArrayElements(s + 692, 5, 368, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 2532);
  ConstructArrayElements(s + 2748, 6, 368, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 4956);
  ConstructArrayElements(s + 5172, 9, 368, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 8484);
  ConstructArrayElements(s + 8700, 3, 368, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 9804);
  ConstructArrayElements(s + 10020, 3, 368, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 11124);
  ConstructArrayElements(s + 11340, 6, 368, ConstructWidgetList_02011758, DestructWidget_02012898);
  I(0xd8) = 0;
  I(0xdc) = 0;
  S(0xe0) = 0;
  S(0xe2) = 0;
  I(0xe8) = 0;
  I(0x100) = 0;
  *(MemberCallbackRecord *)(s + 13556) = target_020bfc00;
  *(MemberCallbackRecord *)(s + 13564) = target_020bfc00;
  *(MemberCallbackRecord *)(s + 13572) = target_020bfc00;
  s[0x350f] = 4;
  s[0x3510] = 0;
  s[0x350e] = 0;
  s[0x350d] = 2;
  for (int i = 0; i < 8; ++i) {
    u8 *p = s + i * 7;
    p[0x351c] = 0;
    p[0x351d] = 0;
    for (j = 0; j < 5; ++j)
      ((signed char *)p + j)[0x351e] = -1;
    (s + i)[0x3511] = 0;
  }
  s[0x3519] = 0;
  s[0x3554] = 0;
  s[0x3555] = 0;
  for (k = 0; k < 8; ++k)
    (s + k)[0x3556] = 0;
  s[0x351a] = 24;
  s[0x351b] = 0;
  I(0x3560) = 0;
  I(0x3564) = 0;
  I(0x3568) = 0;
  I(0x356c) = 0;
  I(0x3580) = 0;
  I(0x3584) = 0;
  I(0x3588) = 0;
  I(0x358c) = 0;
  return s;
}
