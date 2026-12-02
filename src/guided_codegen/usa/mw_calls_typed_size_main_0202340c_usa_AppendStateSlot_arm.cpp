struct State {
  char pad[3872];
  int slots[16];
};
extern "C" void target_020239dc(State *, int, int);

extern "C" void main_0202340c_usa_AppendStateSlot(State *s, int value) {
  for (int i = 0; i < 16; ++i) {
    if (s->slots[i] == 3) {
      s->slots[i] = value;
      if (i + 1 < 16)
        s->slots[i + 1] = 3;
      return;
    }
  }
  target_020239dc(s, 5, 3750);
}
