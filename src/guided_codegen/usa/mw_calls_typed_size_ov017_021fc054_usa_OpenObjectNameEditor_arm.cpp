/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenObjectNameEditor ov017_021fc054_usa_OpenObjectNameEditor
#define SetScrollValueBottom_021fb984 target_021fb984
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define GetObjectNameString target_02031018
#define ResetTextEditorState target_0203b330
#define EnableButtonAndRefresh target_0200e47c
#define OpenTextInputEditorAlt target_0203b390
#define ShowGraphicsFrameEditorPanel_021fd698 target_021fd698
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2c68, target_021a2c64, target_021a2ba0;
extern u8 target_021cad24[];
extern MemberCallbackRecord target_02205524[];
u8 *GetObjectNameString(u8 *, int, int);
void ResetTextEditorState(u8 *), SetScrollValueBottom_021fb984(u8 *, int), CloseControlIfOpen(u8 *),
    SetAnimationActive(u8 *, int), EnableButtonAndRefresh(u8 *),
    OpenTextInputEditorAlt(u8 *, u8 *), ShowGraphicsFrameEditorPanel_021fd698(u8 *, int);
}

extern "C" void OpenObjectNameEditor(u8 *s) {
  s[0x58] &= ~128;
  ResetTextEditorState(s + 0xfbd8);
  if (target_021a2c68 == 1) {
    SetScrollValueBottom_021fb984(s + 0xfbd8, 2);
    CloseControlIfOpen(s + 0x1a808);
    SetAnimationActive(s + 0x1a808, 1);
    CloseControlIfOpen(s + 0x1a978);
    SetAnimationActive(s + 0x1a978, 1);
  } else {
    SetScrollValueBottom_021fb984(s + 0xfbd8, 4);
    EnableButtonAndRefresh(s + 0x1a978);
  }
  OpenTextInputEditorAlt(s + 0xfbd8,
                  GetObjectNameString(*(u8 **)(target_021cad24 + 0xb2c),
                                  target_021a2c64, target_021a2ba0));
  *(int *)(s + 0xfbe4) = 0;
  MemberCallbackRecord cb0 = target_02205524[37];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 111112) = cb0;
  MemberCallbackRecord cb1 = target_02205524[36];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 111120) = cb1;
  ShowGraphicsFrameEditorPanel_021fd698(s, 0);
}
