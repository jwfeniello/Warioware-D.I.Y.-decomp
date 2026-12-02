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
void target_0201856c(int);
unsigned target_0201996c(Manager *, int);
void target_02018774(Item *, int);
}

extern "C" int main_020199fc_usa_RegisterChannelItem(Manager *s, Item *item) {
  if (!item)
    target_0201856c(1329);
  if (item->state)
    target_0201856c(1330);
  if (item != (Item *)((char *)s + 0x8f4) &&
      item != (Item *)((char *)s + 0x944) && item->type > 12)
    target_0201856c(1333);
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
      s->items[i] = item;
      item->status = 256;
      target_02018774(item, 1);
      return 1;
    }
  target_0201856c(1385);
  return 0;
}
