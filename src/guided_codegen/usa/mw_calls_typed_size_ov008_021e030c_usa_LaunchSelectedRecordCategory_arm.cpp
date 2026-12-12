/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LaunchSelectedRecordCategory ov008_021e030c_usa_LaunchSelectedRecordCategory
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gGraphicsColorPage target_021a2bb4
#define gGraphicsLastTool target_020c0b5c
#define gGraphicsEditColor target_021a2b78
#define ActivateButtonAndPlaySound target_02037bd4
#define ResetMenuSoundState target_02005f8c
#define PlaySoundEffectAlt target_02005bb0
#define ShowControlWithParams target_02012198
#define gSaveManagerHigh target_021cad24
#define StartScreenFadeOnce target_02005f30
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManagerHigh[], target_020ca010[], target_021a33da[],
    target_0219f010[];
extern unsigned target_021a5850;
extern int target_021a2c34, gGraphicsColorPage;
extern short gGraphicsLastTool, gGraphicsEditColor;
extern MemberCallbackRecord target_021e5540[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), ResetMenuSoundState(u8 *, int),
    PlaySoundEffectAlt(u8 *, int), StartScreenFadeOnce(u8 *, int),
    PlaySoundEffect(u8 *, int), MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    ShowControlWithParams(u8 *, int, int, int, int);
}
struct Widget {
  u8 pad[44];
  u8 flag;
  u8 rest[323];
};

extern "C" void LaunchSelectedRecordCategory(u8 *s, u8 *b) {
  ActivateButtonAndPlaySound(s, b, 0, 1, 0);
  if (target_021a33da[target_021a2c34]) {
    MoveWidgetToAbsolutePositionAlt(s + 0x22744 + target_021a2c34 * 368, 128, -48, 16, 4);
    MoveWidgetToAbsolutePositionAlt(s + 0x22b94, 128, -48, 16, 4);
    ((Widget *)(s + 0x22744))[target_021a2c34].flag &= ~1;
    s[0x22bc0] &= ~1;
    ShowControlWithParams(s + 0x2fa44, 2, 16, 8, 1);
    MemberCallbackRecord cb = target_021e5540[46];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x2faf8) = cb;
    gGraphicsLastTool = 1;
    gGraphicsEditColor = 0;
    gGraphicsColorPage = 0;
    ResetMenuSoundState(target_020ca010, 16);
    PlaySoundEffectAlt(s + 0x2265c, 16);
    *(int *)(target_0219f010 + 216) = 0;
    target_0219f010[211] = 0;
  }
}
