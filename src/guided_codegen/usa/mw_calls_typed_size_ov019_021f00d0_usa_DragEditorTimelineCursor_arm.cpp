/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragEditorTimelineCursor ov019_021f00d0_usa_DragEditorTimelineCursor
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

/* Drag handler of the timeline cursor: while it is held, sets the time
 * kept in areaLeft from the touch x along the 192-pixel track, scaled to
 * 0..GetEditorTimelineScale (the part of the track left of the cursor's
 * own position is added first) and clamped. Plays sound 219 when the
 * value changes, refreshes the range controls and resets the idle timer. */
extern "C" void DragEditorTimelineCursor(MicrogameEditor *editor, EditorControl *cursor) {
  if (!((Flags *)&cursor->touchState)->held)
    return;
  int scale = GetEditorTimelineScale(editor);
  short start = cursor->left50;
  int left = _s32_div_f((start - cursor->x) * scale, TRACK_PIXELS);
  short offset = cursor->left54;
  int touch = *GetTouchHistoryEntry(gTouchInput, cursor->touchIndex);
  short old = editor->areaLeft;
  int right = touch - (start + offset);
  editor->areaLeft = left + _s32_div_f(right * scale, TRACK_PIXELS);
  ClampS16_021eb858(&editor->areaLeft, 0, scale);
  if (editor->areaLeft != old)
    PlaySoundEffect(editor->soundEffects, 219);
  RefreshEditorRangeControls(editor);
  ResetEditorIdleTimer(editor);
}
