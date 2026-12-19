/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyWidgetWaveOffsets main_020121c8_usa_ApplyWidgetWaveOffsets
#define SetMotionOffset target_0200e560
#define TickDisplayContainer target_0200fef8
#define ChildVectorRBegin target_0200ffb8
#define GetChildrenREnd target_02010028
#define IteratorNotEqual_0200ffa0 target_0200ffa0
#define DereferenceChildReverseIterator target_0200fff4
#define ChildReverseIteratorPostIncrement target_02010008
/* NAMES END */
#include "wwdiy/display.h"
extern "C" {
void TickDisplayContainer(DisplayMessage *message, int delta);
void SetMotionOffset(DisplayObject *object, int x, int y);
void ChildVectorRBegin(DisplayReverseIterator *it, DisplayChildVector *children);
void GetChildrenREnd(DisplayReverseIterator *it, DisplayChildVector *children);
int IteratorNotEqual_0200ffa0(DisplayReverseIterator *a, DisplayReverseIterator *b);
DisplayObject **DereferenceChildReverseIterator(DisplayReverseIterator *it);
void ChildReverseIteratorPostIncrement(DisplayReverseIterator *previous, DisplayReverseIterator *it, int postfix);
}
/* The wave: DISPLAY_WAVE_STEPS (x, y) offsets (data_020b755c). */
#define gMessageWaveOffsets target_020b755c
extern "C" signed char gMessageWaveOffsets[DISPLAY_WAVE_STEPS][2];

/* CActiveMessage's TICK (vtable slot 4): ticks the container and its
 * characters; with DISPLAY_MESSAGE_WAVE, sets each character's animation
 * offset (SetMotionOffset writes motionX/motionY) to an entry of the
 * wave table picked by the timer, two entries further for each character,
 * so the text ripples. */
extern "C" void ApplyWidgetWaveOffsets(DisplayMessage *message, int delta) {
  TickDisplayContainer(message, delta);
  int step = (message->container.object.timer / 4096) & (DISPLAY_WAVE_STEPS - 1);
  if (message->effect == DISPLAY_MESSAGE_WAVE) {
    DisplayReverseIterator it, previous, end;
    ChildVectorRBegin(&it, &message->container.children);
    while ((GetChildrenREnd(&end, &message->container.children), IteratorNotEqual_0200ffa0(&it, &end))) {
      DisplayObject *child = *DereferenceChildReverseIterator(&it);
      SetMotionOffset(child, gMessageWaveOffsets[step][0], gMessageWaveOffsets[step][1]);
      step = (step + 2) & (DISPLAY_WAVE_STEPS - 1);
      ChildReverseIteratorPostIncrement(&previous, &it, 0);
    }
  }
}
