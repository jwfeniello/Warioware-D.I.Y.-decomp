/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorPanelInputDisabled ov019_021e31d0_usa_SetEditorPanelInputDisabled
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* EditorPanel.flags as bit fields: bit 7 is CONTROL_BUSY. The store is a
 * bit-field write (read, merge, write back). */
struct Flags {
  u8 rest : 7, busy : 1;
};
#define PANEL_BUSY(panel) (((Flags *)&(panel).flags)->busy)

/* Sets or clears CONTROL_BUSY on fifteen of the editor's panels at once,
 * probably to block their input during a transition. */
extern "C" void SetEditorPanelInputDisabled(MicrogameEditor *editor,
                                            bool value) {
  PANEL_BUSY(editor->panel29F0) = value;
  PANEL_BUSY(editor->topBar) = value;
  PANEL_BUSY(editor->firstTabPanel) = value;
  PANEL_BUSY(editor->objectPanel) = value;
  PANEL_BUSY(editor->rulePanel) = value;
  PANEL_BUSY(editor->ruleItemPanel) = value;
  PANEL_BUSY(editor->artPanel) = value;
  PANEL_BUSY(editor->artPlaybackPanel) = value;
  PANEL_BUSY(editor->positionPanel) = value;
  PANEL_BUSY(editor->areaPanel) = value;
  PANEL_BUSY(editor->confirmPanel) = value;
  PANEL_BUSY(editor->optionPanel) = value;
  PANEL_BUSY(editor->rowPanel) = value;
  PANEL_BUSY(editor->panel55E8) = value;
  PANEL_BUSY(editor->listPanelA) = value;
}
