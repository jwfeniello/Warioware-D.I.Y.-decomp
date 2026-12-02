struct Track {
  char pad[48];
  int position, origin, unused[2], active;
  char gap[12];
  unsigned char flagA, flagB;
};
extern "C" void target_02017370(Track *);

extern "C" void main_020172b0_usa_UpdateVisibleTrack(Track *t) {
  if (!t->active)
    return;
  if (!t->flagA && t->flagB)
    return;
  for (;;) {
    int x = t->position / 4096 + 288 - t->origin;
    while (x > 0)
      x -= 512;
    while (x < 0)
      x += 512;
    if (x >= 256)
      return;
    target_02017370(t);
  }
}
