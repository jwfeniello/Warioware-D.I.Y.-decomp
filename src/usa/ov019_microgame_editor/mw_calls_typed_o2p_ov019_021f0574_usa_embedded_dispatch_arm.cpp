/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginOrMoveEditorRectSelection ov019_021f0574_usa_embedded_dispatch
#define GetTouchXOnDisplayObject target_0200e268
#define GetTouchYOnDisplayObject target_0200e290
#define ResetEditorStageControls target_022011e0
#define gKeyInput target_020c975c
#define PlaySoundOnce target_02005bbc
#define RemoveEditorDrawnArea target_02201864
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* key input: +0 keys held, +0x78 nonzero while keys are read */
extern "C" u8 gKeyInput[];
extern "C" short GetTouchXOnDisplayObject(EditorControl *);
extern "C" short GetTouchYOnDisplayObject(EditorControl *);
extern "C" void PlaySoundOnce(void *, int);
extern "C" void SetControlVisibility(EditorSprite *, int);
extern "C" void ResetEditorStageControls(MicrogameEditor *, int drawGraphic);
extern "C" void RemoveEditorDrawnArea(MicrogameEditor *);

/* An EditorControl seen through its vtable; only slot 11 is called here. */
struct ControlObject {
  virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3();
  virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7();
  virtual int method8(); virtual int method9(); virtual int method10(); virtual int method11();
};

#define KEY_R 0x100
#define KEY_L 0x200
/* Added to the touch offset on the stage control to give area
 * coordinates; probably the stage's position on the screen. */
#define STAGE_ORIGIN_X 96
#define STAGE_ORIGIN_Y 64
#define SOUND_AREA_START 47
#define SOUND_AREA_GRAB 50

/* Touch handler of the stage where an area is drawn. While
 * controls2AC8[9] or [10] answers nonzero from vtable slot 11 it releases
 * the touch (clears CONTROL_HELD on `stage`). With no area yet it starts a
 * one-point area at the touch, marks it placed (motionPreview), hides the
 * selected object's sprite in ruleDisplay (except in state 22), snaps the
 * point to multiples of 8 while L or R is held, and plays sound 47. A touch
 * inside the area starts moving it: sets areaMoving, keeps the area in
 * areaMoveStart and plays sound 50. Both run ResetEditorStageControls with
 * drawGraphic 1. A touch outside the area closes the popup
 * (RemoveEditorDrawnArea). */
extern "C" void BeginOrMoveEditorRectSelection(MicrogameEditor *editor, EditorControl *stage) {
    int keys;

    if ((((ControlObject *)&editor->controls2AC8[9])->method11() != 0) || (((ControlObject *)&editor->controls2AC8[10])->method11() != 0)) {
        stage->touchState &= ~CONTROL_HELD;
        return;
    }
    if (editor->motionPreview == 0) {
        editor->areaLeft = GetTouchXOnDisplayObject(stage) + STAGE_ORIGIN_X;
        editor->areaTop = GetTouchYOnDisplayObject(stage) + STAGE_ORIGIN_Y;
        editor->areaRight = editor->areaLeft;
        editor->areaBottom = editor->areaTop;
        editor->areaMoving = 0;
        editor->motionPreview = 1;
        if (editor->state.current != EDITOR_CONTACT_AREA) {
            SetControlVisibility(&editor->ruleDisplay.sprites[editor->object], 0);
        }
        if (gKeyInput[0x78] != 0) {
            keys = *(int *)gKeyInput;
        } else {
            keys = 0;
        }
        if (keys & (KEY_L | KEY_R)) {
            editor->areaLeft = (editor->areaLeft + 4) & ~7;
            editor->areaTop = (editor->areaTop + 4) & ~7;
        }
        PlaySoundOnce(editor->sound29E0, SOUND_AREA_START);
        ResetEditorStageControls(editor, 1);
        return;
    }
    if (GetTouchXOnDisplayObject(stage) + STAGE_ORIGIN_X >= editor->areaLeft &&
        GetTouchXOnDisplayObject(stage) + STAGE_ORIGIN_X <= editor->areaRight &&
        GetTouchYOnDisplayObject(stage) + STAGE_ORIGIN_Y >= editor->areaTop &&
        GetTouchYOnDisplayObject(stage) + STAGE_ORIGIN_Y <= editor->areaBottom) {
        editor->areaMoving = 1;
        editor->areaMoveStart[0] = editor->areaLeft;
        editor->areaMoveStart[2] = editor->areaRight;
        editor->areaMoveStart[1] = editor->areaTop;
        editor->areaMoveStart[3] = editor->areaBottom;
        PlaySoundOnce(editor->sound29E0, SOUND_AREA_GRAB);
        ResetEditorStageControls(editor, 1);
        return;
    }
    RemoveEditorDrawnArea(editor);
}
