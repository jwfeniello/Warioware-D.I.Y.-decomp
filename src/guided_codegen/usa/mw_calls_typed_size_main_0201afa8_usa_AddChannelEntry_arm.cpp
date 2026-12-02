#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
void target_0201b0d4(ChannelList *, unsigned);
void target_0201bd40(ChannelList *, unsigned, unsigned);
void target_0201aed4(ChannelList *, ChannelEntry *);
}

extern "C" void main_0201afa8_usa_AddChannelEntry(ChannelList *s,
                                                  unsigned channel,
                                                  unsigned type, unsigned key) {
  if (s->count >= 32) {
    target_0201bd40(s, channel, key);
    return;
  }
  for (unsigned i = 0; i < s->count; ++i) {
    ChannelEntry *e = &s->entries[i];
    if (e->channel == channel && e->key == key && e->type == type)
      return;
  }
  ChannelEntry *e = &s->entries[s->count];
  target_0201aed4(s, e);
  e->key = key;
  e->channel = channel;
  e->type = type;
  e->ready = 0;
  ++s->count;
}
