/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdLoadGuide main_0204b3d4_usa_DispatchSceneSlotCommand
#define gScriptGuideFiles target_020ba054
#define gTypeInfoCGTGEditor target_020c27f8
#define ReadScriptU8 target_0204c6d4
#define DynamicCast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCGTSEditor target_020c27c8
#define SetRomDirectory target_0200136c
#define LoadRecordBackground target_021f593c
#define LoadRecordAnimationFrames target_021f5a00
#define LoadSoundPatternPreview target_021ebe4c
#define LoadRecordFrame target_021f5b10
#define gScriptCommand target_021cc998
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
extern u8 target_020c28cc[], gTypeInfoCGTGEditor[], gTypeInfoCGTSEditor[];
extern int gScriptGuideFiles[];
void SetRomDirectory(u8 *), LoadRecordBackground(u8 *, int),
    LoadRecordAnimationFrames(u8 *, int, int, int), LoadSoundPatternPreview(u8 *, int),
    LoadRecordFrame(u8 *, int, int, int, int);
}

extern "C" int ScriptCmdLoadGuide(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 slot = 0, mode = 0, first = 0, second = 0;
  ReadScriptU8(script, &slot, command + 4);
  ReadScriptU8(script, &mode, command + 12);
  ReadScriptU8(script, &first, command + 20);
  ReadScriptU8(script, &second, command + 28);
  if (slot >= 3)
    return 1;
  if (mode >= 4)
    return 1;
  SetRomDirectory(target_020c28cc);
  switch (mode) {
  case 0: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCGTGEditor, -1);
    if (object)
      LoadRecordBackground(object, gScriptGuideFiles[slot]);
    break;
  }
  case 1: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCGTGEditor, -1);
    if (object)
      LoadRecordAnimationFrames(object, gScriptGuideFiles[slot], first, second);
    break;
  }
  case 2: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCGTSEditor, -1);
    if (object)
      LoadSoundPatternPreview(object, gScriptGuideFiles[slot]);
    break;
  }
  case 3: {
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, gTypeInfoCDisplayObject, gTypeInfoCGTGEditor, -1);
    if (object)
      LoadRecordFrame(object, gScriptGuideFiles[slot], first, second, 0);
    break;
  }
  }
  return 0;
}
