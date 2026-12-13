/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EvaluateAnimationCurve main_0200cb10_usa_EvaluateAnimationCurve
#define InterpolateQuadratic target_0200c4e8
#define CubicInterpolate target_0200c51c
#define InterpolateCosineEnvelope target_0200c574
#define InterpolateSquaredPhaseEnvelope target_0200c614
#define EvaluateCubicCurve target_0200c6c0
#define EvaluateFloatCurveSegment target_0200c734
#define InterpolateBounceOut target_0200c8a8
#define InterpolateQuadraticInOut target_0200ca50
#define InterpolateCubicInOut target_0200cab0
/* NAMES END */
#include "wwdiy/widget.h"
extern "C" {
int InterpolateQuadratic(int, int, int, int, int);
int CubicInterpolate(int, int, int, int, int);
int InterpolateCosineEnvelope(int, int, int, int, int);
int InterpolateSquaredPhaseEnvelope(int, int, int, int, int);
int EvaluateCubicCurve(int, int, int, int, int);
int EvaluateFloatCurveSegment(int, int, int, int, int);
int InterpolateBounceOut(int, int, int, int, int);
int InterpolateQuadraticInOut(int, int, int, int, int);
int InterpolateCubicInOut(int, int, int, int, int);
}

/* The value of a motion curve (enum MotionCurve) at time `x` of [start,
 * end], going from `first` to `last`; 0 for an unknown curve. The ease-out
 * curves run the ease-in ones backwards. */
extern "C" int EvaluateAnimationCurve(int curve, int x, int start,
                                      int end, int first, int last) {
  switch (curve) {
  case MOTION_CURVE_HOLD:
    return first;
  case MOTION_CURVE_LINEAR:
    return first + (long long)(last - first) * (x - start) / (end - start);
  case MOTION_CURVE_EASE_IN:
    return InterpolateQuadratic(x, start, end, first, last);
  case MOTION_CURVE_EASE_IN_CUBIC:
    return CubicInterpolate(x, start, end, first, last);
  case MOTION_CURVE_EASE_OUT:
    return InterpolateQuadratic(end - (x - start), start, end, last, first);
  case MOTION_CURVE_EASE_OUT_CUBIC:
    return CubicInterpolate(end - (x - start), start, end, last, first);
  case MOTION_CURVE_WOBBLE:
    return InterpolateCosineEnvelope(x, start, end, first, last);
  case MOTION_CURVE_WOBBLE_FAST:
    return InterpolateSquaredPhaseEnvelope(x, start, end, first, last);
  case MOTION_CURVE_OVERSHOOT:
    return EvaluateCubicCurve(x, start, end, first, last);
  case MOTION_CURVE_9:
    return EvaluateFloatCurveSegment(x, start, end, first, last);
  case MOTION_CURVE_BOUNCE:
    return InterpolateBounceOut(x, start, end, first, last);
  case MOTION_CURVE_EASE_IN_OUT:
    return InterpolateQuadraticInOut(x, start, end, first, last);
  case MOTION_CURVE_EASE_IN_OUT_CUBIC:
    return InterpolateCubicInOut(x, start, end, first, last);
  }
  return 0;
}
