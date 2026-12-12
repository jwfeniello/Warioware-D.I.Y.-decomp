/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceTrackToMidpoint main_0200d420_usa_AdvanceTrackToMidpoint
#define AdvanceKeyframes target_0200cdc4
/* NAMES END */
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
extern "C" void AdvanceKeyframes(Track *, int);

extern "C" void AdvanceTrackToMidpoint(Track *t) {
  int middle = (t->frames[t->count - 1].time << 12) / 2;
  if (t->flags.reverse) {
    if (t->position > middle)
      AdvanceKeyframes(t, t->position - middle);
  } else if (t->position < middle)
    AdvanceKeyframes(t, middle - t->position);
}