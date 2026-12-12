/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScaleDegreeForPitch ov018_021fadf0_usa_GetScaleDegreeForPitch
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
extern "C" s8 target_02200504[][7];

extern "C" int GetScaleDegreeForPitch(u8 *s, int pitch) {
  s8 *scale = target_02200504[s[0x350e]];
  int rel = pitch - (*(s8 **)(s + 0x3560))[2];
  for (;;) {
    int note = rel;
    while (note >= 12)
      note -= 12;
    while (note < 0)
      note += 12;
    for (int i = 0; i < 7; i++)
      if (note == scale[i])
        return (u8)(i + 1);
    if (note - 1 == scale[6])
      return 7;
    if (note - 1 == scale[5])
      return 6;
    for (int i = 0; i < 7; i++)
      if (note <= scale[i])
        return (u8)(i + 1);
    s8 *next = target_02200504[s[0x3510]];
    if (scale != next) {
      scale = next;
      continue;
    }
    return 0;
  }
}
