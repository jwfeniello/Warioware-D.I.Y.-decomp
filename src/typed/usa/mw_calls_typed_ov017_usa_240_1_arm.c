/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreFrameEditorPanel_021fd548 ov017_021fd548_usa_typed
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define SetModeIfChanged target_020176c4
#define ShowFramePromptText_021fdbf4 target_021fdbf4
#define LoadGraphicsHelpScreen_Restore target_021fe24c
#define SetFrameEditorAnimation target_021fefd0
#define SetFrameEditorPanelCallback target_021ff044
#define UpdateAnimationCostDisplay target_021ff0c4
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/graphics_editor.h"

extern signed char * GetMessageString();
extern void SetControlVisibility();
extern void SetModeIfChanged();
extern void ShowFramePromptText_021fdbf4();
extern void LoadGraphicsHelpScreen_Restore();
extern void SetFrameEditorAnimation();
extern void SetFrameEditorPanelCallback();
extern void UpdateAnimationCostDisplay();

/* Address of the message bank (gMessageBank, 021a2760), used here as a
 * plain number: the retail code loads it without a relocation. */
#define MESSAGE_BANK_ADDRESS 0x21A2760u

/* Restores the frame editor panel of the object screen: shows prompt
 * 0x100010 and the help screen, places sourceNameList and the frame panel,
 * refreshes the tile counter, shows nameEditor, sourceNameList, the frame
 * panel and costList, hides the other panels and sets help message
 * 0x110006. */
void RestoreFrameEditorPanel_021fd548(GraphicsObjectMenu *menu)
{
  char *message;

  ShowFramePromptText_021fdbf4(menu);
  LoadGraphicsHelpScreen_Restore(menu);
  SetFrameEditorAnimation(menu, 1, 0);
  SetFrameEditorPanelCallback(menu, 0, 1, 0);
  UpdateAnimationCostDisplay(menu, 0, 1, 0, 0);
  SetControlVisibility(&menu->nameEditor, 1);
  SetControlVisibility(&menu->menuList, 0);
  SetControlVisibility(&menu->animationList, 0);
  SetControlVisibility(&menu->objectList, 0);
  SetControlVisibility(&menu->resizePanel, 0);
  SetControlVisibility(&menu->sizePickerList, 0);
  SetControlVisibility(&menu->sourceNameList, 1);
  SetControlVisibility(&menu->framePanel, 1);
  SetControlVisibility(&menu->costList, 1);
  SetControlVisibility(&menu->digitList, 0);
  SetControlVisibility(&menu->previewList, 0);
  SetControlVisibility(&menu->listC3B8, 0);
  SetControlVisibility(&menu->sizeIconList, 0);
  message = GetMessageString(MESSAGE_BANK_ADDRESS, 0x110006);
  SetModeIfChanged(menu->helpText, message);
}
