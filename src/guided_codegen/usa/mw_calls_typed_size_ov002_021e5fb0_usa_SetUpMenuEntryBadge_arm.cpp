/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpMenuEntryBadge ov002_021e5fb0_usa_SetUpMenuEntryBadge
#define SetControlVisibility target_0200ea20
#define GetMenuBadgeIndex target_021ec6dc
#define LoadMenuScreenBackgrounds target_021e69a8
#define DrawMenuEntryPreview target_021de5a8
#define StartWidgetFadeOutAnimation target_02042694
#define SetEntryAnimation target_02011960
#define ShowEntryScoreDigits target_021eafa8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Flags {
  u8 unused : 4, pending : 1, open : 1, transition : 1, locked : 1;
};

extern "C" {
extern int target_020c94f4[], target_021a2cc4;
extern MemberCallbackRecord target_021ef7c0[];
extern u8 target_021a5a97[];
void LoadMenuScreenBackgrounds(u8 *, int, int, int), DrawMenuEntryPreview(u8 *, int),
    SetControlVisibility(u8 *, int), StartWidgetFadeOutAnimation(u8 *),
    SetEntryAnimation(u8 *, int, int), ShowEntryScoreDigits(u8 *, int);
int GetMenuBadgeIndex(u8 *, int);
}

extern "C" void SetUpMenuEntryBadge(u8 *scene) {
  target_020c94f4[131] = 255;
  target_020c94f4[133] = 256;
  target_020c94f4[122] = -32;
  target_020c94f4[143] = 0;
  LoadMenuScreenBackgrounds(scene, 7, 1, 0);
  DrawMenuEntryPreview(scene + 0x170e8, target_021a2cc4);
  SetControlVisibility(scene + 0x170e8, 1);
  StartWidgetFadeOutAnimation(scene + 0x170e8);
  MemberCallbackRecord p = target_021ef7c0[62];
  p.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x1739c) = p;
  int available = GetMenuBadgeIndex(scene, target_021a2cc4) != -1;
  if (available) {
    SetEntryAnimation(scene + 0x176b8, 0,
                    target_021a5a97[GetMenuBadgeIndex(scene, target_021a2cc4)]);
    SetControlVisibility(scene + 0x176b8, 1);
  } else
    SetControlVisibility(scene + 0x176b8, 0);
  if (!((Flags *)(scene + 0x2dc52))->locked)
    ShowEntryScoreDigits(scene, 1);
  ((Flags *)(scene + 0x2dc52))->open = 0;
  ((Flags *)(scene + 0x2dc52))->transition = 0;
}
