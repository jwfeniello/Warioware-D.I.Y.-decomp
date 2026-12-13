/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideControlAndSetEntryAnimation_021eecfc ov017_021eecfc_usa_ghidra
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* 64 bytes per tool (as target_022007e8 in ApplyGraphicsEditorToolMode,
 * whose +8 this is): the short at the start of each entry is the sprite
 * animation of the tool's icon. */
#define TOOL_ENTRY_SIZE 0x40
extern u8 target_022007f0[];
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();

/* Hides the given widget and shows the current tool's icon on
 * toolPanel[0]. Probably the end callback of the tool change animation. */
void HideControlAndSetEntryAnimation_021eecfc(GraphicsEditor *editor, GraphicsWidget *widget)
{
  SetControlVisibility(widget, 0);
  SetSpriteAnimationIndex(editor->toolPanel[0].image,
                          *(short *)(target_022007f0 + editor->toolGroup.selected * TOOL_ENTRY_SIZE));
}
