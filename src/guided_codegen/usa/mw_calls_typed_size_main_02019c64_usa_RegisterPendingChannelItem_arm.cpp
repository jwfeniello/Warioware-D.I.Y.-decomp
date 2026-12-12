/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RegisterPendingChannelItem main_02019c64_usa_RegisterPendingChannelItem
#define MemCopyWrapper target_0201856c
#define SetChannelSlotMode target_02018774
#define SetChannelStateActive target_020187e4
#define GetActiveChannelMask_0201996c target_0201996c
#define QueueOpenChannelRecord target_0201bbc4
/* NAMES END */
struct Item {
  char pad[4];
  int state;
  char gap[20];
  int status, other;
  unsigned mask, type, channel;
};
struct Manager {
  char pad[5844];
  Item *items[16];
};
extern "C" {
void MemCopyWrapper(int);
unsigned GetActiveChannelMask_0201996c(Manager *, int);
void SetChannelSlotMode(Item *, int);
}

extern "C" {
void SetChannelStateActive(Item *);
void QueueOpenChannelRecord(Manager *, Item *);
}

extern "C" int RegisterPendingChannelItem(Manager *s,
                                                            Item *item) {
  if (!item)
    MemCopyWrapper(1448);
  if (item->state)
    MemCopyWrapper(1449);
  if (item->type > 12)
    MemCopyWrapper(1452);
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
      if (item->mask & (1u << item->channel)) {
        SetChannelSlotMode(item, 1);
        SetChannelStateActive(item);
        SetChannelSlotMode(item, 0);
      } else {
        QueueOpenChannelRecord(s, item);
        SetChannelSlotMode(item, 1);
        SetChannelStateActive(item);
        s->items[i] = item;
      }
      return 1;
    }
  MemCopyWrapper(1524);
  return 0;
}
