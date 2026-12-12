/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneCenteringVelocity ov011_021e1f7c_usa_SetSceneCenteringVelocity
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

extern "C" void SetSceneCenteringVelocity(u8 *s, int i) {
  u8 *p = s + 84 * i;
  int x = *(int *)(p + 0x14974) - 128;
  int y = *(int *)(p + 0x14978) - 104;
  *(int *)(s + 0x14b74) = -(x * 4096) / 8;
  *(int *)(s + 0x14b78) = -(y * 4096) / 8;
}
