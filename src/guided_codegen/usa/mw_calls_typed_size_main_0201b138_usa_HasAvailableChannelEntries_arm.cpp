/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasAvailableChannelEntries main_0201b138_usa_HasAvailableChannelEntries
#define ComputeChannelMask target_0201c684
#define EnqueueClaimRecord target_0201bcfc
/* NAMES END */
#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
unsigned ComputeChannelMask(ChannelList *, unsigned, unsigned);
int target_0201b138(ChannelList *, ChannelOwner *);
void EnqueueClaimRecord(ChannelList *, ChannelEntry *);
}

extern "C" int
HasAvailableChannelEntries(ChannelList *s,
                                             ChannelOwner *owner) {
  unsigned mask = ComputeChannelMask(s, owner->group, owner->mask);
  unsigned type = owner->type;
  unsigned found = 0;
  for (unsigned i = 0; i < s->count; ++i) {
    ChannelEntry *e = &s->entries[i];
    if (!e->owner && type == e->type && (mask & (1u << e->channel))) {
      found |= 1u << e->channel;
    }
  }
  return found == mask;
}
