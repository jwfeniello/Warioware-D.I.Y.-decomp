/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorArtPlaybackChoice ov019_02200694_usa_LoadEditorOptionFields
#define ClampUnsigned_021e389c target_021e389c
#define MoveControlToControl target_0200ef78
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define ReadRuleBits target_0202d690
#define GetMessageString target_0200c3cc
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define DrawEditorPromptBackground target_02038ca0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define GetObjectArtRate target_020310a4
#define ShowFramePreviewPage target_02203dd0
#define DrawObjectAnimationName target_021f1790
#define DrawMenuLabels_021f6f14 target_021f6f14
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RefreshAnimationFrameControls target_021f9654
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
/* data_021cad24 + 0xB2C is the game being edited (CurrentGame). */
extern u8 gSaveManagerHigh[], gMessageBank[];
int ReadRuleBits(const void *bits, int start, int width), ClampUnsigned_021e389c(int, int, int),
    GetMessageString(u8 *, int);
void MoveControlToControl(EditorControl *, EditorControl *),
    ShowSlidingEditorControl_022032e4(MicrogameEditor *, EditorPanel *, int reverse, int horizontal),
    DrawEditorPromptBackground(MicrogameEditor *, u8 *image, int text),
    ResetEditorPanelControlVisibility(MicrogameEditor *);
/* Byte 0x15 of the art's entry: its speed. */
int GetObjectArtRate(u8 *game, int object, int art);
void ShowFramePreviewPage(MicrogameEditor *), DrawObjectAnimationName(MicrogameEditor *, int object, int art),
    DrawMenuLabels_021f6f14(MicrogameEditor *), LoadEditorOptionTilemap_021f80f8(MicrogameEditor *),
    RefreshAnimationFrameControls(MicrogameEditor *);
}
/* EditorControl.inputFlags bit 0 (CONTROL_ENABLED) as a bit-field, as
 * the retail code reads it. */
struct EnabledBit {
  unsigned char enabled : 1;
};

#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
/* artPlaybackButtons: [option] the playback buttons (0-2), [SPEED_BUTTONS +
 * artSpeed] the speed buttons (0-4), and the two cursors. */
#define SPEED_BUTTONS 3
#define PLAYBACK_CURSOR artPlaybackButtons[8]
#define SPEED_CURSOR artPlaybackButtons[9]
/* Fields of the action being edited (bit start, width). */
#define ACTION_ART_MODE 4, 8   /* 1: the art is set */
#define ACTION_ART 12, 8
#define ACTION_PLAYBACK 20, 8
#define ACTION_SPEED 28, 8
/* Field reads with the bit and width given by one of the macros above.
 * The port build counts call arguments in the source text, where such a
 * call shows two; through these wrappers it is not miscounted. */
#define READ_FIELD(bits, field) ReadRuleBits(bits, field)
#define READ_SIGNED_FIELD(bits, field) ReadSignedRuleBits(bits, field)

/* Opens the art playback panel (artPlaybackPanel) for an action. For a new rule
 * or changed action, unless `refresh` is set, option becomes 2 and
 * artSpeed the speed of previewArt; otherwise chosenArt, option and
 * artSpeed are read from action bits 12-19, 20-27 and 28-35.
 * chosenObject becomes the object, and chosenArt becomes previewArt when
 * action bits 4-11 are 1. Sets the scene control's CONTROL_BUSY, slides
 * the panel in and puts its cursors on the option and speed buttons;
 * when the set-up panel is not enabled, puts the area at (180, -19) and
 * activates the preview panel. Draws the title prompt 0x14008F on
 * images[1], the art name, the button labels, the option tilemap and the
 * frame controls. */
extern "C" void OpenEditorArtPlaybackChoice(MicrogameEditor *editor, int refresh) {
  if (!refresh && (editor->newRule || editor->actionChanged)) {
    editor->option = 2;
    editor->artSpeed =
        GetObjectArtRate(EDITED_GAME,
                        editor->object, editor->previewArt);
  } else {
    editor->chosenArt = ClampUnsigned_021e389c(
        READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_ART), 0,
        3);
    editor->option = ClampUnsigned_021e389c(
        READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_PLAYBACK), 0,
        2);
    editor->artSpeed = ClampUnsigned_021e389c(
        READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_SPEED), 0,
        4);
  }
  editor->chosenObject = editor->object;
  if (ClampUnsigned_021e389c(
          READ_FIELD(&editor->editingRule.actions[editor->actionIndex], ACTION_ART_MODE), 0,
          1) == 1)
    editor->chosenArt = editor->previewArt;
  editor->control.flags |= CONTROL_BUSY;
  ShowSlidingEditorControl_022032e4(editor, &editor->artPlaybackPanel, refresh, 1);
  MoveControlToControl(&editor->PLAYBACK_CURSOR, &editor->artPlaybackButtons[editor->option]);
  MoveControlToControl(&editor->SPEED_CURSOR,
                  &editor->artPlaybackButtons[editor->artSpeed + SPEED_BUTTONS]);
  if (!((EnabledBit *)&editor->previewPanel.inputFlags)->enabled) {
    editor->areaLeft = 180;
    editor->areaTop = -19;
    ShowFramePreviewPage(editor);
  }
  DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x14008F));
  ResetEditorPanelControlVisibility(editor);
  DrawObjectAnimationName(editor, editor->chosenObject, editor->chosenArt);
  DrawMenuLabels_021f6f14(editor);
  LoadEditorOptionTilemap_021f80f8(editor);
  RefreshAnimationFrameControls(editor);
}
