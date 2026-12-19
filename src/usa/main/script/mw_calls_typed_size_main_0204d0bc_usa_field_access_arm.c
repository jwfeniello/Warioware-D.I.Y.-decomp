/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveHandToNextTouch main_0204d0bc_usa_field_access
#define GetTouchPosition target_020059b4
#define MoveDisplayObjectTo target_0200f084
#define gTouchInput target_020c97d8
/* NAMES END */
#include "wwdiy/event_script.h"
#include "wwdiy/system.h"

TouchSample *GetTouchPosition(TouchInput *touch);
void MoveDisplayObjectTo(MenuSprite *object, short x, short y, unsigned short frames, unsigned char curve);

#define SUB_SCREEN_Y 192               /* the touch screen starts at y 192 for the hand */
#define PEN_DOWN(sample) (*(unsigned short *)(sample)->rest)
/* Word 0xF4 of the hand, cleared while it moves (EventProc.control120). */
#define HAND_WORD_F4(hand) (*(int *)((unsigned char *)(hand) + 0xF4))

/* Sends the pointing hand to where the pen touches next in the recording that
 * plays, so that it gets there just in time. Nothing when the pen does not
 * touch again. The recording is proc->heap308, unknownE0 samples long, of
 * which unknownDC are played a frame. */
void MoveHandToNextTouch(EventProc *proc)
{
  TouchSample *sample;
  unsigned short frames;

  if (proc->control120 != 0) {
    sample = GetTouchPosition(&gTouchInput);
    frames = 1;
    while (sample != 0) {
      if (PEN_DOWN(sample) != 0) {
        HAND_WORD_F4(proc->control120) = 0;
        MoveDisplayObjectTo(proc->control120, sample->x, sample->y + SUB_SCREEN_Y, frames, 1);
        return;
      }
      sample += proc->unknownDC;
      ++frames;
      if (sample >= (TouchSample *)proc->heap308 + proc->unknownE0)
        return;
    }
  }
}
