/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorPanel ov019_02204a00_usa_ResetEditorPanel
#define SetControlVisibility target_0200ea20
#define gMicrogameEditorCallbacks target_0220b5e0
#define gNoCallback target_020bfc00
#define PushShownMotionKeyframe target_0200d75c
#define SetMicrogameObjectsVisible target_02034430
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
#define LoadEditorPanelTilemap_021f7c94 target_021f7c94
#define LoadEditorListTilemap_021f7bf8 target_021f7bf8
#define MovePositionIntoMotion target_0200ef04
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
/* data_020c94f4, the screen settings: gScreens of wwdiy/microgame_play.h,
 * whose word at 0x188 is gScreens[SCREEN_SUB].unknown60 (6 in play). That
 * header declares data_020bfc00 with another type, so this file keeps a
 * view of its own. */
struct ScreenSettingsView {
  u8 pad[0x188];
  int subUnknown60;
};
extern "C" {
extern ScreenSettingsView target_020c94f4;
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern MemberCallbackRecord gNoCallback;    /* the empty callback */
void SetControlVisibility(EditorPanel *, int visible),
    SetMicrogameObjectsVisible(EditorDisplay *, int visible);
void LoadEditorPanelTiles_Surface25A0(MicrogameEditor *, int, int, int row, int rows);
void LoadEditorPanelTiles_Surface25C8(MicrogameEditor *, int, int, int row, int rows);
void LoadEditorPanelTilemap_021f7c94(MicrogameEditor *);
void LoadEditorListTilemap_021f7bf8(MicrogameEditor *);
void MovePositionIntoMotion(EditorPanel *);
/* Adds a key frame to a motion record: at frame `time` the control is at
 * (x, y). The last argument is probably the easing. */
void PushShownMotionKeyframe(unsigned char *motion, int time, int, int x, int y, int);
}
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 112
#define PANEL_RAISED_CALLBACK 8
#define RULE_TEXT_STEP_CALLBACK 157

/* Sets the sub screen's unknown60 to 5, stops the page steps of previewPanel (panelF370, panelF7E8 and
 * examplePanel lose their onUpdate), shows only the rule text page
 * (panel117F0), loads its tiles from listScroll and slides previewPanel
 * from (-12, 147) up to (-12, 0) by frame 8, with onFinish callback 8 and
 * onUpdate callback 157; pad2B854 is flipped. */
extern "C" void ResetEditorPanel(MicrogameEditor *editor) {
  target_020c94f4.subUnknown60 = 5;
  *(MemberCallbackRecord *)&editor->panelF370.onUpdate = gNoCallback;
  *(MemberCallbackRecord *)&editor->panelF7E8.onUpdate = gNoCallback;
  *(MemberCallbackRecord *)&editor->examplePanel.onUpdate = gNoCallback;
  SetMicrogameObjectsVisible(&editor->ruleDisplay, 0);
  SetControlVisibility(&editor->panelF370, 0);
  SetControlVisibility(&editor->panelF7E8, 0);
  SetControlVisibility(&editor->panelFE28, 0);
  SetControlVisibility(&editor->examplePanel, 0);
  SetControlVisibility(&editor->panel117F0, 1);
  LoadEditorPanelTiles_Surface25A0(editor, 23, 1, editor->listScroll + 18, 21);
  LoadEditorPanelTiles_Surface25C8(editor, 39, 1, editor->listScroll, 18);
  LoadEditorPanelTilemap_021f7c94(editor);
  LoadEditorListTilemap_021f7bf8(editor);
  MovePositionIntoMotion(&editor->previewPanel);
  PushShownMotionKeyframe(editor->previewPanel.animation, 0, -1, -12, 147, 4);
  PushShownMotionKeyframe(editor->previewPanel.animation, 8, -1, -12, 0, 0);
  PushShownMotionKeyframe(editor->previewPanel.animation, 20, -1, -12, 0, 0);
  {
    MemberCallbackRecord p = {
        gMicrogameEditorCallbacks[PANEL_RAISED_CALLBACK].functionAddress,
        gMicrogameEditorCallbacks[PANEL_RAISED_CALLBACK].encodedThisAdjustment - THIS_ADJUSTMENT};
    *(MemberCallbackRecord *)&editor->previewPanel.onFinish = p;
  }
  {
    MemberCallbackRecord p = {
        gMicrogameEditorCallbacks[RULE_TEXT_STEP_CALLBACK].functionAddress,
        gMicrogameEditorCallbacks[RULE_TEXT_STEP_CALLBACK].encodedThisAdjustment - THIS_ADJUSTMENT};
    *(MemberCallbackRecord *)&editor->previewPanel.onUpdate = p;
  }
  editor->pad2B854 = !(u8)editor->pad2B854;
}
