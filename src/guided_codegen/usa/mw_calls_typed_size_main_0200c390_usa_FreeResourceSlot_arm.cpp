/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeResourceSlot main_0200c390_usa_FreeResourceSlot
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned char u8;
struct Resources {
  u8 pad[0x2dc];
  void *slots[61];
};
extern "C" void FreeHeapLocked(void *);

extern "C" void FreeResourceSlot(Resources *r, int id) {
  if (id < 0 || id >= 61)
    return;
  if (r->slots[id]) {
    FreeHeapLocked(r->slots[id]);
    r->slots[id] = 0;
  }
}
