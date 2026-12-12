/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkChannelEntries main_0201b098_usa_MarkChannelEntries
/* NAMES END */
#include "src/guided_codegen/usa/channel_entries.h"

extern "C" void MarkChannelEntries(ChannelList *s,
                                                     unsigned channel) {
  for (unsigned i = 0; i < s->count; ++i) {
    ChannelEntry *e = &s->entries[i];
    if (e->channel == channel) {
      e->removed = 1;
    }
  }
}
