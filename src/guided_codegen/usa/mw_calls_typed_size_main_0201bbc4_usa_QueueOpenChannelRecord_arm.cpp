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

extern "C" void main_0201bbc4_usa_QueueOpenChannelRecord(RecordQueue *s,
                                                         RecordOwner *owner) {
  PendingRecord packet;
  target_0201b554(s, &packet);
  packet.kind = 4;
  packet.channel = owner->channel;
  if (!s->nextTag)
    s->nextTag = 1;
  packet.key = s->nextTag;
  *(RecordByte *)&packet.argument = owner->kind;
  target_02018c00(owner, s->nextTag);
  if (s->nextTag == ~0u)
    s->nextTag = 1;
  else
    ++s->nextTag;
  target_0201b9c4(s, &packet);
}
