/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitChannelRecords main_0201b32c_usa_InitChannelRecords
#define AssertChannelStateMatches target_02018744
#define ResetChannelRequest target_020186dc
#define ClearChannelRecord target_0201b554
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void ClearChannelRecord(u8 *, u8 *);
void ResetChannelRequest(u8 *), AssertChannelStateMatches(u8 *, int);
}

extern "C" void InitChannelRecords(u8 *s) {
  for (int i = 0; i < 64; ++i) {
    ClearChannelRecord(s, s + 0x1ac + i * 24);
    ((int *)(s + 0x7ac))[i] = 0;
  }
  *(int *)(s + 0x8ac) = 0;
  *(int *)(s + 0x8b0) = 1;
  ResetChannelRequest(s + 0x8f4);
  AssertChannelStateMatches(s + 0x8f4, 0);
  *(int *)(s + 0x91c) = 13;
  AssertChannelStateMatches(s + 0x8f4, 0);
  *(int *)(s + 0x920) = 0;
  AssertChannelStateMatches(s + 0x8f4, 0);
  *(int *)(s + 0x924) = 1;
  AssertChannelStateMatches(s + 0x8f4, 0);
  *(int *)(s + 0x928) = 255;
  *(u8 **)(s + 0x938) = s;
  ResetChannelRequest(s + 0x944);
  AssertChannelStateMatches(s + 0x944, 0);
  *(int *)(s + 0x96c) = 14;
  AssertChannelStateMatches(s + 0x944, 0);
  *(int *)(s + 0x970) = 0;
  AssertChannelStateMatches(s + 0x944, 0);
  *(int *)(s + 0x974) = 1;
  AssertChannelStateMatches(s + 0x944, 0);
  *(int *)(s + 0x978) = 255;
  *(u8 **)(s + 0x988) = s;
  for (unsigned i = 0; i < 16; ++i) {
    ResetChannelRequest(s + 0x994 + i * 92);
    AssertChannelStateMatches(s + 0x994 + i * 92, 0);
    *(int *)(s + i * 92 + 0x9bc) = 13;
    AssertChannelStateMatches(s + 0x994 + i * 92, 0);
    *(int *)(s + i * 92 + 0x9c0) = i;
    *(u8 **)(s + i * 92 + 0x9cc) = s;
    ResetChannelRequest(s + 0xf54 + i * 92);
    AssertChannelStateMatches(s + 0xf54 + i * 92, 0);
    *(int *)(s + i * 92 + 0xf7c) = 14;
    AssertChannelStateMatches(s + 0xf54 + i * 92, 0);
    *(int *)(s + i * 92 + 0xf80) = i;
    *(u8 **)(s + i * 92 + 0xf8c) = s;
  }
  *(u8 *)(s + 0x1514) = 0;
  *(u8 *)(s + 0x1515) = 0;
  *(u8 *)(s + 0x1516) = 0;
  *(unsigned short *)(s + 0x1518) = 0;
  *(u8 *)(s + 0x151a) = 0;
  *(u8 *)(s + 0x151c) = 0;
}
