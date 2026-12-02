#include "src/guided_codegen/usa/channel_entries.h"

extern "C" int
main_0201b250_usa_AreOwnedChannelEntriesReady(ChannelList *s,
                                              ChannelOwner *owner) {
  for (unsigned i = 0; i < s->count; ++i) {
    ChannelEntry *e = &s->entries[i];
    if (e->owner == owner && !e->ready)
      return 0;
  }
  return 1;
}
