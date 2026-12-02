#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
unsigned target_0201c684(ChannelList *, unsigned, unsigned);
int target_0201b138(ChannelList *, ChannelOwner *);
void target_0201bcfc(ChannelList *, ChannelEntry *);
}

extern "C" int main_0201b1b0_usa_ClaimChannelEntries(ChannelList *s,
                                                     ChannelOwner *owner) {
  if (!target_0201b138(s, owner))
    return 0;
  unsigned mask = target_0201c684(s, owner->group, owner->mask);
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
        target_0201bcfc(s, e);
      }
    }
  }
  return 1;
}
