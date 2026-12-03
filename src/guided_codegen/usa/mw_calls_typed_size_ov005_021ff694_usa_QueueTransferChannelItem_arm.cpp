typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b34;
void *target_0201d91c(u8 *);
void target_020186dc(u8 *), target_02018744(u8 *, int),
    target_02018c48(u8 *, int, int), target_02019c64(void *, u8 *);
}

extern "C" void ov005_021ff694_usa_QueueTransferChannelItem(u8 *s, int id,
                                                            int x, int y) {
  u8 *item;
  void *channel;
  u8 *config = target_021a2b34;
  channel = target_0201d91c(config);
  s = *(u8 **)(s + 0x28e7c);
  target_020186dc(s + 88);
  target_02018744(s + 88, 0);
  *(int *)(s + 128) = id;
  int value = config[0x23c3];
  target_02018744(s + 88, 0);
  *(int *)(s + 132) = value;
  target_02018c48(s + 88, x, y);
  target_02019c64(channel, s + 88);
}
