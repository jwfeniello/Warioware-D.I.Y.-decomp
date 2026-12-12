/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClaimChannelEntries main_0201b1b0_usa_ClaimChannelEntries
#define ComputeChannelMask target_0201c684
#define HasAvailableChannelEntries target_0201b138
#define EnqueueClaimRecord target_0201bcfc
/* NAMES END */
#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
unsigned ComputeChannelMask(ChannelList *, unsigned, unsigned);
int HasAvailableChannelEntries(ChannelList *, ChannelOwner *);
void EnqueueClaimRecord(ChannelList *, ChannelEntry *);
}

extern "C" int ClaimChannelEntries(ChannelList *s,
                                                     ChannelOwner *owner) {
  if (!HasAvailableChannelEntries(s, owner))
    return 0;
  unsigned mask = ComputeChannelMask(s, owner->group, owner->mask);
  unsigned type = owner->type;
  unsigned found = 0;
  for (unsigned i = 0; i < s->count; ++i) {
    ChannelEntry *e = &s->entries[i];
    if (!e->owner && type == e->type) {
      unsigned channel = e->channel;
      if (!(mask & (1u << channel)))
        continue;
      if (!(found & (1u << channel))) {
        e->owner = owner;
        found |= 1u << channel;
        EnqueueClaimRecord(s, e);
      }
    }
  }
  return 1;
}
