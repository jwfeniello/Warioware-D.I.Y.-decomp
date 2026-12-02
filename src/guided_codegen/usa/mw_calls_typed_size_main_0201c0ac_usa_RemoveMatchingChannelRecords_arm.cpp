#include "src/guided_codegen/usa/pending_records.h"
extern "C" {
void target_0201b554(RecordQueue *, PendingRecord *),
    target_0201b9c4(RecordQueue *, PendingRecord *),
    target_02018c00(RecordOwner *, unsigned);
int target_0201bf60(RecordQueue *, PendingRecord *);
void target_0201bfc8(RecordQueue *, PendingRecord *);
void target_020196a0(PendingRecord *, PendingRecord *);
void target_0201856c(int);
}

extern "C" void
main_0201c0ac_usa_RemoveMatchingChannelRecords(RecordQueue *s, unsigned channel,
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
        target_0201bfc8(s, p);
      }
    }
  }
}
