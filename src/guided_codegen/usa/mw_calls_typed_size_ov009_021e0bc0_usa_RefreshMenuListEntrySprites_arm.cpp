typedef unsigned char u8;
struct Widget {
  u8 before[200], animation[168];
};
extern "C" {
extern u8 target_021a2d24[];
void target_0200ea20(void *, int), target_0200aa2c(u8 *, short),
    target_01ff87cc(u8 *, int, int), target_02011960(Widget *, int, int);
int target_0200aa84(u8 *);
}
struct Grid {
  u8 before[0x2568], records[128][40], gap[0x3f08 - 0x2568 - 128 * 40];
  Widget items[80];
};

extern "C" void ov009_021e0bc0_usa_RefreshMenuListEntrySprites(u8 *s) {
  int offset = *(int *)(s + 0x11264);
  int page = offset / 171;
  if (offset > 16)
    target_0200ea20(s + 0xd110, 0);
  else
    target_0200ea20(s + 0xd110, 1);
  if (*(int *)(s + 0x11264) < (*(int *)(s + 0x11258) - 7) * 19 - 16)
    target_0200ea20(s + 0xd280, 0);
  else
    target_0200ea20(s + 0xd280, 1);
  for (int i = 0; i < 20; i++) {
    int index = i + page * 9;
    if (i > 15 || index >= *(int *)(s + 0x11258)) {
      target_0200ea20(&((Widget *)(s + 0x3f08))[i + 0], 0);
      target_0200ea20(&((Widget *)(s + 0x3f08))[i + 20], 0);
      target_0200ea20(&((Widget *)(s + 0x3f08))[i + 40], 0);
      target_0200ea20(&((Widget *)(s + 0x3f08))[i + 60], 0);
    } else if (index < 128) {
      int record = target_021a2d24[index + 0x2b31];
      Widget *icon = &((Widget *)(s + 0x3f08))[i];
      target_01ff87cc(s + 0x2568 + record * 40, 24,
                      target_0200aa84(icon->animation) * 128);
      target_0200ea20(icon, 1);
      Widget *number = &((Widget *)(s + 0x3f08))[i + 20];
      target_0200ea20(number, 1);
      target_0200aa2c(number->animation, index + 33);
      Widget *state = &((Widget *)(s + 0x3f08))[i + 40];
      target_0200ea20(state, 1);
      if (s[record + 0x24e8]) {
        target_02011960(state, 0, *(int *)(s + record * 4 + 0x3968));
        if (s[record + 0x3b68])
          target_0200ea20(&((Widget *)(s + 0x3f08))[i + 60], 1);
        else
          target_0200ea20(&((Widget *)(s + 0x3f08))[i + 60], 0);
      }
    }
  }
}
