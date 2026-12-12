/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetChannelSlots main_0201a040_usa_ResetChannelSlots
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define ResetSlotQueue target_0201a9e8
#define ResetChannelSlotArray target_0201aef4
#define ReleaseChannelSlot target_0201c6ac
#define ClearAllChannelEntries target_0201c3c8
#define SetChannelSlotMode target_02018774
#define InitChannelRecords target_0201b32c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
void ResetSlotQueue(u8 *);
void ResetChannelSlotArray(u8 *);
void ReleaseChannelSlot(u8 *, unsigned, int);
void ClearAllChannelEntries(u8 *);
void SetChannelSlotMode(void *, int);
void InitChannelRecords(u8 *);
}

extern "C" void ResetChannelSlots(u8 *s) {
  volatile unsigned irq = DisableIrq();
  s[4] = 16;
  ResetSlotQueue(s);
  ResetChannelSlotArray(s);
  for (unsigned i = 0; i < 16; ++i)
    ReleaseChannelSlot(s, i, 1);
  *(int *)(s + 0x1630) = 0;
  ClearAllChannelEntries(s);
  for (int i = 0; i < 16; ++i) {
    void **item = (void **)(s + i * 4 + 0x16d4);
    if (*item) {
      SetChannelSlotMode(*item, 0);
      *item = 0;
    }
  }
  *(int *)(s + 0x1714) = 1;
  InitChannelRecords(s);
  SetIrqDisableBit(irq);
}
