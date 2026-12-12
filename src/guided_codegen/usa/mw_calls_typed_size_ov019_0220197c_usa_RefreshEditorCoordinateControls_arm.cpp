/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorTimeCondition ov019_0220197c_usa_RefreshEditorCoordinateControls
#define ClampUnsigned_021e389c target_021e389c
#define SeekControlAnimationToEnd target_0200e360
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define ReadRuleBits target_0202d690
#define ReadSignedRuleBits target_0202d6f8
#define GetMessageString target_0200c3cc
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define RefreshEditorRangeControls target_021fb614
#define ShowRuleTextPage target_02203818
#define DrawEditorPromptBackground target_02038ca0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define LoadEditorFrameTilemap target_021f80b0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
/* data_021cad24 + 0xB2C is the game being edited (CurrentGame). */
extern u8 gSaveManagerHigh[], gMessageBank[];
int ReadRuleBits(const void *bits, int start, int width), ClampUnsigned_021e389c(int, int, int),
    ReadSignedRuleBits(const void *bits, int start, int width), GetMessageString(u8 *, int);
void ShowSlidingEditorControl_022032e4(MicrogameEditor *, EditorPanel *, int reverse, int horizontal),
    RefreshEditorRangeControls(MicrogameEditor *), ShowRuleTextPage(MicrogameEditor *),
    DrawEditorPromptBackground(MicrogameEditor *, u8 *image, int text),
    ResetEditorPanelControlVisibility(MicrogameEditor *), LoadEditorFrameTilemap(MicrogameEditor *),
    SeekControlAnimationToEnd(EditorPanel *);
/* Probably IsRuleItemLocked (renames file): 1 when the item may not be
 * edited. Declared unsigned char here, as the retail code reads it. */
unsigned char target_02206510(MicrogameEditor *, int object, int rule, int item);
}

#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
#define CONDITION(editor) (&(editor)->editingRule.conditions[(editor)->conditionIndex])
/* Fields of the time condition (bit start, width). */
#define TIME_MODE 4, 8     /* 0 at one time, 1 between two times */
#define TIME_START 12, 8   /* signed */
#define TIME_END 20, 8     /* signed */
/* Field reads with the bit and width given by one of the macros above.
 * The port build counts call arguments in the source text, where such a
 * call shows two; through these wrappers it is not miscounted. */
#define READ_FIELD(bits, field) ReadRuleBits(bits, field)
#define READ_SIGNED_FIELD(bits, field) ReadSignedRuleBits(bits, field)
/* The timeline is 32 time units long, 64 in a long game. */
#define TIME_UNITS_PER_LENGTH 32
/* Title prompts 0x140085 (one time) and 0x140086 (a range). */
#define TIME_TITLES 0x140085

/* Opens the time set-up of a time condition. areaLeft and areaRight are
 * the start and end times: 0 and 1 for a new rule or changed action
 * (unless `refresh` is set), otherwise condition bits 12-19 and 20-27,
 * capped at the timeline length (32, or 64 for a long game). Slides in
 * timePanel (one time, condition bits 4-11 = 0) or timeRangePanel (a range),
 * refreshes the timeline counters, finishes the counter panels'
 * animations, places the list and draws the title prompt on images[1].
 * The three timeline cursors (timeControls[4], timeRangeControls[4], [5])
 * get CONTROL_BUSY when the item is locked. */
extern "C" void OpenEditorTimeCondition(MicrogameEditor *editor, int refresh) {
  if (!refresh) {
    if (editor->newRule || editor->actionChanged) {
      editor->areaLeft = 0;
      editor->areaRight = 1;
    } else {
      editor->areaLeft =
          READ_SIGNED_FIELD(CONDITION(editor), TIME_START);
      editor->areaRight =
          READ_SIGNED_FIELD(CONDITION(editor), TIME_END);
    }
  } else {
    editor->areaLeft =
        READ_SIGNED_FIELD(CONDITION(editor), TIME_START);
    editor->areaRight =
        READ_SIGNED_FIELD(CONDITION(editor), TIME_END);
  }
  short limit = (EDITED_GAME[GAME_LENGTH_SETTING] == 1 ? 2 : 1) * TIME_UNITS_PER_LENGTH;
  if (editor->areaLeft > limit)
    editor->areaLeft = limit;
  if (editor->areaRight > limit)
    editor->areaRight = limit;
  ShowSlidingEditorControl_022032e4(
      editor,
      ClampUnsigned_021e389c(
          READ_FIELD(CONDITION(editor), TIME_MODE), 0,
          1) == 0
          ? &editor->timePanel
          : &editor->timeRangePanel,
      refresh, 1);
  RefreshEditorRangeControls(editor);
  SeekControlAnimationToEnd(&editor->rangeStartCounter);
  SeekControlAnimationToEnd(&editor->rangeEndCounter);
  ShowRuleTextPage(editor);
  DrawEditorPromptBackground(
      editor, editor->images[1],
      GetMessageString(
          gMessageBank,
          TIME_TITLES + ClampUnsigned_021e389c(
                         READ_FIELD(
                             CONDITION(editor), TIME_MODE),
                         0, 1)));
  ResetEditorPanelControlVisibility(editor);
  LoadEditorFrameTilemap(editor);
  {
    int locked = target_02206510(editor, editor->object,
                                 editor->rule, editor->item);
    editor->timeControls[4].flags = (editor->timeControls[4].flags & ~CONTROL_BUSY) | ((locked & 1) << 7);
  }
  {
    int locked = target_02206510(editor, editor->object,
                                 editor->rule, editor->item);
    editor->timeRangeControls[4].flags = (editor->timeRangeControls[4].flags & ~CONTROL_BUSY) | ((locked & 1) << 7);
  }
  {
    int locked = target_02206510(editor, editor->object,
                                 editor->rule, editor->item);
    editor->timeRangeControls[5].flags = (editor->timeRangeControls[5].flags & ~CONTROL_BUSY) | ((locked & 1) << 7);
  }
}
