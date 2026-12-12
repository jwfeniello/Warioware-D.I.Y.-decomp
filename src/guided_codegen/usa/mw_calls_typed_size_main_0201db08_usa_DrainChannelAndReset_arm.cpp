/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrainChannelAndReset main_0201db08_usa_DrainChannelAndReset
#define FreeChannelPtrIfSet_0201a9c4 target_0201a9c4
#define RequestChannelDrain target_0201dbf8
#define UpdateChannelState target_0201e4dc
#define ResetChannelManagerSlots target_02019f64
#define FreeChannelPtrIfSet_0201a9a0 target_0201a9a0
#define InitDefaultChannelConfig target_0201d7d0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void RequestChannelDrain(u8 *), UpdateChannelState(u8 *), ResetChannelManagerSlots(void *),
    FreeChannelPtrIfSet_0201a9c4(u8 *, u8 *), FreeChannelPtrIfSet_0201a9a0(u8 *, u8 *),
    InitDefaultChannelConfig(u8 *);
}

extern "C" void DrainChannelAndReset(u8 *s) {
  if (s[0x23bf] || *(int *)(s + 0x2378)) {
    RequestChannelDrain(s);
    while ((s[0x23bf] == 0 && *(int *)(s + 0x2378) == 0 ? 1 : 0) == 0)
      UpdateChannelState(s);
  }
  ResetChannelManagerSlots(*(void **)(s + 0x1750));
  FreeChannelPtrIfSet_0201a9c4(s, s + 0x18);
  FreeChannelPtrIfSet_0201a9c4(s, s + 0x10);
  FreeChannelPtrIfSet_0201a9a0(s, s + 12);
  InitDefaultChannelConfig(s);
}
