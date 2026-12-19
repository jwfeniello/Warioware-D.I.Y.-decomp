/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTvTimelinePicture ov026_021ebc74_usa_SelectTimedEntry
/* NAMES END */
#include "wwdiy/tv_stage.h"

/* The picture a timeline shows at a tick. After the last step the timeline
 * goes on at step loopFrom. The first argument is the stage, unused. */
extern "C" int GetTvTimelinePicture(TvStage *, int tick, const TvTimelineStep *steps, int count,
                                int loopFrom) {
  int index = 0;
  for (;;) {
    const TvTimelineStep *step = steps + index;
    tick -= step->duration;
    if (tick <= 0)
      return step->picture;
    if (++index >= count)
      index = loopFrom;
  }
}
