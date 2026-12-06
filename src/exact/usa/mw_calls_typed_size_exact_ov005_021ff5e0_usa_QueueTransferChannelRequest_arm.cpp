typedef unsigned char u8;
struct Sub { u8 pad[40]; int id; int a; int b; int value; };
struct Item { u8 pad[12]; Sub sub; };
extern "C" {
extern u8 *target_021a2b34;
void *target_0201d91c(u8 *);
int target_0201e1ac(u8 *, int);
void target_020186dc(Sub *), target_02018744(Sub *, int),
    target_0201896c(Sub *, int, int), target_020199fc(void *, Sub *);
}

extern "C" void ov005_021ff5e0_usa_QueueTransferChannelRequest(u8 *s, int id,
                                                               int x, int y) {
  u8 *config = target_021a2b34;
  void *channel = target_0201d91c(config);
  Sub *sub = &(*(Item **)(s + 0x28e7c))->sub;
  target_020186dc(sub);
  target_02018744(sub, 0);
  sub->id = id;
  target_02018744(sub, 0);
  sub->a = 1;
  target_02018744(sub, 0);
  sub->b = 1;
  int value = target_0201e1ac(config, 0);
  target_02018744(sub, 0);
  sub->value = value;
  target_0201896c(sub, x, y);
  target_020199fc(channel, sub);
}
