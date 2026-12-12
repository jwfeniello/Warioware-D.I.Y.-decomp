/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearGlobalFlagD3AndCall ov005_022017cc_usa_mode_action
#define HideTransferPromptControls target_020387d4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;

extern u8 target_0219f010[];
extern void HideTransferPromptControls();

void ClearGlobalFlagD3AndCall(undefined * slot_0)

{

  
  (*(u8 *)(target_0219f010+0xd3)) = 0;
  HideTransferPromptControls(slot_0);
  return;
}
