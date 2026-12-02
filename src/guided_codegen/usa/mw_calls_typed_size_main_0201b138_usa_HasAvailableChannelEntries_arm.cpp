#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
unsigned target_0201c684(ChannelList *, unsigned, unsigned);
int target_0201b138(ChannelList *, ChannelOwner *);
void target_0201bcfc(ChannelList *, ChannelEntry *);
}

extern "C" int
main_0201b138_usa_HasAvailableChannelEntries(ChannelList *s,
                                             ChannelOwner *owner) {
  unsigned mask = target_0201c684(s, owner->group, owner->mask);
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
