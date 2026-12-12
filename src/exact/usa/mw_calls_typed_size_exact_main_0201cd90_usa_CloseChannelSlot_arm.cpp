/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseChannelSlot main_0201cd90_usa_CloseChannelSlot
#define MemCopyWrapper target_0201856c
#define QueueCloseChannelRecord target_0201bc50
#define SetChannelSlotMode target_02018774
/* NAMES END */
typedef unsigned char u8; typedef unsigned int u32;
#define SLOT(s, i) (((u8 **)((s) + 0x16d4))[i])
extern "C" void MemCopyWrapper(int);
extern "C" void QueueCloseChannelRecord(u8 *, u8 *);
extern "C" void SetChannelSlotMode(u8 *, int);

extern "C" void CloseChannelSlot(u8 *s, u32 slot)
{
    if (slot >= 16) MemCopyWrapper(0x10ba);
    u8 *p = SLOT(s, slot);
    if (p == 0) return;
    if (p[0x21] == 0) QueueCloseChannelRecord(s, p);
    SetChannelSlotMode(SLOT(s, slot), 0);
    SLOT(s, slot) = 0;
}
