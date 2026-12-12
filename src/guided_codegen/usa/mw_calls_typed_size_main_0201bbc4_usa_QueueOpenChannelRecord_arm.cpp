/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueOpenChannelRecord main_0201bbc4_usa_QueueOpenChannelRecord
#define ClearChannelRecord target_0201b554
#define EnqueueChannelRecord target_0201b9c4
#define SetRecordBlockField30 target_02018c00
#define FindChannelSlotById target_0201bf60
#define UpdateChannelRecordQueue_0201bfc8 target_0201bfc8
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

extern "C" void QueueOpenChannelRecord(RecordQueue *s,
                                                         RecordOwner *owner) {
  PendingRecord packet;
  ClearChannelRecord(s, &packet);
  packet.kind = 4;
  packet.channel = owner->channel;
  if (!s->nextTag)
    s->nextTag = 1;
  packet.key = s->nextTag;
  *(RecordByte *)&packet.argument = owner->kind;
  SetRecordBlockField30(owner, s->nextTag);
  if (s->nextTag == ~0u)
    s->nextTag = 1;
  else
    ++s->nextTag;
  EnqueueChannelRecord(s, &packet);
}
