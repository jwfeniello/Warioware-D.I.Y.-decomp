/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdShowGuide main_0204b69c_usa_SetSceneOption
#define ReadScriptBoolean target_0204c52c
#define SetUseLoadedGraphicsRecord target_021f5bf0
#define SetSoundPanelVisible target_021ebf10
#define gScriptCommand target_021cc998
#define gTypeInfoCGTGEditor target_020c27f8
#define gTypeInfoCGTSEditor target_020c27c8
/* NAMES END */
#include "wwdiy/graphics_editor.h"
#include "wwdiy/music_editor.h"
#include "wwdiy/script_commands.h"

extern "C" {
void SetUseLoadedGraphicsRecord(GraphicsEditor *, int show); /* the guide in front of the drawing */
void SetSoundPanelVisible(NoteEditor *, int visible);
}

/* SCRIPT_OP_SHOW_GUIDE: shows or hides the guide that ScriptCmdLoadGuide loaded, in
 * the graphics editor under the drawing or under the piece being edited, in the
 * music editor under the notes. Operands: [show], [drawing], [piece]. */
extern "C" int ScriptCmdShowGuide(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 show = 0;
  u8 drawing = 0;
  u8 piece = 0;
  ReadScriptBoolean(proc, &show, SCRIPT_OPERAND(command, 0));
  ReadScriptBoolean(proc, &drawing, SCRIPT_OPERAND(command, 1));
  ReadScriptBoolean(proc, &piece, SCRIPT_OPERAND(command, 2));
  SCENE_AS(GraphicsEditor, graphics, proc, gTypeInfoCGTGEditor);
  if (graphics) {
    if (drawing)
      graphics->guideShown = show;
    else if (piece)
      graphics->subEditGuideShown = show;
    else
      SetUseLoadedGraphicsRecord(graphics, show);
    return 1;
  }
  SCENE_AS(NoteEditor, notes, proc, gTypeInfoCGTSEditor);
  if (!notes)
    return 1;
  SetSoundPanelVisible(notes, show);
  return 1;
}
