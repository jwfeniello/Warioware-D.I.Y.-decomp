typedef unsigned char u8;
struct ControlFlags {
  u8 active : 1;
};
extern "C" {
extern u8 *target_021cb850;
extern int target_021a2ba4;
int target_02031458(u8 *, int, int), target_02031408(u8 *, int),
    target_021ff77c(u8 *), target_02030b3c(u8 *, int, int);
unsigned target_02031200(u8 *, int, int), target_0203135c(u8 *),
    target_0203127c(u8 *, int);
void target_02011960(u8 *, int, int), target_0200ea20(u8 *, int),
    target_021ff690(u8 *);
}

extern "C" void ov017_021fe5a8_usa_RefreshObjectAnimationControls(u8 *s) {
  u8 **const game = &target_021cb850;
  ((ControlFlags *)(s + 10108))->active = 1;
  ((ControlFlags *)(s + 12684))->active = 0;
  ((ControlFlags *)(s + 13052))->active = 0;
  ((ControlFlags *)(s + 13420))->active = 0;
  if (target_02031458(*game, target_021a2ba4, *(int *)(s + 0xfbd0))) {
    ((ControlFlags *)(s + 10476))->active = 1;
    ((ControlFlags *)(s + 10844))->active = 0;
    ((ControlFlags *)(s + 11212))->active = 1;
    ((ControlFlags *)(s + 11580))->active =
        target_02031408(*game, target_021a2ba4) >= 2;
    ((ControlFlags *)(s + 11948))->active = 1;
    ((ControlFlags *)(s + 12316))->active =
        target_02031408(*game, target_021a2ba4) == 1;
    target_02011960(s + 0x2ff0, 0,
                    target_02031408(*game, target_021a2ba4) == 1 ? 0 : 2);
    int enabled = target_02031408(*game, target_021a2ba4) != 4;
    if (enabled)
      enabled = !target_021ff77c(s);
    target_0200ea20(s + 0x2ba0, enabled);
    {
      u8 *data = *game;
      unsigned cost =
          target_02031200(data, target_021a2ba4, *(int *)(s + 0xfbd0));
      int available = cost <= target_0203135c(data);
      target_02011960(s + 11168, 0, available ? 0 : 2);
    }
    target_02011960(
        s + 0x2d10, 0,
        target_02030b3c(*game, target_021a2ba4, *(int *)(s + 0xfbd0)) ? 2 : 0);
  } else {
    ((ControlFlags *)(s + 10476))->active = 0;
    ((ControlFlags *)(s + 10844))->active = 1;
    ((ControlFlags *)(s + 11212))->active = 0;
    ((ControlFlags *)(s + 11580))->active = 0;
    ((ControlFlags *)(s + 11948))->active = 0;
    ((ControlFlags *)(s + 12316))->active = 1;
    {
      u8 *data = *game;
      unsigned cost = target_0203127c(data, target_021a2ba4);
      int available = cost <= target_0203135c(data);
      target_02011960(s + 10800, 0, available ? 0 : 2);
    }
    {
      u8 *data = *game;
      unsigned cost = target_0203127c(data, target_021a2ba4);
      int available = cost <= target_0203135c(data);
      target_02011960(s + 12272, 0, available ? 0 : 2);
    }
  }
  target_021ff690(s);
}
