/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateEditorSlotControlMove ov019_021fd270_usa_layout_values
#define PushMotionKeyframe target_0200d78c_a7
#define AnimateEditorSlotControlMove_data_02208d3e target_02208d3e
#define AnimateEditorSlotControlMove_data_02208d40 target_02208d40
#define ClearMotion target_0200d814_a1
#define PlaceDisplayObject target_0200ef44_a3
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/microgame_editor.h"

/* x (+2) and y (+4) of a layout table of 0x40-byte EditorButtonLayout
 * entries at data_02208d3c, probably the one of controlsEDB0. Declared one
 * symbol per field, as the retail relocations name them. */
extern u8 AnimateEditorSlotControlMove_data_02208d3e[];
extern u8 AnimateEditorSlotControlMove_data_02208d40[];
#define LAYOUT_X(i) (*(short *)(AnimateEditorSlotControlMove_data_02208d3e + (i) * sizeof(EditorButtonLayout)))
#define LAYOUT_Y(i) (*(short *)(AnimateEditorSlotControlMove_data_02208d40 + (i) * sizeof(EditorButtonLayout)))
extern void PushMotionKeyframe(void *animation, u16 track, s16, s16 distance, s16, u8, u8);
extern void ClearMotion(void *animation);
extern void PlaceDisplayObject(EditorControl *, s16 x, s16 y);

/* Puts controlsEDB0[from] at the layout position of entry `from` and
 * starts its motions (tracks 0, 7 and 8) over the x distance from there
 * to the layout position of entry `to`. */
void AnimateEditorSlotControlMove(MicrogameEditor *editor, int from, int to)
{
  short distance;
  EditorControl *control;

  distance = LAYOUT_X(to) - LAYOUT_X(from);
  control = &editor->controlsEDB0[from];
  PlaceDisplayObject(control, LAYOUT_X(from), LAYOUT_Y(from));
  ClearMotion(control->animation);
  PushMotionKeyframe(control->animation, 0, -1, 0, 0, 2, 1);
  PushMotionKeyframe(control->animation, 7, -1, distance, 0, 0, 1);
  PushMotionKeyframe(control->animation, 8, -1, distance, 0, 0, 0);
}
