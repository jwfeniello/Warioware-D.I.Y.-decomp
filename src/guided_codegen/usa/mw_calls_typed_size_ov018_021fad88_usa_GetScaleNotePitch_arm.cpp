/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScaleNotePitch ov018_021fad88_usa_GetScaleNotePitch
#define GetScaleDegreeForPitch target_021fadf0
/* NAMES END */
typedef signed char s8;
typedef unsigned char u8;
extern "C" {
extern const s8 target_02200504[][7];
int GetScaleDegreeForPitch(u8 *, int);
}

extern "C" int GetScaleNotePitch(u8 *scene, int n,
                                                    int delta) {
  int key = GetScaleDegreeForPitch(scene, n);
  int total = key + delta;
  const s8 *bank = *(s8 **)(scene + 0x3560);
  int root = bank[2];
  const s8 *scale = target_02200504[scene[0x350e]];
  key = total - 2;
  int offset = 0;
  while (key >= 7) {
    key -= 7;
    offset += 12;
  }
  return (s8)(offset + (root + scale[key]));
}
