/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueCloseChannelRecord main_0201bc50_usa_QueueCloseChannelRecord
#define ClearChannelRecord target_0201b554
#define EnqueueChannelRecord target_0201b9c4
#define FindChannelSlotById target_0201bf60
#define UpdateChannelRecordQueue_0201bfc8 target_0201bfc8
#define SetRecordBlockField30 target_02018c00
#define CopyChannelRecord target_020196a0
#define MemCopyWrapper target_0201856c
/* NAMES END */
#include "src/guided_codegen/usa/pending_records.h"
extern "C" {
void ClearChannelRecord(RecordQueue *, PendingRecord *),
    EnqueueChannelRecord(RecordQueue *, PendingRecord *),
    SetRecordBlockField30(RecordOwner *, unsigned);
int FindChannelSlotById(RecordQueue *, PendingRecord *);
void UpdateChannelRecordQueue_0201bfc8(RecordQueue *, PendingRecord *);
void CopyChannelRecord(PendingRecord *, PendingRecord *);
void MemCopyWrapper(int);
}

extern "C" void QueueCloseChannelRecord(RecordQueue *s,
                                                          RecordOwner *owner) {
  PendingRecord packet;
  ClearChannelRecord(s, &packet);
  packet.kind = 5;
  packet.channel = owner->channel;
  packet.key = owner->tag;
  for (unsigned i = 0; i < s->count; ++i) {
    PendingRecord *p = s->items[i];
    if (p->kind == 4 && p->channel == packet.channel && p->key == packet.key &&
        !FindChannelSlotById(s, p)) {
      UpdateChannelRecordQueue_0201bfc8(s, p);
      return;
    }
  }
  EnqueueChannelRecord(s, &packet);
}
