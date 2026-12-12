/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragEditorRangeStart ov019_021f020c_usa_DragEditorRangeStart
#define GetEditorTimelineScale target_02206258
#define _s32_div_f target_020b3f68
#define gTouchInput target_020c97d8
#define GetTouchHistoryEntry target_02005950
#define ClampS16_021eb858 target_021eb858
#define PlaySoundEffect target_02005ba4
#define RefreshEditorRangeControls target_021fb614
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
/* EditorControl.touchState as bit fields: bit 6 is CONTROL_HELD. */
struct Flags {
  unsigned char low : 6, held : 1, high : 1;
};
extern "C" {
int GetEditorTimelineScale(MicrogameEditor *), _s32_div_f(int, int);
extern u8 gTouchInput[];   /* touch input state */
unsigned short *GetTouchHistoryEntry(u8 *, int);
void ClampS16_021eb858(short *, short, short), PlaySoundEffect(void *, int),
    RefreshEditorRangeControls(MicrogameEditor *), ResetEditorIdleTimer(MicrogameEditor *);
}

/* Pixels of the timeline track. */
#define TRACK_PIXELS 192

/* Drag handler of the start handle of a time range: unless
 * timeRangeControls[5] is held, and while `handle` is held, sets the start time
 * (areaLeft) from the touch x along the 192-pixel track, scaled to
 * 0..GetEditorTimelineScale - 1 as in DragEditorTimelineCursor. Plays sound
 * 219 when it changes and pushes the end time (areaRight) to start + 1 when
 * the start reaches it. Then refreshes the range controls and resets the
 * idle timer. */
extern "C" void DragEditorRangeStart(MicrogameEditor *editor, EditorControl *handle) {
  if (((Flags *)&editor->timeRangeControls[5].touchState)->held)
    return;
  if (!((Flags *)&handle->touchState)->held)
    return;
  int scale = GetEditorTimelineScale(editor);
  short start = handle->left50;
  int left = _s32_div_f((start - handle->x) * scale, TRACK_PIXELS);
  short offset = handle->left54;
  int touch = *GetTouchHistoryEntry(gTouchInput, handle->touchIndex);
  short old = editor->areaLeft;
  int right = touch - (start + offset);
  editor->areaLeft = left + _s32_div_f(right * scale, TRACK_PIXELS);
  ClampS16_021eb858(&editor->areaLeft, 0, scale - 1);
  if (editor->areaLeft != old)
    PlaySoundEffect(editor->soundEffects, 219);
  if (editor->areaLeft >= editor->areaRight)
    editor->areaRight = editor->areaLeft + 1;
  RefreshEditorRangeControls(editor);
  ResetEditorIdleTimer(editor);
}
