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

extern "C" int EvaluateAnimationCurve(int mode, int x,
                                                        int start, int end,
                                                        int first, int last) {
  switch (mode) {
  case 0:
    return first;
  case 1:
    return first + (long long)(last - first) * (x - start) / (end - start);
  case 2:
    return InterpolateQuadratic(x, start, end, first, last);
  case 3:
    return CubicInterpolate(x, start, end, first, last);
  case 4:
    return InterpolateQuadratic(end - (x - start), start, end, last, first);
  case 5:
    return CubicInterpolate(end - (x - start), start, end, last, first);
  case 6:
    return InterpolateCosineEnvelope(x, start, end, first, last);
  case 7:
    return InterpolateSquaredPhaseEnvelope(x, start, end, first, last);
  case 8:
    return EvaluateCubicCurve(x, start, end, first, last);
  case 9:
    return EvaluateFloatCurveSegment(x, start, end, first, last);
  case 10:
    return InterpolateBounceOut(x, start, end, first, last);
  case 11:
    return InterpolateQuadraticInOut(x, start, end, first, last);
  case 12:
    return InterpolateCubicInOut(x, start, end, first, last);
  }
  return 0;
}
