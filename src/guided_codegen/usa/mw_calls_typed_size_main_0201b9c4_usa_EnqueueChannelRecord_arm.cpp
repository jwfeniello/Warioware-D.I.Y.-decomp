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

extern "C" void main_0201b9c4_usa_EnqueueChannelRecord(RecordQueue *s,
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
      target_020196a0(slot, p);
      s->items[s->count] = slot;
      ++s->count;
      return;
    }
  }
  target_0201856c(3142);
}
