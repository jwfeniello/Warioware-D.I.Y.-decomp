/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetKeyframeVectorCapacity main_0200db7c_usa_GetKeyframeVectorCapacity
#define str_vector_length_error_020c04f0 target_020c04f0
#define Printf target_020aaedc
#define AbortProgram target_020a78d0
/* NAMES END */
#include "wwdiy/widget.h"
/* A motion's keyframe vector (WidgetMotion.keyframes and the two counts
 * after it). */
struct Vector {
  void *data;
  unsigned size, capacity;
};
extern "C" {
/* The message printed when the vector would grow too large. */
extern char str_vector_length_error_020c04f0[];
void Printf(const char *), AbortProgram();
}

/* The MSL vector growth rule for the keyframe vector: the capacity needed
 * for `extra` more keyframes, at least 1.6 times the current one while it
 * is small and 1.5 times after that, at most MOTION_MAX_KEYFRAMES; aborts
 * when even that is not enough. */
extern "C" int GetKeyframeVectorCapacity(Vector *v, unsigned extra) {
  unsigned capacity = v->capacity;
  if (extra > MOTION_MAX_KEYFRAMES - capacity) {
    Printf(str_vector_length_error_020c04f0);
    AbortProgram();
  }
  if (capacity < MOTION_MAX_KEYFRAMES / 3) {
    unsigned growth = 3 * (capacity + 1) / 5;
    return capacity + *(growth < extra ? &extra : &growth);
  }
  if (capacity < 2 * (MOTION_MAX_KEYFRAMES / 3)) {
    unsigned growth = (capacity + 1) / 2;
    return capacity + *(extra > growth ? &extra : &growth);
  }
  return MOTION_MAX_KEYFRAMES;
}
