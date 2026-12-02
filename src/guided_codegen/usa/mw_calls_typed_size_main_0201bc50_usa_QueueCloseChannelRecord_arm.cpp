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

extern "C" void main_0201bc50_usa_QueueCloseChannelRecord(RecordQueue *s,
                                                          RecordOwner *owner) {
  PendingRecord packet;
  target_0201b554(s, &packet);
  packet.kind = 5;
  packet.channel = owner->channel;
  packet.key = owner->tag;
  for (unsigned i = 0; i < s->count; ++i) {
    PendingRecord *p = s->items[i];
    if (p->kind == 4 && p->channel == packet.channel && p->key == packet.key &&
        !target_0201bf60(s, p)) {
      target_0201bfc8(s, p);
      return;
    }
  }
  target_0201b9c4(s, &packet);
}
