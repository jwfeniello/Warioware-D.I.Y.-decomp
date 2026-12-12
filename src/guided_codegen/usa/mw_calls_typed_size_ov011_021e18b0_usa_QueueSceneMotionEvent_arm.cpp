/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueSceneMotionEvent ov011_021e18b0_usa_QueueSceneMotionEvent
/* NAMES END */
typedef unsigned char u8;
struct Slot {
  int state, timer;
  u8 data[76];
};
struct Event {
  u8 active, pad[3];
  int x, y, frame;
};
struct Events {
  u8 before[0x14b94];
  Event entries[6];
};
struct EntryRegion {
  u8 before[0xb94];
  Event event;
};

extern "C" void QueueSceneMotionEvent(u8 *s, int x, int y) {
  for (int i = 0; i < 6; i++) {
    u8 *p = s + i * 16;
    if (p[0x14b94])
      continue;
    p[0x14b94] = 1;
    *(int *)(p + 0x14b98) = x;
    *(int *)(p + 0x14b9c) = y;
    *(int *)(p + 0x14ba0) = 0;
    return;
  }
}
