/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneMotionSlots ov011_021e14b8_usa_ResetSceneMotionSlots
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

extern "C" void ResetSceneMotionSlots(u8 *s) {
  for (int i = 0; i < 6; i++) {
    Slot *slot = (Slot *)(s + 0x1496c + i * 84);
    if (slot->state != 3) {
      slot->state = 3;
      slot->timer = 0;
    }
  }
}
