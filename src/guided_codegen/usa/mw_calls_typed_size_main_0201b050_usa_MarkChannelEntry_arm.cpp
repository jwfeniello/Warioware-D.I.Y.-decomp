/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkChannelEntry main_0201b050_usa_MarkChannelEntry
/* NAMES END */
#include "src/guided_codegen/usa/channel_entries.h"

extern "C" void MarkChannelEntry(ChannelList *s,
                                                   unsigned channel,
                                                   unsigned key) {
  for (unsigned i = 0; i < s->count; ++i) {
    ChannelEntry *e = &s->entries[i];
    if (e->channel == channel && e->key == key) {
      e->removed = 1;
      return;
    }
  }
}
