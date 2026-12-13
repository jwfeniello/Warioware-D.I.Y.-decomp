/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorChoiceGrid ov019_021fe0d0_usa_LoadEditorChoiceGrid
#define gMessageBank target_021a2760
#define ClampUnsigned_021e389c target_021e389c
#define GetMessageString target_0200c3cc
#define DrawEditorPromptBackground target_02038ca0
#define ShowRuleTextPage target_02203818
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define ReadRuleBits target_0202d690
#define CountActiveMicrogameObjects target_020313b4
#define GetEditorToolbarOffset target_02203634
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define ShowExamplePage target_02203ea0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define PlayMotionWithCallback target_0200ee5c
#define NNS_SndPlayerSetVolume target_0208c368
/* NAMES END */
typedef unsigned char u8;
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
/* data_021cad24 + 0xB2C is the game being edited (CurrentGame). */
extern u8 gSaveManagerHigh[], gMessageBank[];
extern MemberCallbackRecord gNoCallback;  /* the empty callback */
int ReadRuleBits(const void *bits, int start, int width), ClampUnsigned_021e389c(int, int, int),
    CountActiveMicrogameObjects(u8 *game), GetMessageString(u8 *, int),
    GetEditorToolbarOffset(MicrogameEditor *);
void SetControlVisibility(EditorControl *, int), MoveControlToControl(EditorControl *, EditorControl *),
    ShowSlidingEditorControl_022032e4(MicrogameEditor *, EditorPanel *, int reverse, int horizontal),
    ShowRuleTextPage(MicrogameEditor *), ShowExamplePage(MicrogameEditor *),
    DrawEditorPromptBackground(MicrogameEditor *, u8 *image, int text),
    ResetEditorPanelControlVisibility(MicrogameEditor *),
    MoveWidgetToAbsolutePositionAlt(EditorPanel *, int x, int y, int, int),
    PlayMotionWithCallback(EditorPanel *, int, MemberCallbackRecord), target_021fe774(MicrogameEditor *),
    NNS_SndPlayerSetVolume(u8 *sound, int volume);
}
/* EditorControl.flags bit 7 (CONTROL_BUSY, probably "disabled") as a
 * bit-field, as the retail code writes it. */
struct ByteFlags {
  unsigned char low : 7, high : 1;
};

/* Fields of the item being edited that pick the option (bit start, width). */
#define CONDITION_KIND 0, 4
#define CONDITION_ARG_4 4, 8
#define ACTION_KIND 0, 4
#define ACTION_ARG_4 4, 4
#define ACTION_ARG_8 8, 4
#define ACTION_ARG_4_WIDE 4, 8
#define ACTION_ARG_12 12, 8
/* Field reads with the bit and width given by one of the macros above.
 * The port build counts call arguments in the source text, where such a
 * call shows two; through these wrappers it is not miscounted. */
#define READ_FIELD(bits, field) ReadRuleBits(bits, field)
#define READ_SIGNED_FIELD(bits, field) ReadSignedRuleBits(bits, field)
#define OPTION_BUTTONS 10
#define OPTION_CURSOR optionButtons[10]
/* sound29E8 (probably the music) is turned to this in state 61. */
#define STATE_61_VOLUME 64

/* Opens the option grid of the set-up states 14 (EDITOR_PICK_CONDITION),
 * 27, 30 (EDITOR_PICK_ACTION), 31, 49, 60, 61 and 62. pickedOption starts
 * at 0 for a new rule or a changed action unless `refresh` is set;
 * otherwise it is read from the item being edited: the condition kind - 1
 * (state 14), condition bits 4-11 (27), the action kind - 1 (30), action
 * bits 4-7 (31), 8-11 (49), 4-11 (60, 62) or 12-19 (61); -1 becomes 0.
 * Puts the area at (96, 64). Shows the first 6, 4 or 8 option buttons by
 * state (the others get CONTROL_BUSY), puts the cursor on pickedOption and
 * slides optionPanel in. In state 31 option buttons 3 and 5 get
 * CONTROL_BUSY while at most one object is active. Slides the object info
 * panel off to the right, places the list (ShowRuleTextPage) or the
 * other panel (states 31, 49), draws the state's title prompt (message
 * 0x14005C-0x140089) on images[1], and in state 61 sets the volume of
 * sound29E8 to 64. */
