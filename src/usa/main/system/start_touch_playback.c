#include "wwdiy/system.h"
typedef unsigned int u32;
typedef unsigned short u16;

/* Starts playing back `count` recorded touch samples in place of the
 * touch input, after moving each by (dx, dy). `loop` is stored in
 * samplesPerFrame (probably whether it repeats). */
void StartTouchPlayback(TouchInput *touch, TouchSample *samples, int count, int loop, int dx, int dy)
{
  int i;

  for ( i = 0; i < count; ++i )
  {
    samples[i].x += dx;
    samples[i].y += dy;
  }
  touch->playback = samples;
  touch->playbackPosition = 0;
  touch->playbackLength = count;
  touch->samplesPerFrame = loop;
  touch->playing = 1;
}
