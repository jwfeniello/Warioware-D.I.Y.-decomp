/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorArtChoice ov019_0220044c_usa_LoadEditorFramePicker
#define gMessageBank target_021a2760
#define ClampUnsigned_021e389c target_021e389c
#define GetMessageString target_0200c3cc
#define DrawPromptTextLayer target_02038ca0
#define ShowFramePreviewPage target_02203dd0
#define gSaveManagerHigh target_021cad24
#define ReadRuleBits target_0202d690
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define ResetEditorPanelControlVisibility target_021fc9c0
#define LoadEditorFrameTilemap target_021f80b0
#define GetObjectArtRate target_020310a4
#define DrawObjectAnimationName target_021f1790
#define RefreshAnimationFrameControls target_021f9654
#define GetObjectArtFrameCount target_02031458
#define RefreshEditorArtNames target_021f6e88
#define RefreshEditorObjectAnimationSlots target_021fb330
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
/* data_021cad24 + 0xB2C is the game being edited (CurrentGame). */
extern u8 gSaveManagerHigh[], gMessageBank[];
int ReadRuleBits(const void *bits, int start, int width), ClampUnsigned_021e389c(int, int, int),
    GetMessageString(u8 *, int);
void ShowSlidingEditorControl_022032e4(MicrogameEditor *, EditorPanel *, int reverse, int horizontal),
    DrawPromptTextLayer(MicrogameEditor *, u8 *image, int text),
    ResetEditorPanelControlVisibility(MicrogameEditor *), LoadEditorFrameTilemap(MicrogameEditor *);
/* Byte 0x15 of the art's entry: its speed. */
int GetObjectArtRate(u8 *game, int object, int art);
void ShowFramePreviewPage(MicrogameEditor *), DrawObjectAnimationName(MicrogameEditor *, int object, int art),
    RefreshAnimationFrameControls(MicrogameEditor *);
}
/* EditorControl.inputFlags bit 0 (CONTROL_ENABLED) as a bit-field, as
 * the retail code reads it. */
struct EnabledBit {
  unsigned char enabled : 1;
};
extern "C" {
/* Probably the number of frames of an art (byte 0x16 of its entry). */
int GetObjectArtFrameCount(u8 *game, int object, int art);
void RefreshEditorArtNames(MicrogameEditor *), RefreshEditorObjectAnimationSlots(MicrogameEditor *);
}

#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
#define ARTS_PER_OBJECT 4
/* The art an action or condition names (bit start, width). */
#define ART 12, 8
/* Field reads with the bit and width given by one of the macros above.
 * The port build counts call arguments in the source text, where such a
 * call shows two; through these wrappers it is not miscounted. */
#define READ_FIELD(bits, field) ReadRuleBits(bits, field)
#define READ_SIGNED_FIELD(bits, field) ReadSignedRuleBits(bits, field)

/* Opens the art choice (artPanel) for the selected object in states 3
 * and 58 (an action's art) and 26 (a condition's art). For a new rule or
 * changed action, unless `refresh` is set, chosenArt becomes the first
 * art with frames; otherwise it is read from bits 12-19 of the item.
 * option becomes 2, chosenObject the object and artSpeed the chosen art's
 * speed. Sets the scene control's CONTROL_BUSY and slides artPanel in;
 * when the set-up panel is not enabled, puts the area at (180, -19) and
 * activates the preview panel (ShowFramePreviewPage). Draws the
 * title prompt (0x140090 or 0x14007A) on images[1], the art's name, the
 * art names, the frame tilemap, the art slots and the frame controls. */
extern "C" void OpenEditorArtChoice(MicrogameEditor *editor, int refresh) {
  if (!refresh && (editor->newRule || editor->actionChanged)) {
    for (editor->chosenArt = 0; editor->chosenArt < ARTS_PER_OBJECT;
         editor->chosenArt++) {
      if (GetObjectArtFrameCount(EDITED_GAME,
                          editor->object, editor->chosenArt))
        break;
    }
    editor->option = 2;
  } else {
    switch (editor->state.current) {
    case EDITOR_START_ART:
    case EDITOR_ART_ACTION_ART:
      editor->chosenArt = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ART), 0,
          3);
      editor->option = 2;
      break;
    case EDITOR_ART_TEST_ART:
      editor->chosenArt = ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.conditions[editor->conditionIndex], ART), 0,
          3);
      editor->option = 2;
      break;
    }
  }
  editor->chosenObject = editor->object;
  editor->artSpeed =
      GetObjectArtRate(EDITED_GAME, editor->object,
                      editor->chosenArt);
  editor->control.flags |= CONTROL_BUSY;
  ShowSlidingEditorControl_022032e4(editor, &editor->artPanel, refresh, 1);
  if (!((EnabledBit *)&editor->previewPanel.inputFlags)->enabled) {
    editor->areaLeft = 180;
    editor->areaTop = -19;
    ShowFramePreviewPage(editor);
  }
  switch (editor->state.current) {
  case EDITOR_START_ART:
  case EDITOR_ART_ACTION_ART:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140090));
    break;
  case EDITOR_ART_TEST_ART:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x14007A));
    break;
  }
  ResetEditorPanelControlVisibility(editor);
  DrawObjectAnimationName(editor, editor->chosenObject, editor->chosenArt);
  RefreshEditorArtNames(editor);
  LoadEditorFrameTilemap(editor);
  RefreshEditorObjectAnimationSlots(editor);
  RefreshAnimationFrameControls(editor);
}
