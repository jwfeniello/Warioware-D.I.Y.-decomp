/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetChannelActive main_0201a75c_usa_SetChannelActive
#define SetChannelSlotEntry target_0201ae58
#define ResetChannelRequest target_020186dc
#define ClearChannelRecordsForBoth target_0201ba70
#define UpdateChannelRecordQueue_0201bb20 target_0201bb20
#define MarkChannelEntries target_0201b098
#define ReleaseChannelEntriesById target_0201c168
#define MarkChannelActiveBits target_0201cfc8
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void SetChannelSlotEntry(u8 *, int, int, int, int), ClearChannelRecordsForBoth(u8 *, u8),
    UpdateChannelRecordQueue_0201bb20(u8 *, int, int), MarkChannelEntries(u8 *, int),
    ReleaseChannelEntriesById(u8 *, int), ResetChannelRequest(u8 *),
    MarkChannelActiveBits(u8 *, int);
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
}

extern "C" void SetChannelActive(u8 *s, int id, int active) {
  int idle = s[4] == 0;
  if (idle && id) {
    if (active) {
      SetChannelSlotEntry(s, id, 1, 0, 0);
      ClearChannelRecordsForBoth(s, id);
      UpdateChannelRecordQueue_0201bb20(s, 0, 1);
    } else {
      MarkChannelEntries(s, id);
      volatile unsigned irq = DisableIrq();
      ReleaseChannelEntriesById(s, id);
      ResetChannelRequest(s + 0x994 + id * 92);
      ResetChannelRequest(s + 0xf54 + id * 92);
      *(unsigned short *)(s + 0x1518) &= ~(1 << id);
      SetIrqDisableBit(irq);
      MarkChannelActiveBits(s, id);
      SetChannelSlotEntry(s, id, 0, 0, 0);
    }
  }
}
