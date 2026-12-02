#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
ChannelOwner *target_0201b4fc(ChannelList *, unsigned);
int target_02019c30(ChannelList *, ChannelOwner *);
void target_0201856c(int);
void target_02018934(ChannelOwner *, unsigned);
void target_0201c868(ChannelList *, ChannelOwner *, unsigned, unsigned);
}

extern "C" void main_0201c8e8_usa_UpdateChannelEntryMask(ChannelList *s,
                                                         unsigned channel,
                                                         unsigned key,
                                                         unsigned value,
                                                         unsigned type) {
  if (type == 13)
    goto builtin;
  if (type != 14)
    goto entries;
builtin:
  {
    ChannelOwner *node = target_0201b4fc(s, type);
    if (node == (ChannelOwner *)((char *)s + 0x944))
      target_0201856c(4028);
    if (!target_02019c30(s, node) || key != *(unsigned *)((char *)node + 0x4c))
      return;
    target_0201c868(s, node, 1u << channel, value);
    return;
  }
entries:
  for (unsigned i = 0; i < s->count; ++i) {
    ChannelEntry *e = &s->entries[i];
    if (e->channel == channel && e->key == key) {
      if (e->owner)
        target_0201c868(s, e->owner, 1u << channel, value);
      return;
    }
  }
}
