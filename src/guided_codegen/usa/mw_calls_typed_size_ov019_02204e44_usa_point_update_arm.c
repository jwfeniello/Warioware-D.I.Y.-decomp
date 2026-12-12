/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlidePreviewPanelToMiddle ov019_02204e44_usa_point_update
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
/* WarioWare D.I.Y., ARM946E-S. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The editor's member callbacks (8 bytes each). */
extern EditorCallback target_0220b5e0[];
/* Adds a key frame to a motion record: at frame `time` the control is at
 * (x, y). The last argument is probably the easing. */
void StartWidgetMotionDefault(unsigned char *motion, u8 time, s32, s32 x, s32 y, s32);
void UpdateAnimationTimer(unsigned char *motion);

#define PANEL_LOWERED_CALLBACK 24
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 0x70

/* Restarts previewPanel's motion with key frames at (-12, 56) for frames
 * 0-20 and (0, 56) at frame 28, so it ends at y 56; onFinish becomes
 * callback 24 and pad2B854 is flipped. */
void SlidePreviewPanelToMiddle(MicrogameEditor *editor) {
    u8 flag;

    UpdateAnimationTimer(editor->previewPanel.animation);
    StartWidgetMotionDefault(editor->previewPanel.animation, 0U, -1, -0xC, 56, 0);
    StartWidgetMotionDefault(editor->previewPanel.animation, 0xCU, -1, -0xC, 56, 2);
    StartWidgetMotionDefault(editor->previewPanel.animation, 0x14U, -1, -0xC, 56, 2);
    StartWidgetMotionDefault(editor->previewPanel.animation, 0x1CU, -1, 0, 56, 0);
    {
        EditorCallback callback;
        callback.words[0] = target_0220b5e0[PANEL_LOWERED_CALLBACK].words[0];
        callback.words[1] = target_0220b5e0[PANEL_LOWERED_CALLBACK].words[1] - THIS_ADJUSTMENT;
        editor->previewPanel.onFinish = callback;
    }
    if ((u8)editor->pad2B854 == 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    editor->pad2B854 = flag;
}
