#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
void target_0201b0d4(ChannelList *, unsigned);
void target_0201bd40(ChannelList *, unsigned, unsigned);
void target_0201aed4(ChannelList *, ChannelEntry *);
}

extern "C" void main_0201af2c_usa_RemoveMarkedChannelEntries(ChannelList *s) {
  int found;
  do {
    found = 0;
    for (unsigned i = 0; i < s->count; ++i) {
      ChannelEntry *e = &s->entries[i];
      if (e->removed) {
        if (e->owner)
          e->owner->mask |= 1u << e->channel;
        target_0201b0d4(s, i);
        found = 1;
        break;
      }
    }
  } while (found);
}
