/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawJobPartLabel ov015_021e1304_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowJobTabTitle ov015_021e136c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define PlayMotionWithCallback target_0200ee5c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawSpriteText_020375f0 target_020375f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef signed char s8;
#include "wwdiy/job_editor.h"

/* A callback passed by value (two words). */
typedef struct { u32 word[2]; } Copy2;
extern const Copy2 gNoCallback;
extern s32 gJobSelectedPart;
extern s32 gMessageBank;
extern s32 gJobEditorTab;
s8 * GetMessageString();
void SetSpriteAnimationIndex();
void PlayMotionWithCallback();
void DrawSpriteText_020375f0();

/* JOB_CB_DRAW_PART_LABEL, the label panel's callback once it has moved in:
 * clears the callback and draws the chosen part's label (EYES, NOSE, ...). */
void DrawJobPartLabel(JobEditor *editor) {
    PlayMotionWithCallback(&editor->labelPanel, 1, gNoCallback);
    DrawSpriteText_020375f0(&editor->labelWidgets[1], (s32 *) GetMessageString(&gMessageBank, gJobSelectedPart + ((editor->job * JOB_PARTS) + JOB_MSG_PART_LABELS)));
}

/* JOB_CB_SHOW_TAB_TITLE, the callback of the tab title sprite after a tab
 * change: clears the callback and shows the title of the tab now shown. */
void ShowJobTabTitle(JobEditor *editor) {
    PlayMotionWithCallback(&editor->widgets130F4[JOB_WIDGET_TAB_TITLE], 1, gNoCallback);
    SetSpriteAnimationIndex(editor->widgets130F4[JOB_WIDGET_TAB_TITLE].image, (s16) (gJobEditorTab + JOB_TAB_ANIMATION));
}