extern "C" void LoadEditorChoiceGrid(MicrogameEditor *editor, int refresh) {
  if (!refresh && (editor->newRule || editor->actionChanged)) {
    editor->pickedOption = 0;
  } else {
    switch (editor->state.current) {
    case EDITOR_PICK_CONDITION:
      editor->pickedOption =
          ClampUnsigned_021e389c(
              READ_FIELD(&editor->editingRule.conditions[editor->conditionIndex], CONDITION_KIND), 0, 6) -
          1;
      break;
    case 27:
      editor->pickedOption = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.conditions[editor->conditionIndex], CONDITION_ARG_4), 0, 5);
      break;
    case EDITOR_PICK_ACTION:
      editor->pickedOption =
          ClampUnsigned_021e389c(
              READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_KIND), 0, 7) -
          1;
      break;
    case 31:
      editor->pickedOption = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_ARG_4), 0, 5);
      break;
    case 49:
      editor->pickedOption = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_ARG_8), 0, 3);
      break;
    case 60:
      editor->pickedOption = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_ARG_4_WIDE), 0, 7);
      break;
    case 61:
      editor->pickedOption = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_ARG_12), 0, 7);
      break;
    case 62:
      editor->pickedOption = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_ARG_4_WIDE), 0, 3);
      break;
    }
    if (editor->pickedOption == -1)
      editor->pickedOption = 0;
  }
  editor->areaLeft = 96;
  editor->areaTop = 64;
  int count = 0;
  switch (editor->state.current) {
  case EDITOR_PICK_CONDITION:
    count = 6;
    break;
  case 27:
    count = 6;
    break;
  case EDITOR_PICK_ACTION:
    count = 6;
    break;
  case 31:
    count = 6;
    break;
  case 49:
    count = 4;
    break;
  case 60:
    count = 8;
    break;
  case 61:
    count = 8;
    break;
  case 62:
    count = 4;
    break;
  }
  for (int i = 0; i < OPTION_BUTTONS; i++) {
    EditorControl *button = &editor->optionButtons[i];
    ((ByteFlags *)&button->flags)->high = i >= count;
    SetControlVisibility(button, i < count);
  }
  MoveControlToControl(&editor->OPTION_CURSOR, &editor->optionButtons[editor->pickedOption]);
  ShowSlidingEditorControl_022032e4(editor, &editor->optionPanel, refresh, 1);
  if (editor->state.current == 31) {
    unsigned char disabled =
        CountActiveMicrogameObjects(*(u8 **)(gSaveManagerHigh + 0xb2c)) <= 1;
    ((ByteFlags *)&editor->optionButtons[3].flags)->high = disabled;
    ((ByteFlags *)&editor->optionButtons[5].flags)->high = disabled;
  }
  MoveWidgetToAbsolutePositionAlt(&editor->objectInfoPanel, 256, GetEditorToolbarOffset(editor), 8, 4);
  PlayMotionWithCallback(&editor->objectInfoPanel, 0, gNoCallback);
  switch (editor->state.current) {
  case EDITOR_PICK_CONDITION:
  case 27:
  case EDITOR_PICK_ACTION:
  case 60:
  case 61:
  case 62:
    ShowRuleTextPage(editor);
    break;
  case 31:
  case 49:
    ShowExamplePage(editor);
    break;
  }
  switch (editor->state.current) {
  case EDITOR_PICK_CONDITION:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140089));
    break;
  case 27:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140081));
    break;
  case EDITOR_PICK_ACTION:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140078));
    break;
  case 31:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140070));
    break;
  case 49:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140074));
    break;
  case 60:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140075));
    break;
  case 61:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140076));
    break;
  case 62:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x14005C));
    break;
  }
  ResetEditorPanelControlVisibility(editor);
  target_021fe774(editor);
  if (editor->state.current == 61)
    NNS_SndPlayerSetVolume(editor->sound29E8, STATE_61_VOLUME);
}
