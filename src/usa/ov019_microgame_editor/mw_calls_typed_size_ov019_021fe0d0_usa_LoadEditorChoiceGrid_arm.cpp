/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorChoiceGrid ov019_021fe0d0_usa_LoadEditorChoiceGrid
#define gMessageBank target_021a2760
#define ClampUnsigned_021e389c target_021e389c
#define GetMessageString target_0200c3cc
#define DrawPromptTextLayer target_02038ca0
#define ShowRuleTextPage target_02203818
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define ReadRuleBits target_0202d690
#define CountActiveMicrogameObjects target_020313b4
#define GetEditorToolbarOffset target_02203634
#define SetControlVisibility target_0200ea20
#define PlaceDisplayObjectAt target_0200ef78
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define ShowExamplePage target_02203ea0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define MoveDisplayObjectTo target_0200f084
#define PlayMotionWithCallback target_0200ee5c
#define RedrawEditorOptionButtons target_021fe774
#define NNS_SndPlayerSetVolume target_0208c368
/* NAMES END */
typedef unsigned char u8;
#include "generated/member_callback.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
/* data_021cad24 + 0xB2C is the game being edited (CurrentGame). */
extern u8 gSaveManagerHigh[], gMessageBank[];
extern MemberCallbackRecord gNoCallback;  /* the empty callback */
int ReadRuleBits(const void *bits, int start, int width), ClampUnsigned_021e389c(int, int, int),
    CountActiveMicrogameObjects(u8 *game), GetMessageString(u8 *, int),
    GetEditorToolbarOffset(MicrogameEditor *);
void SetControlVisibility(EditorControl *, int), PlaceDisplayObjectAt(EditorControl *, EditorControl *),
    ShowSlidingEditorControl_022032e4(MicrogameEditor *, EditorPanel *, int reverse, int horizontal),
    ShowRuleTextPage(MicrogameEditor *), ShowExamplePage(MicrogameEditor *),
    DrawPromptTextLayer(MicrogameEditor *, u8 *image, int text),
    ResetEditorPanelControlVisibility(MicrogameEditor *),
    MoveDisplayObjectTo(EditorPanel *, int x, int y, int, int),
    PlayMotionWithCallback(EditorPanel *, int, MemberCallbackRecord), RedrawEditorOptionButtons(MicrogameEditor *),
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
    case EDITOR_OUTCOME_TEST:
      editor->pickedOption = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.conditions[editor->conditionIndex], CONDITION_ARG_4), 0, 5);
      break;
    case EDITOR_PICK_ACTION:
      editor->pickedOption =
          ClampUnsigned_021e389c(
              READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_KIND), 0, 7) -
          1;
      break;
    case EDITOR_TRAVEL_TYPE:
      editor->pickedOption = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_ARG_4), 0, 5);
      break;
    case EDITOR_ROAM_STYLE:
      editor->pickedOption = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_ARG_8), 0, 3);
      break;
    case EDITOR_SOUND_CATEGORY:
      editor->pickedOption = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_ARG_4_WIDE), 0, 7);
      break;
    case EDITOR_SOUND:
      editor->pickedOption = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_ARG_12), 0, 7);
      break;
    case EDITOR_STAGE_EFFECT:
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
  case EDITOR_OUTCOME_TEST:
    count = 6;
    break;
  case EDITOR_PICK_ACTION:
    count = 6;
    break;
  case EDITOR_TRAVEL_TYPE:
    count = 6;
    break;
  case EDITOR_ROAM_STYLE:
    count = 4;
    break;
  case EDITOR_SOUND_CATEGORY:
    count = 8;
    break;
  case EDITOR_SOUND:
    count = 8;
    break;
  case EDITOR_STAGE_EFFECT:
    count = 4;
    break;
  }
  for (int i = 0; i < OPTION_BUTTONS; i++) {
    EditorControl *button = &editor->optionButtons[i];
    ((ByteFlags *)&button->flags)->high = i >= count;
    SetControlVisibility(button, i < count);
  }
  PlaceDisplayObjectAt(&editor->OPTION_CURSOR, &editor->optionButtons[editor->pickedOption]);
  ShowSlidingEditorControl_022032e4(editor, &editor->optionPanel, refresh, 1);
  if (editor->state.current == EDITOR_TRAVEL_TYPE) {
    unsigned char disabled =
        CountActiveMicrogameObjects(*(u8 **)(gSaveManagerHigh + 0xb2c)) <= 1;
    ((ByteFlags *)&editor->optionButtons[3].flags)->high = disabled;
    ((ByteFlags *)&editor->optionButtons[5].flags)->high = disabled;
  }
  MoveDisplayObjectTo(&editor->objectInfoPanel, 256, GetEditorToolbarOffset(editor), 8, 4);
  PlayMotionWithCallback(&editor->objectInfoPanel, 0, gNoCallback);
  switch (editor->state.current) {
  case EDITOR_PICK_CONDITION:
  case EDITOR_OUTCOME_TEST:
  case EDITOR_PICK_ACTION:
  case EDITOR_SOUND_CATEGORY:
  case EDITOR_SOUND:
  case EDITOR_STAGE_EFFECT:
    ShowRuleTextPage(editor);
    break;
  case EDITOR_TRAVEL_TYPE:
  case EDITOR_ROAM_STYLE:
    ShowExamplePage(editor);
    break;
  }
  switch (editor->state.current) {
  case EDITOR_PICK_CONDITION:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140089));
    break;
  case EDITOR_OUTCOME_TEST:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140081));
    break;
  case EDITOR_PICK_ACTION:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140078));
    break;
  case EDITOR_TRAVEL_TYPE:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140070));
    break;
  case EDITOR_ROAM_STYLE:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140074));
    break;
  case EDITOR_SOUND_CATEGORY:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140075));
    break;
  case EDITOR_SOUND:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140076));
    break;
  case EDITOR_STAGE_EFFECT:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x14005C));
    break;
  }
  ResetEditorPanelControlVisibility(editor);
  RedrawEditorOptionButtons(editor);
  if (editor->state.current == EDITOR_SOUND)
    NNS_SndPlayerSetVolume(editor->sound29E8, STATE_61_VOLUME);
}
