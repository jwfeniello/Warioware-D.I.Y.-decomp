/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveMatchingChannelRecords main_0201c0ac_usa_RemoveMatchingChannelRecords
#define UpdateChannelRecordQueue_0201bfc8 target_0201bfc8
#define ClearChannelRecord target_0201b554
#define EnqueueChannelRecord target_0201b9c4
#define SetRecordBlockField30 target_02018c00
#define FindChannelSlotById target_0201bf60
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

extern "C" void
RemoveMatchingChannelRecords(RecordQueue *s, unsigned channel,
                                               unsigned key, unsigned arg,
                                               unsigned option) {
  for (unsigned i = 0; i < s->count; ++i) {
    PendingRecord *p = s->items[i];
    if (p->kind == 9) {
      bool match = p->channel == (RecordByte)channel;
      if (match)
        match = p->key == key;
      if (match)
        match = p->argument == arg;
      if (match)
        match = p->option == option;
      if (match) {
        p->status = 0;
        UpdateChannelRecordQueue_0201bfc8(s, p);
      }
    }
  }
}
