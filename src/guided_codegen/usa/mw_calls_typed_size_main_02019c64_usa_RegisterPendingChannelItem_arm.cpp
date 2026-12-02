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
void target_0201856c(int);
unsigned target_0201996c(Manager *, int);
void target_02018774(Item *, int);
}

extern "C" {
void target_020187e4(Item *);
void target_0201bbc4(Manager *, Item *);
}

extern "C" int main_02019c64_usa_RegisterPendingChannelItem(Manager *s,
                                                            Item *item) {
  if (!item)
    target_0201856c(1448);
  if (item->state)
    target_0201856c(1449);
  if (item->type > 12)
    target_0201856c(1452);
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
  item->mask |= ~target_0201996c(s, 0);
  for (int i = 0; i < 16; ++i)
    if (!s->items[i]) {
      if (item->mask & (1u << item->channel)) {
        target_02018774(item, 1);
        target_020187e4(item);
        target_02018774(item, 0);
      } else {
        target_0201bbc4(s, item);
        target_02018774(item, 1);
        target_020187e4(item);
        s->items[i] = item;
      }
      return 1;
    }
  target_0201856c(1524);
  return 0;
}
