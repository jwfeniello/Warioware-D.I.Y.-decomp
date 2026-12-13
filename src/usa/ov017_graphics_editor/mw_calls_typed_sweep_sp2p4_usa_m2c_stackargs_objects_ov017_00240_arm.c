/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetGraphicsAnimCallback ov017_021f8e4c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define PlayMotionWithCallback target_0200ee5c
#define DrawAnimationNameLabel target_021fe188
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern GraphicsCallback gNoCallback; /* the empty callback */
void PlayMotionWithCallback(GraphicsWidgetList *, s32, GraphicsCallback);
void DrawAnimationNameLabel(GraphicsObjectMenu *);

/* Draws the object name and clears the end callback of the frame panel
 * (argument 1 as in SetFrameEditorAnimation). */
void ResetGraphicsAnimCallback(GraphicsObjectMenu *menu) {
    DrawAnimationNameLabel(menu);
    PlayMotionWithCallback(&menu->framePanel, 1, gNoCallback);
}
