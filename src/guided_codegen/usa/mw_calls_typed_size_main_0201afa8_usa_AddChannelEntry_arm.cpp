/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddChannelEntry main_0201afa8_usa_AddChannelEntry
#define EnqueueChannelRecordType7 target_0201bd40
#define ClearChannelEntryStruct target_0201aed4
#define RemoveChannelEntryAt target_0201b0d4
/* NAMES END */
#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
void RemoveChannelEntryAt(ChannelList *, unsigned);
void EnqueueChannelRecordType7(ChannelList *, unsigned, unsigned);
void ClearChannelEntryStruct(ChannelList *, ChannelEntry *);
}

extern "C" void AddChannelEntry(ChannelList *s,
                                                  unsigned channel,
                                                  unsigned type, unsigned key) {
  if (s->count >= 32) {
    EnqueueChannelRecordType7(s, channel, key);
    return;
  }
  for (unsigned i = 0; i < s->count; ++i) {
    ChannelEntry *e = &s->entries[i];
    if (e->channel == channel && e->key == key && e->type == type)
      return;
  }
  ChannelEntry *e = &s->entries[s->count];
  ClearChannelEntryStruct(s, e);
  e->key = key;
  e->channel = channel;
  e->type = type;
  e->ready = 0;
  ++s->count;
}
