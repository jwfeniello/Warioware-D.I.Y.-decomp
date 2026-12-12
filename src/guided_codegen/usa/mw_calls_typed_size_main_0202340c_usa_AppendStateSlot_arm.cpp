/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AppendStateSlot main_0202340c_usa_AppendStateSlot
#define SetConnectionState target_020239dc
/* NAMES END */
struct State {
  char pad[3872];
  int slots[16];
};
extern "C" void SetConnectionState(State *, int, int);

extern "C" void AppendStateSlot(State *s, int value) {
  for (int i = 0; i < 16; ++i) {
    if (s->slots[i] == 3) {
      s->slots[i] = value;
      if (i + 1 < 16)
        s->slots[i + 1] = 3;
      return;
    }
  }
  SetConnectionState(s, 5, 3750);
}
