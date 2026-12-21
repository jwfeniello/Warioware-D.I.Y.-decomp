typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void ShowButtonStateAndPlaySound(GraphicsEditor *, GraphicsWidget *, u8, s32, s32);
void ShowTimedButtonHint(GraphicsEditor *, GraphicsWidget *, s32, s32);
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
    ShowButtonStateAndPlaySound(editor, button, 0, 1, -1);
  }
  else
  {
    ShowButtonStateAndPlaySound(editor, button, 1, 1, 0);
  }
  DrawGraphicsEditorBrushPanel_021f33b0(editor);
  ShowTimedButtonHint(editor, button, (s32) editor->brushPanelShown, 0);
}
