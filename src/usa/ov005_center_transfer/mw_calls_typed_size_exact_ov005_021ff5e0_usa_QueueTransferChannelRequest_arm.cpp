/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferChannelRequest ov005_021ff5e0_usa_QueueTransferChannelRequest
#define AssertMpHandleBusy target_02018744
#define gMpMgr target_021a2b34
#define GetTransferChannelChecked target_0201d91c
#define GetActiveChannelMask_0201e1ac target_0201e1ac
#define ResetMpHandle target_020186dc
#define SetChannelRequestParams target_0201896c
#define RegisterChannelItem target_020199fc
/* NAMES END */
typedef unsigned char u8;
struct Sub { u8 pad[40]; int id; int a; int b; int value; };
struct Item { u8 pad[12]; Sub sub; };
extern "C" {
extern u8 *gMpMgr;
void *GetTransferChannelChecked(u8 *);
int GetActiveChannelMask_0201e1ac(u8 *, int);
void ResetMpHandle(Sub *), AssertMpHandleBusy(Sub *, int),
    SetChannelRequestParams(Sub *, int, int), RegisterChannelItem(void *, Sub *);
}

extern "C" void QueueTransferChannelRequest(u8 *s, int id,
                                                               int x, int y) {
  u8 *config = gMpMgr;
  void *channel = GetTransferChannelChecked(config);
  Sub *sub = &(*(Item **)(s + 0x28e7c))->sub;
  ResetMpHandle(sub);
  AssertMpHandleBusy(sub, 0);
  sub->id = id;
  AssertMpHandleBusy(sub, 0);
  sub->a = 1;
  AssertMpHandleBusy(sub, 0);
  sub->b = 1;
  int value = GetActiveChannelMask_0201e1ac(config, 0);
  AssertMpHandleBusy(sub, 0);
  sub->value = value;
  SetChannelRequestParams(sub, x, y);
  RegisterChannelItem(channel, sub);
}
