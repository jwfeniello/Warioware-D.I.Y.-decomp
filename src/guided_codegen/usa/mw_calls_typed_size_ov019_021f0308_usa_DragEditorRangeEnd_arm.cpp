/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragEditorRangeEnd ov019_021f0308_usa_DragEditorRangeEnd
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

/* Drag handler of the end handle of a time range: while `handle` is held,
 * sets the end time (areaRight) from the touch x along the 192-pixel
 * track, scaled to 1..GetEditorTimelineScale as in DragEditorTimelineCursor,
 * and pulls the start time (areaLeft) to end - 1 when the end reaches it.
 * Plays sound 219 when the end changes, refreshes the range controls and
 * resets the idle timer. */
extern "C" void DragEditorRangeEnd(MicrogameEditor *editor, EditorControl *handle) {
  if (!((Flags *)&handle->touchState)->held)
    return;
  int scale = GetEditorTimelineScale(editor);
  short start = handle->left50;
  int left = _s32_div_f((start - handle->x) * scale, TRACK_PIXELS);
  short offset = handle->left54;
  int touch = *GetTouchHistoryEntry(gTouchInput, handle->touchIndex);
  short old = editor->areaRight;
  int right = touch - (start + offset);
  editor->areaRight = left + _s32_div_f(right * scale, TRACK_PIXELS);
  ClampS16_021eb858(&editor->areaRight, 1, scale);
  if (editor->areaLeft >= editor->areaRight)
    editor->areaLeft = editor->areaRight - 1;
  if (editor->areaRight != old)
    PlaySoundEffect(editor->soundEffects, 219);
  RefreshEditorRangeControls(editor);
  ResetEditorIdleTimer(editor);
}
