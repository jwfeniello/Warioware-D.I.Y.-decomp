typedef unsigned char u8;
struct Resources {
  u8 pad[0x2dc];
  void *slots[61];
};
extern "C" void target_0200274c(void *);

extern "C" void main_0200c390_usa_FreeResourceSlot(Resources *r, int id) {
  if (id < 0 || id >= 61)
    return;
  if (r->slots[id]) {
    target_0200274c(r->slots[id]);
    r->slots[id] = 0;
  }
}
