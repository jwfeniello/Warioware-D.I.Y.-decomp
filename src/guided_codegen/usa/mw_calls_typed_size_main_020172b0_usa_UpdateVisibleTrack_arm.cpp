/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateVisibleTrack main_020172b0_usa_UpdateVisibleTrack
#define TickTicker target_02017370
/* NAMES END */
struct Track {
  char pad[48];
  int position, origin, unused[2], active;
  char gap[12];
  unsigned char flagA, flagB;
};
extern "C" void TickTicker(Track *);

extern "C" void UpdateVisibleTrack(Track *t) {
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
    TickTicker(t);
  }
}
