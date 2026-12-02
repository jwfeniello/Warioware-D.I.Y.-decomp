#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
void target_0201bd40(ChannelList *, unsigned, unsigned);
void target_0201b0d4(ChannelList *, unsigned);
}

extern "C" void main_0201b298_usa_RemoveOwnedChannelEntries(ChannelList *s,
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
          target_0201bd40(s, e->channel, e->key);
        target_0201b0d4(s, i);
        found = 1;
        break;
      }
    }
  } while (found);
}
