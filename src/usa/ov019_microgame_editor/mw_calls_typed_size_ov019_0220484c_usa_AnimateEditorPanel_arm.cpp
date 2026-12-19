/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateEditorPanel ov019_0220484c_usa_AnimateEditorPanel
#define PushShownMotionKeyframe target_0200d75c
#define gMicrogameEditorCallbacks target_0220b5e0
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorPanelTilemap_021f7c94 target_021f7c94
#define MovePositionIntoMotion target_0200ef04
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
void LoadEditorPanelTiles_Surface25A0(MicrogameEditor *, int, int, int row, int rows);
void LoadEditorPanelTilemap_021f7c94(MicrogameEditor *);
void MovePositionIntoMotion(EditorPanel *);
/* Adds a key frame to a motion record: at frame `time` the control is at
 * (x, y). The last argument is probably the easing. */
void PushShownMotionKeyframe(unsigned char *motion, int time, int, int x, int y, int);
}
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 112
#define PANEL_LOWERED_CALLBACK 30

/* Loads 21 rows of list tiles from listScroll + 11 and the panel tilemap,
 * stops previewPanel taking touches and slides it from where it is to
 * (-12, y) by frame 8, then down to (-12, 56) by frame 16; onFinish
 * becomes callback 30 and pad2B854 is flipped. */
extern "C" void AnimateEditorPanel(MicrogameEditor *editor) {
  LoadEditorPanelTiles_Surface25A0(editor, 23, 1, editor->listScroll + 11, 21);
  LoadEditorPanelTilemap_021f7c94(editor);
  editor->previewPanel.inputFlags &= ~CONTROL_ENABLED;
  MovePositionIntoMotion(&editor->previewPanel);
  short y = editor->previewPanel.originY;
  PushShownMotionKeyframe(editor->previewPanel.animation, 0, -1, editor->previewPanel.originX, y, 4);
  PushShownMotionKeyframe(editor->previewPanel.animation, 8, -1, -12, y, 4);
  PushShownMotionKeyframe(editor->previewPanel.animation, 16, -1, -12, 56, 0);
  PushShownMotionKeyframe(editor->previewPanel.animation, 28, -1, -12, 56, 0);
  {
    MemberCallbackRecord p = {
        gMicrogameEditorCallbacks[PANEL_LOWERED_CALLBACK].functionAddress,
        gMicrogameEditorCallbacks[PANEL_LOWERED_CALLBACK].encodedThisAdjustment - THIS_ADJUSTMENT};
    *(MemberCallbackRecord *)&editor->previewPanel.onFinish = p;
  }
  editor->pad2B854 = !(u8)editor->pad2B854;
}
