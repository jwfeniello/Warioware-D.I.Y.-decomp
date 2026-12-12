/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnqueueChannelRecord main_0201b9c4_usa_EnqueueChannelRecord
#define CopyChannelRecord target_020196a0
#define MemCopyWrapper target_0201856c
#define ClearChannelRecord target_0201b554
#define SetRecordBlockField30 target_02018c00
#define FindChannelSlotById target_0201bf60
#define UpdateChannelRecordQueue_0201bfc8 target_0201bfc8
/* NAMES END */
#include "src/guided_codegen/usa/pending_records.h"
extern "C" {
void ClearChannelRecord(RecordQueue *, PendingRecord *),
    target_0201b9c4(RecordQueue *, PendingRecord *),
    SetRecordBlockField30(RecordOwner *, unsigned);
int FindChannelSlotById(RecordQueue *, PendingRecord *);
void UpdateChannelRecordQueue_0201bfc8(RecordQueue *, PendingRecord *);
void CopyChannelRecord(PendingRecord *, PendingRecord *);
void MemCopyWrapper(int);
}

extern "C" void EnqueueChannelRecord(RecordQueue *s,
                                                       PendingRecord *p) {
  if (p->channel >= 16)
    return;
  if (!*((RecordByte *)s + p->channel * 12 + 0x1520))
    return;
  if (s->count >= 64) {
    *((RecordByte *)s + 0x151c) = 1;
    return;
  }
  for (unsigned i = 0; i < 64; ++i) {
    if (!s->storage[i].kind) {
      PendingRecord *slot = &s->storage[i];
      CopyChannelRecord(slot, p);
      s->items[s->count] = slot;
      ++s->count;
      return;
    }
  }
  MemCopyWrapper(3142);
}
