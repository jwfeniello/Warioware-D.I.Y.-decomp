/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleBrushPanelButton ov017_021ea090_usa_ast
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void ActivateButtonAndPlaySound(GraphicsEditor *, GraphicsWidget *, u8, s32, s32);
void AnimatePromptTextFromTable(GraphicsEditor *, GraphicsWidget *, s32, s32);
void DrawGraphicsEditorBrushPanel_021f33b0(GraphicsEditor *);

/* Press handler of the brush panel button: flips brushPanelSetting and
 * makes brushPanelShown follow it, animates the button (last argument -1
 * when the panel is now shown), redraws the panel and shows the prompt for
 * the new state. */
void ToggleBrushPanelButton(GraphicsEditor *editor, GraphicsWidget *button)
{
  u8 setting;
  setting = editor->brushPanelSetting;
  editor->brushPanelShown = setting;
  editor->brushPanelSetting = (editor->brushPanelShown = (setting == 0));
  if (editor->brushPanelShown != 0)
  {
    ActivateButtonAndPlaySound(editor, button, 0, 1, -1);
  }
  else
  {
    ActivateButtonAndPlaySound(editor, button, 1, 1, 0);
  }
  DrawGraphicsEditorBrushPanel_021f33b0(editor);
  AnimatePromptTextFromTable(editor, button, (s32) editor->brushPanelShown, 0);
}
