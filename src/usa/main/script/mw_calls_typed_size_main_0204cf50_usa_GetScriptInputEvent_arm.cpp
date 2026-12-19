/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DetectSlotUse main_0204cf50_usa_GetScriptInputEvent
/* NAMES END */
typedef unsigned char u8;

/* Decides whether the control in a slot was used this frame: returns `onRepeat`,
 * `onPress` or `onRelease`, or 0. `held` is whether the pen is down, `active`
 * whether it is on the control, `repeat` whether it went down this frame and
 * `release` whether it went up.
 *   - the pen goes down on the control: onRepeat (the usual use),
 *   - the pen was down already and slides onto it: onPress,
 *   - it is lifted from the control it went down on: onRelease.
 * `seen` (the pen was down), `prior` (on the control) and `repeated` (it went down
 * there) remember the frame before. The callers pass 1 for the uses that count. */
extern "C" int DetectSlotUse(
    void *context, int held, u8 active, int repeat, u8 release, u8 *seen,
    u8 *prior, u8 *repeated, u8 onRepeat, u8 onPress, u8 onRelease) {
  u8 result = 0;
  if (held) {
    if (active) {
      if (repeat) {
        *repeated = 1;
        result = onRepeat;
      } else if (!*prior) {
        if (*seen)
          result = onPress;
      }
    }
    *prior = active;
    *seen = 1;
  } else {
    if (*prior && *repeated && release)
      result = onRelease;
    *prior = 0;
    *repeated = 0;
    *seen = 0;
  }
  return result;
}
