/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorTimelineCounter ov019_021fb778_usa_UpdateEditorTimelineCounter
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define GetDisplayChild target_0201168c
#define __dynamic_cast target_020b6384
#define GetEditorTimelineScale target_02206258
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[]; /* RTTI of the widget classes */
/* Length of the timeline in time units (chosen by the game length). */
int GetEditorTimelineScale(MicrogameEditor *);
EditorControl *GetDisplayChild(EditorPanel *, int),
    *__dynamic_cast(EditorControl *, u8 *, u8 *, int);
void SetEntryAnimation(EditorControl *, int, int), SetControlVisibility(EditorControl *, int);
}

/* Width of the timeline in pixels. */
#define TIMELINE_WIDTH 192
/* The counter shows time / 4 + 1 in two digits and time % 4 + 1 in a
 * third. */
#define STEPS_PER_COUNT 4

/* Places a timeline cursor and its counter at `time`: the originX of
 * `cursor` and of the counter panel's five entries becomes time * 192 /
 * GetEditorTimelineScale. While time is inside the timeline, entry 0 gets
 * animation (0, 0), the digits show time / 4 + 1 (the tens digit hidden
 * below 10) and time % 4 + 1, and entry 4 is shown; at or past the end,
 * entry 0 gets animation (1, 0) and the other four are hidden. */
extern "C" void UpdateEditorTimelineCounter(MicrogameEditor *editor,
                                            EditorControl *cursor,
                                            EditorPanel *counter,
                                            int time) {
  int duration = GetEditorTimelineScale(editor);
  short position = time * TIMELINE_WIDTH / duration;
  EditorControl *frame = GetDisplayChild(counter, 0);
  if (frame)
    frame = __dynamic_cast(frame, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  EditorControl *tens = GetDisplayChild(counter, 1);
  if (tens)
    tens = __dynamic_cast(tens, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  EditorControl *ones = GetDisplayChild(counter, 2);
  if (ones)
    ones = __dynamic_cast(ones, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  EditorControl *quarter = GetDisplayChild(counter, 3);
  if (quarter)
    quarter = __dynamic_cast(quarter, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  EditorControl *marker = GetDisplayChild(counter, 4);
  if (marker)
    marker = __dynamic_cast(marker, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  cursor->originX = position;
  frame->originX = position;
  tens->originX = position;
  ones->originX = position;
  quarter->originX = position;
  marker->originX = position;
  if (time < duration) {
    SetEntryAnimation(frame, 0, 0);
    SetControlVisibility(tens, 1);
    SetControlVisibility(ones, 1);
    SetControlVisibility(quarter, 1);
    SetControlVisibility(marker, 1);
    int count = time / STEPS_PER_COUNT + 1;
    if (count < 10) {
      SetControlVisibility(tens, 0);
      SetEntryAnimation(ones, 0, count);
      SetEntryAnimation(quarter, 0, time % STEPS_PER_COUNT + 1);
    } else {
      SetEntryAnimation(tens, 0, count / 10);
      SetEntryAnimation(ones, 0, count % 10);
      SetEntryAnimation(quarter, 0, time % STEPS_PER_COUNT + 1);
    }
  } else {
    SetEntryAnimation(frame, 1, 0);
    SetControlVisibility(tens, 0);
    SetControlVisibility(ones, 0);
    SetControlVisibility(quarter, 0);
    SetControlVisibility(marker, 0);
  }
}
