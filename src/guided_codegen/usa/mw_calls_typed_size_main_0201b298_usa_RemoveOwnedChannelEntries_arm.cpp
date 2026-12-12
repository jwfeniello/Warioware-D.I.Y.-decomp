/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveOwnedChannelEntries main_0201b298_usa_RemoveOwnedChannelEntries
#define EnqueueChannelRecordType7 target_0201bd40
#define RemoveChannelEntryAt target_0201b0d4
/* NAMES END */
#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
void EnqueueChannelRecordType7(ChannelList *, unsigned, unsigned);
void RemoveChannelEntryAt(ChannelList *, unsigned);
}

extern "C" void RemoveOwnedChannelEntries(ChannelList *s,
                                                            ChannelOwner *owner,
                                                            int notify) {
  if (owner->type == 13)
    return;
  if (owner->type == 14)
    return;
  int found;
  do {
    found = 0;
    for (unsigned i = 0; i < s->count; ++i) {
      ChannelEntry *e = &s->entries[i];
      if (e->owner == owner) {
        if (notify)
          EnqueueChannelRecordType7(s, e->channel, e->key);
        RemoveChannelEntryAt(s, i);
        found = 1;
        break;
      }
    }
  } while (found);
}
