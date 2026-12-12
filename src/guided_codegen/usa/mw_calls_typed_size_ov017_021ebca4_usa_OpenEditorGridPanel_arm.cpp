/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorGridPanel ov017_021ebca4_usa_OpenEditorGridPanel
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define SetControlPositionAndRefresh target_0200ef44
#define FillTilemapRange target_02008e20
#define DrawEditorPromptBackground target_02038ca0
#define RefreshGraphicsSelectionPreviews target_021f45f0
#define RefreshGraphicsFramePreviews target_021f489c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02202600[];
extern u8 target_021a0af8[];
void SetControlVisibility(u8 *, int), SetEntryAnimation(u8 *, int, int),
    SetControlPositionAndRefresh(u8 *, int, int), FillTilemapRange(u8 *, int),
    DrawEditorPromptBackground(u8 *, u8 *, int), RefreshGraphicsSelectionPreviews(u8 *),
    RefreshGraphicsFramePreviews(u8 *, int);
}

extern "C" void OpenEditorGridPanel(u8 *s) {
  SetControlVisibility(s + 11148, 0);
  SetControlVisibility(s + 15100, 0);
  SetControlVisibility(s + 18680, 0);
  SetControlVisibility(s + 20772, 0);
  SetControlVisibility(s + 22864, 0);
  SetControlVisibility(s + 23840, 0);
  SetControlVisibility(s + 25932, 0);
  SetControlVisibility(s + 31372, 0);
  SetControlVisibility(s + 31740, 0);
  SetControlVisibility(s + 36064, 0);
  SetControlVisibility(s + 36432, 0);
  SetControlVisibility(s + 48424, 0);
  SetControlVisibility(s + 115584, 0);
  SetControlVisibility(s + 115952, 0);
  SetControlVisibility(s + 61216, 0);
  SetControlVisibility(s + 55480, 0);
  SetControlVisibility(s + 55848, 0);
  SetControlVisibility(s + 56216, 0);
  SetControlVisibility(s + 56584, 0);
  SetControlVisibility(s + 56952, 0);
  SetControlVisibility(s + 57320, 0);
  SetControlVisibility(s + 57688, 0);
  SetControlVisibility(s + 0x14a18, 1);
  SetControlVisibility(s + 0x18020, 1);
  for (int i = 0; i <= 32; i++)
    SetControlVisibility(s + 0x14af0 + i * 0x170, 1);
  MemberCallbackRecord cb0 = target_02202600[86];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 96972) = cb0;
  MemberCallbackRecord cb1 = target_02202600[39];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 97340) = cb1;
  SetEntryAnimation(s + 0x17a60, 0, 0);
  SetControlVisibility(s + 0x17a60, 1);
  SetControlVisibility(s + 0x178f0, 1);
  SetControlVisibility(s + 0x19cc8, 1);
  SetEntryAnimation(s + 0x17bd0, 0, 0);
  SetControlPositionAndRefresh(s + 0x18020, 0, 0);
  SetControlPositionAndRefresh(s + 0x19cc8, -22, -192);
  FillTilemapRange(target_021a0af8, 0);
  SetControlVisibility(s + 0xc84, 1);
  DrawEditorPromptBackground(s, s + 0x25c4, GetMessageString(gMessageBank, 0xe001b));
  RefreshGraphicsSelectionPreviews(s);
  RefreshGraphicsFramePreviews(s, 0);
  s[0x58] &= ~128;
}
