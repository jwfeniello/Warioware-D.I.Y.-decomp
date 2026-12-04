typedef unsigned char u8;
struct Frame {
  unsigned short time;
  u8 rest[10];
};
struct Track {
  int position;
  int other;
  struct {
    u8 reverse : 1;
  } flags;
  u8 reserved[23];
  Frame *frames;
  unsigned count;
};
extern "C" void target_0200cdc4(Track *, int);

extern "C" void main_0200d420_usa_AdvanceTrackToMidpoint(Track *t) {
  int middle = (t->frames[t->count - 1].time << 12) / 2;
  if (t->flags.reverse) {
    if (t->position > middle)
      target_0200cdc4(t, t->position - middle);
  } else if (t->position < middle)
    target_0200cdc4(t, middle - t->position);
}