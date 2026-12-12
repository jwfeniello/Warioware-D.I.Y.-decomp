/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceSceneFrame main_02027c88_usa_AdvanceSceneFrame
/* NAMES END */
typedef unsigned char u8;
struct Controller {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void tick();
  u8 pad[12];
  u8 *driver;
  u8 reserved[4];
  unsigned frames;
  u8 countFrames;
};
static inline u8 *frame(Controller *c) { return (u8 *)c + (*(int **)c)[-3]; }

extern "C" void AdvanceSceneFrame(Controller *c,
                                                    unsigned delta) {
  if (frame(c)[20])
    return;
  if (c->countFrames)
    c->frames++;
  *(unsigned *)(frame(c) + 28) = delta;
  u8 *f = frame(c);
  *(unsigned *)(f + 24) += *(unsigned *)(f + 28);
  c->tick();
  *(void **)(frame(c) + 32) = *(void **)(c->driver + 32);
}
