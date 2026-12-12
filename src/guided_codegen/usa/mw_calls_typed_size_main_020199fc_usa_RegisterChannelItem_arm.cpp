/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RegisterChannelItem main_020199fc_usa_RegisterChannelItem
#define MemCopyWrapper target_0201856c
#define GetActiveChannelMask_0201996c target_0201996c
#define SetChannelSlotMode target_02018774
/* NAMES END */
struct Item {
  char pad[4];
  int state;
  char gap[20];
  int status, other;
  unsigned mask, type;
};
struct Manager {
  char pad[5600];
  Item *items[16];
};
extern "C" {
void MemCopyWrapper(int);
unsigned GetActiveChannelMask_0201996c(Manager *, int);
void SetChannelSlotMode(Item *, int);
}

extern "C" int RegisterChannelItem(Manager *s, Item *item) {
  if (!item)
    MemCopyWrapper(1329);
  if (item->state)
    MemCopyWrapper(1330);
  if (item != (Item *)((char *)s + 0x8f4) &&
      item != (Item *)((char *)s + 0x944) && item->type > 12)
    MemCopyWrapper(1333);
  for (int i = 0; i < 16; ++i)
    if (s->items[i] == item)
      return 0;
  {
    int i = 0;
    for (;;) {
      for (; i < 16; ++i) {
        if (!s->items[i])
          break;
      }
      int j;
      for (j = i + 1; j < 16; ++j) {
        if (s->items[j]) {
          s->items[i] = s->items[j];
          s->items[j] = 0;
          break;
        }
      }
      if (j >= 16)
        break;
    }
  }
  item->mask |= ~GetActiveChannelMask_0201996c(s, 0);
  for (int i = 0; i < 16; ++i)
    if (!s->items[i]) {
      s->items[i] = item;
      item->status = 256;
      SetChannelSlotMode(item, 1);
      return 1;
    }
  MemCopyWrapper(1385);
  return 0;
}
