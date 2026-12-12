/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuListEntrySprites ov009_021e0bc0_usa_RefreshMenuListEntrySprites
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define CopyTilesWithDefault target_01ff87cc
#define SetEntryAnimation target_02011960
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 before[200], animation[168];
};
extern "C" {
extern u8 target_021a2d24[];
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(u8 *, short),
    CopyTilesWithDefault(u8 *, int, int), SetEntryAnimation(Widget *, int, int);
int GetSpriteTileNumber(u8 *);
}
struct Grid {
  u8 before[0x2568], records[128][40], gap[0x3f08 - 0x2568 - 128 * 40];
  Widget items[80];
};

extern "C" void RefreshMenuListEntrySprites(u8 *s) {
  int offset = *(int *)(s + 0x11264);
  int page = offset / 171;
  if (offset > 16)
    SetControlVisibility(s + 0xd110, 0);
  else
    SetControlVisibility(s + 0xd110, 1);
  if (*(int *)(s + 0x11264) < (*(int *)(s + 0x11258) - 7) * 19 - 16)
    SetControlVisibility(s + 0xd280, 0);
  else
    SetControlVisibility(s + 0xd280, 1);
  for (int i = 0; i < 20; i++) {
    int index = i + page * 9;
    if (i > 15 || index >= *(int *)(s + 0x11258)) {
      SetControlVisibility(&((Widget *)(s + 0x3f08))[i + 0], 0);
      SetControlVisibility(&((Widget *)(s + 0x3f08))[i + 20], 0);
      SetControlVisibility(&((Widget *)(s + 0x3f08))[i + 40], 0);
      SetControlVisibility(&((Widget *)(s + 0x3f08))[i + 60], 0);
    } else if (index < 128) {
      int record = target_021a2d24[index + 0x2b31];
      Widget *icon = &((Widget *)(s + 0x3f08))[i];
      CopyTilesWithDefault(s + 0x2568 + record * 40, 24,
                      GetSpriteTileNumber(icon->animation) * 128);
      SetControlVisibility(icon, 1);
      Widget *number = &((Widget *)(s + 0x3f08))[i + 20];
      SetControlVisibility(number, 1);
      SetSpriteAnimationIndex(number->animation, index + 33);
      Widget *state = &((Widget *)(s + 0x3f08))[i + 40];
      SetControlVisibility(state, 1);
      if (s[record + 0x24e8]) {
        SetEntryAnimation(state, 0, *(int *)(s + record * 4 + 0x3968));
        if (s[record + 0x3b68])
          SetControlVisibility(&((Widget *)(s + 0x3f08))[i + 60], 1);
        else
          SetControlVisibility(&((Widget *)(s + 0x3f08))[i + 60], 0);
      }
    }
  }
}
