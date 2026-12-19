/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdChoice main_0204cac4_usa_ShowScriptChoice
#define gNoCallback target_020bfc00
#define gScriptChoiceCallbacks target_020c2294
#define gTutorialScript target_021cc990
#define gMessageBank target_021a2760
#define LoadUpperScoreBackground target_021ea640
#define OpenScriptTextWindow target_021ebde8
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ReadScriptU8 target_0204c6d4
#define JumpToScriptLabel target_02034f04
#define ScriptCmdChoice_data_020c22b4 target_020c22b4
#define ScriptCmdChoice_data_020c22a4 target_020c22a4
#define ConfigureScoreWindow target_021ea214
#define ShowPromptChoice2 target_02038290
#define ShowPromptChoice3 target_02038340
#define gTypeInfoCGTSEditor target_020c27c8
#define gTypeInfoCRTEditor target_020c2840
#define gTypeInfoIMenuBase target_020c165c
#define gScriptCommand target_021cc998
#define ReadScriptS32 target_0204ce94
/* NAMES END */
#include "wwdiy/music_editor.h"
#include "wwdiy/script_commands.h"

extern "C" {
extern u8 gMessageBank[];
extern SceneCallback gNoCallback;
/* Pairs of ChooseScriptButton0-2; [2] and [4] are linked as symbols of their
 * own. */
extern SceneCallback gScriptChoiceCallbacks[], ScriptCmdChoice_data_020c22b4, ScriptCmdChoice_data_020c22a4;
#define CHOOSE_FIRST_OF_2 ScriptCmdChoice_data_020c22b4
#define CHOOSE_SECOND_OF_2 gScriptChoiceCallbacks[1]
#define CHOOSE_FIRST_OF_3 ScriptCmdChoice_data_020c22a4
#define CHOOSE_SECOND_OF_3 gScriptChoiceCallbacks[3]
#define CHOOSE_THIRD_OF_3 gScriptChoiceCallbacks[0]
void LoadUpperScoreBackground(NoteEditor *), OpenScriptTextWindow(NoteEditor *, int show),
    SetSoundEditorPanelFlags_021e6f48(NoteEditor *, int), ConfigureScoreWindow(NoteEditor *);
const char *GetMessageString(u8 *banks, int message);
/* (scene, tilemap, text, first character, margins and the area in tiles) */
void SizePromptToText(SceneBase *, void *tiles, const char *text, int firstTile, int, int, int, int);
/* (scene, control, the buttons' callbacks, onOpen, confirmFirst, confirmOther) */
void ShowPromptChoice2(SceneBase *, void *, SceneCallback, SceneCallback, SceneCallback,
                       SceneCallback, SceneCallback);
void ShowPromptChoice3(SceneBase *, void *, SceneCallback, SceneCallback, SceneCallback,
                       SceneCallback, SceneCallback, SceneCallback);
}

/* SCRIPT_OP_CHOICE_2 and SCRIPT_OP_CHOICE_3: asks a question in a window with two
 * or three buttons, waits for the answer and jumps to the label of the button. The
 * buttons' callbacks (ChooseScriptButton0-2) put the answer into script variable
 * 0. The music editors take their own panels away meanwhile. Operands: message, a
 * label for each button. */
extern "C" int ScriptCmdChoice(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  if (!proc->waiting) {
    proc->waiting = 1;
    int message = 0;
    ReadScriptS32(proc, &message, SCRIPT_OPERAND(command, 0));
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
        scene->receiver = proc;
        switch (SCRIPT_OPERATION(command)) {
        case SCRIPT_OP_CHOICE_2: {
          const char *text = GetMessageString(gMessageBank, message);
          SizePromptToText(scene, (void *)proc->promptTiles, text,
                          SCRIPT_PROMPT_TILE(proc), 1, 11, 12, 20);
          ShowPromptChoice2(scene, 0, CHOOSE_FIRST_OF_2, CHOOSE_SECOND_OF_2,
                          gNoCallback, gNoCallback, gNoCallback);
          break;
        }
        case SCRIPT_OP_CHOICE_3: {
          const char *text = GetMessageString(gMessageBank, message);
          SizePromptToText(scene, (void *)proc->promptTiles, text,
                          SCRIPT_PROMPT_TILE(proc), 1, 11, 12, 40);
          ShowPromptChoice3(scene, 0, CHOOSE_FIRST_OF_3, CHOOSE_SECOND_OF_3,
                          CHOOSE_THIRD_OF_3, gNoCallback, gNoCallback,
                          gNoCallback);
          break;
        }
        }
      }
    }
  }
  MenuList *prompt = (MenuList *)proc->promptList;
  if (prompt && MENU_CONTROL_BITS(prompt)->visible) {
    SCENE_AS(SceneBase, scene, proc, gTypeInfoIMenuBase);
    if (scene)
      scene->receiver = proc->list.parent;
    proc->list.flags21 &= ~LIST_TAKES_TOUCH;
    return 0;
  }
  u8 first = 0, second = 0, third = 0;
  ReadScriptU8(proc, &first, SCRIPT_OPERAND(command, 1));
  ReadScriptU8(proc, &second, SCRIPT_OPERAND(command, 2));
  ReadScriptU8(proc, &third, SCRIPT_OPERAND(command, 3));
  switch (gTutorialScript.variables[0].data.word) {
  case 0:
    JumpToScriptLabel(&gTutorialScript, first, 0);
    break;
  case 1:
    JumpToScriptLabel(&gTutorialScript, second, 0);
    break;
  case 2:
    JumpToScriptLabel(&gTutorialScript, third, 0);
    break;
  }
  {
    SCENE_AS(NoteEditor, notes, proc, gTypeInfoCGTSEditor);
    if (notes) {
      ConfigureScoreWindow(notes);
      LoadUpperScoreBackground(notes);
      OpenScriptTextWindow(notes, 1);
      SetSoundEditorPanelFlags_021e6f48(notes, 0);
    }
  }
  {
    SCENE_AS(ArrangementScene, record, proc, gTypeInfoCRTEditor);
    if (record)
      record->flags22458[0] = 1;
  }
  proc->waiting = 0;
  return 0;
}
