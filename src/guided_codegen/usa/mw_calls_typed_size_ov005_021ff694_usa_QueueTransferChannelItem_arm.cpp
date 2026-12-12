/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferChannelItem ov005_021ff694_usa_QueueTransferChannelItem
#define AssertChannelStateMatches target_02018744
#define GetTransferChannelChecked target_0201d91c
#define ResetChannelRequest target_020186dc
#define SetChannelItemParams target_02018c48
#define RegisterPendingChannelItem target_02019c64
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b34;
void *GetTransferChannelChecked(u8 *);
void ResetChannelRequest(u8 *), AssertChannelStateMatches(u8 *, int),
    SetChannelItemParams(u8 *, int, int), RegisterPendingChannelItem(void *, u8 *);
}

extern "C" void QueueTransferChannelItem(u8 *s, int id,
                                                            int x, int y) {
  u8 *item;
  void *channel;
  u8 *config = target_021a2b34;
  channel = GetTransferChannelChecked(config);
  s = *(u8 **)(s + 0x28e7c);
  ResetChannelRequest(s + 88);
  AssertChannelStateMatches(s + 88, 0);
  *(int *)(s + 128) = id;
  int value = config[0x23c3];
  AssertChannelStateMatches(s + 88, 0);
  *(int *)(s + 132) = value;
  SetChannelItemParams(s + 88, x, y);
  RegisterPendingChannelItem(channel, s + 88);
}
