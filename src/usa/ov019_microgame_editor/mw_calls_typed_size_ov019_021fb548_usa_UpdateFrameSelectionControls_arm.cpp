/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshArtSpeedButtons ov019_021fb548_usa_UpdateFrameSelectionControls
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
void SetControlVisibility(EditorControl *, int), SetEntryAnimation(EditorControl *, int, int);
}

/* artPlaybackButtons[SPEED_BUTTONS + i] are probably the five art speed
 * buttons; artPlaybackButtons[9] and controlsFF00[10] change with them. */
#define SPEED_BUTTONS 3
#define SPEED_COUNT 5

/* EditorControl.flags bit 7 (CONTROL_BUSY) as a bit-field: setting and
 * clearing it with the mask compiles differently. */
struct ControlBusyBit {
  u8 pad[0x20];
  u8 other : 7, busy : 1;
};

/* Updates artPlaybackPanel for `option`: with option 0 the five buttons
 * artPlaybackButtons[3]-[7] get CONTROL_BUSY (probably disabled),
 * artPlaybackButtons[9] is hidden and controlsFF00[10] shows animation
 * artSpeed + 5; otherwise the buttons lose CONTROL_BUSY, artPlaybackButtons[9]
 * is shown and controlsFF00[10] shows animation artSpeed. */
extern "C" void RefreshArtSpeedButtons(MicrogameEditor *editor) {
  if (!editor->option) {
    for (int i = 0; i < SPEED_COUNT; ++i) {
      EditorControl *button = editor->artPlaybackButtons + (i + SPEED_BUTTONS);
      ((ControlBusyBit *)button)->busy = 1;
    }
    SetControlVisibility(&editor->artPlaybackButtons[9], 0);
    SetEntryAnimation(&editor->controlsFF00[10], 0, editor->artSpeed + SPEED_COUNT);
  } else {
    for (int i = 0; i < SPEED_COUNT; ++i) {
      EditorControl *button = editor->artPlaybackButtons + (i + SPEED_BUTTONS);
      ((ControlBusyBit *)button)->busy = 0;
    }
    SetControlVisibility(&editor->artPlaybackButtons[9], 1);
    SetEntryAnimation(&editor->controlsFF00[10], 0, editor->artSpeed);
  }
}
