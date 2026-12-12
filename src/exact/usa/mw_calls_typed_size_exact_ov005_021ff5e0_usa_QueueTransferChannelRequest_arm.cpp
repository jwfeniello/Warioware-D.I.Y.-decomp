/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferChannelRequest ov005_021ff5e0_usa_QueueTransferChannelRequest
#define AssertChannelStateMatches target_02018744
#define GetTransferChannelChecked target_0201d91c
#define GetActiveChannelMask_0201e1ac target_0201e1ac
#define ResetChannelRequest target_020186dc
#define SetChannelRequestParams target_0201896c
#define RegisterChannelItem target_020199fc
/* NAMES END */
typedef unsigned char u8;
struct Sub { u8 pad[40]; int id; int a; int b; int value; };
struct Item { u8 pad[12]; Sub sub; };
extern "C" {
extern u8 *target_021a2b34;
void *GetTransferChannelChecked(u8 *);
int GetActiveChannelMask_0201e1ac(u8 *, int);
void ResetChannelRequest(Sub *), AssertChannelStateMatches(Sub *, int),
    SetChannelRequestParams(Sub *, int, int), RegisterChannelItem(void *, Sub *);
}

extern "C" void QueueTransferChannelRequest(u8 *s, int id,
                                                               int x, int y) {
  u8 *config = target_021a2b34;
  void *channel = GetTransferChannelChecked(config);
  Sub *sub = &(*(Item **)(s + 0x28e7c))->sub;
  ResetChannelRequest(sub);
  AssertChannelStateMatches(sub, 0);
  sub->id = id;
  AssertChannelStateMatches(sub, 0);
  sub->a = 1;
  AssertChannelStateMatches(sub, 0);
  sub->b = 1;
  int value = GetActiveChannelMask_0201e1ac(config, 0);
  AssertChannelStateMatches(sub, 0);
  sub->value = value;
  SetChannelRequestParams(sub, x, y);
  RegisterChannelItem(channel, sub);
}
