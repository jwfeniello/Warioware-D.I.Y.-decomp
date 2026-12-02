typedef unsigned char u8;
typedef signed char s8;
extern "C" {
extern u8 target_0219f920[];
void target_02006f38(void *, int, int);
}
struct Preview {
  u8 header[24];
  s8 slots[2];
  u8 pad[0x28b08 - 26], dirty;
};

extern "C" void main_0202c408_usa_TogglePreviewSlot(Preview *p, int index) {
  s8 state = !p->slots[index];
  ((Preview *)((u8 *)p + index))->slots[0] = state;
  p->dirty = 1;
  target_02006f38(target_0219f920, ((index * 2 + state) << 16) + 0x20000,
                  0x10000);
}
