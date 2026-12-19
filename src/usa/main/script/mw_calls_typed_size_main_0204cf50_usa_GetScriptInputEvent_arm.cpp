/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DetectSlotUse main_0204cf50_usa_GetScriptInputEvent
/* NAMES END */
typedef unsigned char u8;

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
