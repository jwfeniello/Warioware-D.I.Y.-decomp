typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b34;
void *target_0201d91c(u8 *);
int target_0201e1ac(u8 *, int);
void target_020186dc(u8 *), target_02018744(u8 *, int),
    target_0201896c(u8 *, int, int), target_020199fc(void *, u8 *);
}

extern "C" void ov005_021ff5e0_usa_QueueTransferChannelRequest(u8 *s, int id,
                                                               int x, int y) {
  u8 *config = target_021a2b34;
  void *channel = target_0201d91c(config);
  u8 *item = *(u8 **)(s + 0x28e7c);
  target_020186dc(item + 12);
  target_02018744(item + 12, 0);
  *(int *)(item + 52) = id;
  target_02018744(item + 12, 0);
  *(int *)(item + 56) = 1;
  target_02018744(item + 12, 0);
  *(int *)(item + 60) = 1;
  int value = target_0201e1ac(config, 0);
  target_02018744(item + 12, 0);
  *(int *)(item + 64) = value;
  target_0201896c(item + 12, x, y);
  target_020199fc(channel, item + 12);
}