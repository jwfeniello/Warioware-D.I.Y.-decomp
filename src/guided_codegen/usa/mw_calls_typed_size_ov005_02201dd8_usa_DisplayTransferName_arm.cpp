/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayTransferName ov005_02201dd8_usa_DisplayTransferName
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawSceneText_021fc840 target_021fc840
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a2d5f[];
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, short),
    DrawSceneText_021fc840(u8 *, const char *);
}

extern "C" void DisplayTransferName(u8 *s, int useName) {
  const char *name = 0;
  if (*(int *)(s + 0x25e4) != 2) {
    SetControlVisibility(s + 0x45b4, 1);
    SetSpriteAnimationIndex(s + 0x467c, useName ? 121 : 122);
    name =
        useName ? (const char *)target_021a2d5f : *(const char **)(s + 0x39fb0);
  }
  DrawSceneText_021fc840(s, name);
}
