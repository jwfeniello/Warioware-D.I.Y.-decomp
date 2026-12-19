/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorLayerOrder ov019_021efcd8_usa_call
#define SetMotionReverse target_0200ee2c
#define gMessageBank target_021a2760
#define gSound target_020ca010
#define gMicrogameEditorFolder target_0220f170
#define gLayerOrderScreenFile target_0220f334
#define AdvanceStepSequence target_02001c50
#define SetControlVisibility target_0200ea20
#define IsNewRuleLocked target_022063dc
#define GetMessageString target_0200c3cc
#define DrawPromptTextLayer target_02038ca0
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
#define LoadScreenSoundGroup target_0200604c
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define PlaySoundIfEnabled target_02005b84
/* NAMES END */
#include "wwdiy/microgame_editor.h"
#include "wwdiy/scene.h"

extern "C" {
extern unsigned char gMessageBank[];
extern unsigned char gSound[];
extern char gMicrogameEditorFolder[];  /* "Menu/GTC" */
extern char gLayerOrderScreenFile[];  /* "GTCEPri0.NSCR" */
void AdvanceStepSequence(EditorStateMachine *state, int);
void SetControlVisibility(void *, int);
int IsNewRuleLocked(MicrogameEditor *editor);
const char *GetMessageString(unsigned char *, int);
void DrawPromptTextLayer(MicrogameEditor *editor, unsigned char *image, const char *text);
void SetMotionReverse(void *, int);
void JumpObjectMotionToForwardEnd(EditorControl *);
void SetRomDirectory(const char *directory);
void LoadScreenTilemap(BgLayer *, const char *file, int, int);
void FillTilemapSequence(BgLayer *, int x, int y, int firstCell, int width, int height);
void LoadScreenSoundGroup(unsigned char *player, int group);
int IsSaveFlag2ClearOrEditLocked(void);
void PlaySoundIfEnabled(void *, int);
}

#define MUSIC_LAYER_ORDER 0x16E     /* on sound29E8 */
#define MSG_CHANGE_LAYERS 0x14008A  /* + 1 when locked: "This shows object layering order." */

/* Opens the view of the objects' drawing order ("Change layering of
 * objects."): changes the state, shows the order panel with its OK and
 * Cancel buttons, writes the caption and loads the background, the sounds
 * and, if the music is on, the music of the view. */
extern "C" void ShowEditorLayerOrder(MicrogameEditor *editor) {
  editor->state.next = EDITOR_LAYER_ORDER;
  AdvanceStepSequence(&editor->state, 0);
  editor->control.flags &= ~CONTROL_BUSY;
  SetControlVisibility(&editor->panel21678, 1);
  DrawPromptTextLayer(editor, editor->images[1],
                      GetMessageString(gMessageBank, IsNewRuleLocked(editor) + MSG_CHANGE_LAYERS));
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_VIEW_BACK], 1);
  JumpObjectMotionToForwardEnd(&editor->controls2AC8[TOOLBAR_LAYER_ORDER]);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_ORDER_OK], 1);
  SetMotionReverse(&editor->controls2AC8[TOOLBAR_ORDER_CANCEL], 1);
  SetRomDirectory(gMicrogameEditorFolder);
  LoadScreenTilemap(gBgLayers, gLayerOrderScreenFile, 0, 0);
  FillTilemapSequence(&gMainBg3, 3, 4, 481, 32, 5);
  LoadScreenSoundGroup(gSound, 32);
  if (IsSaveFlag2ClearOrEditLocked())
    PlaySoundIfEnabled(editor->sound29E8, MUSIC_LAYER_ORDER);
}
