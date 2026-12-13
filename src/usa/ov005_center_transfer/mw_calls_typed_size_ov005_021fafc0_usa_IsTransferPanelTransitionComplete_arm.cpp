/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferPanelTransitionComplete ov005_021fafc0_usa_IsTransferPanelTransitionComplete
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  unsigned char low : 3, visible : 1, high : 4;
};
struct Widget {
  u8 padding[20];
  short x;
  u8 more[10];
  Flags flags;
};
struct Entry {
  u8 padding[12];
  short x, y;
};
extern "C" Entry target_02203c80[];

extern "C" int IsTransferPanelTransitionComplete(u8 *s) {
  Entry *entry = target_02203c80 + *(int *)(s + 0x25fc);
  if (!s[0x261d]) {
    Widget *widget = (Widget *)(s + 0x307c);
    if (widget->flags.visible && entry->x != widget->x)
      return 0;
  }
  return *(int *)(s + 0x260c) > 0x100000;
}
