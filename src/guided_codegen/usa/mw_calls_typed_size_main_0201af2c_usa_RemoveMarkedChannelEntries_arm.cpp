/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveMarkedChannelEntries main_0201af2c_usa_RemoveMarkedChannelEntries
#define RemoveChannelEntryAt target_0201b0d4
#define EnqueueChannelRecordType7 target_0201bd40
#define ClearChannelEntryStruct target_0201aed4
/* NAMES END */
#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
void RemoveChannelEntryAt(ChannelList *, unsigned);
void EnqueueChannelRecordType7(ChannelList *, unsigned, unsigned);
void ClearChannelEntryStruct(ChannelList *, ChannelEntry *);
}

extern "C" void RemoveMarkedChannelEntries(ChannelList *s) {
  int found;
  do {
    found = 0;
    for (unsigned i = 0; i < s->count; ++i) {
      ChannelEntry *e = &s->entries[i];
      if (e->removed) {
        if (e->owner)
          e->owner->mask |= 1u << e->channel;
        RemoveChannelEntryAt(s, i);
        found = 1;
        break;
      }
    }
  } while (found);
}
