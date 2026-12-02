#include "src/guided_codegen/usa/channel_entries.h"

extern "C" void main_0201b098_usa_MarkChannelEntries(ChannelList *s,
                                                     unsigned channel) {
  for (unsigned i = 0; i < s->count; ++i) {
    ChannelEntry *e = &s->entries[i];
    if (e->channel == channel) {
      e->removed = 1;
    }
  }
}
