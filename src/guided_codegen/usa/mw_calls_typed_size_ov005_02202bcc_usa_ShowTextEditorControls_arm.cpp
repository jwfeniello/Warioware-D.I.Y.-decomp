/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTextEditorControls ov005_02202bcc_usa_ShowTextEditorControls
#define SetControlVisibility target_0200ea20
#define EnableButtonAndRefresh target_0200e47c
#define SetTransferSlotEnabled target_0220185c
#define ResetTextEditorState target_0203b330
#define SetTextEditorModeClamped target_0203b2b8
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define SetScrollValueBottom_021e3bd0 target_021e3bd0
#define SetScrollValueTop target_021e3bb0
#define OpenTextInputEditor target_0203b350
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
void ResetTextEditorState(u8 *), SetTextEditorModeClamped(u8 *, int),
    SetControlVisibility(u8 *, int), EnableButtonAndRefresh(u8 *), CloseControlIfOpen(u8 *),
    SetTransferSlotEnabled(u8 *, int, int, int), SetAnimationActive(u8 *, int),
    SetScrollValueBottom_021e3bd0(u8 *, int), SetScrollValueTop(u8 *, int),
    OpenTextInputEditor(u8 *, u8 *);
}

extern "C" void ShowTextEditorControls(
    u8 *s, u8 *text, MemberCallbackRecord first, MemberCallbackRecord second,
    u8 show, u8 hide) {
  ResetTextEditorState((*(u8 **)(s + 0x22bd8)));
  SetTextEditorModeClamped((*(u8 **)(s + 0x22bd8)), 0);
  SetControlVisibility((*(u8 **)(s + 0x22bd8)), 1);
  *(MemberCallbackRecord *)((*(u8 **)(s + 0x22bd8)) + 0xb630) = first;
  *(MemberCallbackRecord *)((*(u8 **)(s + 0x22bd8)) + 0xb638) = second;
  if (show) {
    EnableButtonAndRefresh((*(u8 **)(s + 0x22bd8)) + 0xac30);
    SetTransferSlotEnabled(s, 2, 1, 1);
  }
  if (hide) {
    CloseControlIfOpen((*(u8 **)(s + 0x22bd8)) + 0xac30);
    SetTransferSlotEnabled(s, 2, 0, 1);
  }
  EnableButtonAndRefresh((*(u8 **)(s + 0x22bd8)) + 0xada0);
  SetAnimationActive((*(u8 **)(s + 0x22bd8)) + 0xada0, 1);
  SetScrollValueBottom_021e3bd0((*(u8 **)(s + 0x22bd8)), 170);
  SetScrollValueTop((*(u8 **)(s + 0x22bd8)), 170);
  OpenTextInputEditor((*(u8 **)(s + 0x22bd8)), text);
  SetControlVisibility(s + 0x6bec, 1);
}
