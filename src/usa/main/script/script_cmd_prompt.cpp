#include "wwdiy/music_editor.h"
#include "wwdiy/script_commands.h"

extern "C" {
extern u8 gMessageBank[];
void LoadUpperScoreBackground(NoteEditor *), OpenScriptTextWindow(NoteEditor *, int show),
    SetSoundEditorPanelFlags_021e6f48(NoteEditor *, int), ConfigureScoreWindow(NoteEditor *);
const char *GetMessageString(u8 *banks, int message);
/* (scene, tilemap, text, first character, margins and the area in tiles) */
void SizePromptToText(SceneBase *, void *tiles, const char *text, int firstTile, int, int, int, int);
void ShowPromptSingleA(SceneBase *, SceneCallback onClose, SceneCallback onOpen);
extern SceneCallback gNoCallback;
void ScriptCmdWaitPrompt(EventProc *);
}

/* SCRIPT_OP_PROMPT: shows a message in a window with one button and waits until
 * the player closes it. The music editors take their own panels away meanwhile,
 * the window needs the place. Operand: the message. */
extern "C" int ScriptCmdPrompt(EventProc *proc) {
  if (!proc->waiting) {
    proc->waiting = 1;
    int message = 0;
    ReadScriptS32(proc, &message, gScriptOperands);
    {
      SCENE_AS(NoteEditor, notes, proc, gTypeInfoCGTSEditor);
      if (notes) {
        LoadUpperScoreBackground(notes);
        OpenScriptTextWindow(notes, 0);
        SetSoundEditorPanelFlags_021e6f48(notes, 1);
      }
    }
    {
      SCENE_AS(ArrangementScene, record, proc, gTypeInfoCRTEditor);
      if (record)
        record->flags22458[0] = 0;
    }
    {
      SCENE_AS(SceneBase, scene, proc, gTypeInfoIMenuBase);
      if (scene) {
        const char *text = GetMessageString(gMessageBank, message);
        SizePromptToText(scene, (void *)proc->promptTiles, text,
                        SCRIPT_PROMPT_TILE(proc), 1, 11, 12, 20);
        ShowPromptSingleA(scene, gNoCallback, gNoCallback);
      }
    }
  }
  ScriptCmdWaitPrompt(proc);
  if (!proc->waiting) {
    {
      SCENE_AS(NoteEditor, notes, proc, gTypeInfoCGTSEditor);
      if (notes) {
        ConfigureScoreWindow(notes);
        LoadUpperScoreBackground(notes);
        OpenScriptTextWindow(notes, 1);
      }
    }
    {
      SCENE_AS(ArrangementScene, record, proc, gTypeInfoCRTEditor);
      if (record)
        record->flags22458[0] = 1;
    }
  }
  return 0;
}
