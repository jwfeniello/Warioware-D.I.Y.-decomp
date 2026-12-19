/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdLoadGuide main_0204b3d4_usa_DispatchSceneSlotCommand
#define gScriptGuideFiles target_020ba054
#define ReadScriptU8 target_0204c6d4
#define gTypeInfoCGTGEditor target_020c27f8
#define ScriptCmdLoadGuide_data_020c28cc target_020c28cc
#define SetRomDirectory target_0200136c
#define LoadRecordBackground target_021f593c
#define LoadRecordAnimationFrames target_021f5a00
#define LoadRecordFrame target_021f5b10
#define LoadSoundPatternPreview target_021ebe4c
#define gScriptCommand target_021cc998
#define gTypeInfoCGTSEditor target_020c27c8
/* NAMES END */
#include "wwdiy/graphics_editor.h"
#include "wwdiy/music_editor.h"
#include "wwdiy/script_commands.h"

#define GUIDE_GAMES 3
enum GuidePart {
  GUIDE_BACKGROUND = 0,
  GUIDE_ANIMATION = 1,
  GUIDE_MUSIC = 2,
  GUIDE_FRAME = 3,
  GUIDE_PARTS = 4
};
extern "C" {
extern const char ScriptCmdLoadGuide_data_020c28cc[]; /* "", the root directory */
extern int gScriptGuideFiles[GUIDE_GAMES]; /* "G/TS/TS00.GP" to "TS02.GP" */
void SetRomDirectory(const char *directory);
/* Each takes the editor and the game's file. */
void LoadRecordBackground(GraphicsEditor *, int file);
void LoadRecordAnimationFrames(GraphicsEditor *, int file, int object, int animation);
void LoadRecordFrame(GraphicsEditor *, int file, int object, int animation, int frame);
void LoadSoundPatternPreview(NoteEditor *, int file);
}

/* SCRIPT_OP_LOAD_GUIDE: loads a part of one of the three example games
 * (gScriptGuideFiles) as the guide the player copies. Operands: game; what: 0 its
 * background, 1 an animation, 2 its music, 3 one frame; two numbers that say
 * which object and animation. ScriptCmdShowGuide shows it. */
extern "C" int ScriptCmdLoadGuide(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 game = 0, part = 0, object = 0, animation = 0;
  ReadScriptU8(proc, &game, SCRIPT_OPERAND(command, 0));
  ReadScriptU8(proc, &part, SCRIPT_OPERAND(command, 1));
  ReadScriptU8(proc, &object, SCRIPT_OPERAND(command, 2));
  ReadScriptU8(proc, &animation, SCRIPT_OPERAND(command, 3));
  if (game >= GUIDE_GAMES)
    return 1;
  if (part >= GUIDE_PARTS)
    return 1;
  SetRomDirectory(ScriptCmdLoadGuide_data_020c28cc);
  switch (part) {
  case GUIDE_BACKGROUND: {
    SCENE_AS(GraphicsEditor, editor, proc, gTypeInfoCGTGEditor);
    if (editor)
      LoadRecordBackground(editor, gScriptGuideFiles[game]);
    break;
  }
  case GUIDE_ANIMATION: {
    SCENE_AS(GraphicsEditor, editor, proc, gTypeInfoCGTGEditor);
    if (editor)
      LoadRecordAnimationFrames(editor, gScriptGuideFiles[game], object, animation);
    break;
  }
  case GUIDE_MUSIC: {
    SCENE_AS(NoteEditor, editor, proc, gTypeInfoCGTSEditor);
    if (editor)
      LoadSoundPatternPreview(editor, gScriptGuideFiles[game]);
    break;
  }
  case GUIDE_FRAME: {
    SCENE_AS(GraphicsEditor, editor, proc, gTypeInfoCGTGEditor);
    if (editor)
      LoadRecordFrame(editor, gScriptGuideFiles[game], object, animation, 0);
    break;
  }
  }
  return 0;
}
