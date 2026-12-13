/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectJobPart ov015_021e0024_usa_field_widths
#define GetJobPartShape target_021e19c0
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define PlayMotionWithCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawJobPartPreview target_021e1088
#define UpdateJobDeleteButton target_021e1954
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/job_editor.h"

/* A callback passed by value (two words). */
typedef struct { u32 word[2]; } Copy2;
extern const Copy2 gJobEditorCallbacks[];
extern s32 gJobSelectedPart;
/* Old-style declarations, kept as the generated source had them. */
u32 GetJobPartShape();
void PlaySoundEffect();
void SetSpriteAnimationIndex();
void PlayMotionWithCallback();
void MoveWidgetToAbsolutePositionAlt();
void DrawJobPartPreview();
void UpdateJobDeleteButton();

/* The part buttons (partWidgets[JOB_PART_FRAME(part)], whose id is part
 * + 1): chooses the part, moves the cursor onto it with the part's shape,
 * draws its preview, lets the label panel draw its label when its
 * animation ends (JOB_CB_DRAW_PART_LABEL), updates the delete button and
 * plays a sound. Pressing the chosen part again does nothing. */
void SelectJobPart(JobEditor *editor, SceneSprite *button) {
    Copy2 drawLabel;
    u8 frames;
    s32 part;

    part = button->id - 1;
    if (gJobSelectedPart != part) {
        gJobSelectedPart = part;
        SetSpriteAnimationIndex(editor->partWidgets[JOB_CURSOR].image, (s16) (GetJobPartShape(editor, part) + JOB_CURSOR_ANIMATION));
        frames = 4;
        MoveWidgetToAbsolutePositionAlt(&editor->partWidgets[JOB_CURSOR], button->x, (s32) button->y, 8U, frames);
        DrawJobPartPreview(editor);
        drawLabel = gJobEditorCallbacks[JOB_CB_DRAW_PART_LABEL];
        drawLabel.word[1] -= SCENE_CALLBACK_ADJUST;
        PlayMotionWithCallback(&editor->labelPanel, 0, drawLabel);
        UpdateJobDeleteButton(editor);
        PlaySoundEffect(editor->sound, JOB_SOUND_SELECT_PART);
    }
}
