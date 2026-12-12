/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadTransferSelectionAndReply ov005_021e5a34_usa_ReadTransferSelectionAndReply
#define AssertChannelStateMatches target_02018744
#define GetTransferChannelChecked target_0201d91c
#define ResetChannelRequest target_020186dc
#define SetChannelItemParams target_02018c48
#define RegisterPendingChannelItem target_02019c64
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b34;
u8 *GetTransferChannelChecked(u8 *);
void ResetChannelRequest(u8 *), AssertChannelStateMatches(u8 *, int),
    SetChannelItemParams(u8 *, u8 *, int), RegisterPendingChannelItem(u8 *, u8 *);
}

extern "C" int ReadTransferSelectionAndReply(u8 *s,
                                                                int reply) {
  u8 *manager = target_021a2b34;
  u8 *connection = GetTransferChannelChecked(manager);
  u8 choice = 0;
  int ready = 0;
  switch (*(unsigned *)(s + 232)) {
  case 0:
    ready = 1;
    break;
  case 1:
  case 2:
    break;
  case 3:
    if (s[293] < 10)
      choice = s[293];
    else
      s[1] = 1;
    ready = 1;
    break;
  case 4:
    ready = 1;
    s[1] = 1;
    break;
  }
  if (ready && reply) {
    ResetChannelRequest(s + 228);
    AssertChannelStateMatches(s + 228, 0);
    *(int *)(s + 268) = 12;
    int id = manager[0x23c3];
    AssertChannelStateMatches(s + 228, 0);
    *(int *)(s + 272) = id;
    SetChannelItemParams(s + 228, s + 293, 1);
    RegisterPendingChannelItem(connection, s + 228);
  }
  return choice;
}
