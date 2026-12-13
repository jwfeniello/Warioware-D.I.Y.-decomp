/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRecordDjDisc ov027_021e0740_usa_BeginTouchDialInput
#define SetEntryAnimation target_02011960
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define FX_Atan2Idx target_0208fa18
#define InitTempoTiming target_020346e8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/record_dj.h"
typedef unsigned short u16;
extern "C" {
extern u8 gTouchInput[];
u16 *GetTouchPosition(u8 *);
u16 FX_Atan2Idx(int, int);
void SetEntryAnimation(void *, int, int), InitTempoTiming(MusicTiming *, int);
}

/* Press handler of the disc (RECORD_DJ_CB_PRESS_DISC). A touch on its
 * centre restarts the current pattern and shows the centre and the labels
 * pressed. Elsewhere it starts a scratch: the disc follows the stylus
 * (RECORD_DJ_CB_DRAG_DISC) until it is lifted (RECORD_DJ_CB_RELEASE_DISC). */
extern "C" void PressRecordDjDisc(RecordDj *dj, RecordDjSprite *disc) {
  int x = GetTouchPosition(gTouchInput)[0] - RECORD_DJ_DISC_X;
  int y = GetTouchPosition(gTouchInput)[1] - RECORD_DJ_DISC_Y;
  if (x * x + y * y < RECORD_DJ_DISC_CENTER_RADIUS * RECORD_DJ_DISC_CENTER_RADIUS) {
    SetEntryAnimation(&dj->controls[RECORD_DJ_DISC_CENTER], 0, 1);
    SetEntryAnimation(&dj->controls[RECORD_DJ_LABEL], 0, dj->pattern * 2 + 1);
    SetEntryAnimation(&dj->controls[RECORD_DJ_NEXT_LABEL], 0, dj->pattern * 2 + 1);
    InitTempoTiming(&dj->timing, dj->pattern * MUSIC_STEPS);
  } else {
    RECORD_DJ_SET_CALLBACK(disc->release, RECORD_DJ_CB_RELEASE_DISC);
    RECORD_DJ_SET_CALLBACK(disc->step, RECORD_DJ_CB_DRAG_DISC);
    dj->scratching = 1;
    dj->touchAngle = FX_Atan2Idx(y, x);
  }
}
