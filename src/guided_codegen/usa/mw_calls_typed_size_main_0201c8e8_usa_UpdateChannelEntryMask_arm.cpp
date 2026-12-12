/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChannelEntryMask main_0201c8e8_usa_UpdateChannelEntryMask
#define MarkChannelEntryAckBits target_0201c868
#define GetChannelEntryForType target_0201b4fc
#define IsChannelRegistered target_02019c30
#define MemCopyWrapper target_0201856c
#define ClampChannelLength target_02018934
/* NAMES END */
#include "src/guided_codegen/usa/channel_entries.h"
extern "C" {
ChannelOwner *GetChannelEntryForType(ChannelList *, unsigned);
int IsChannelRegistered(ChannelList *, ChannelOwner *);
void MemCopyWrapper(int);
void ClampChannelLength(ChannelOwner *, unsigned);
void MarkChannelEntryAckBits(ChannelList *, ChannelOwner *, unsigned, unsigned);
}

extern "C" void UpdateChannelEntryMask(ChannelList *s,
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
    ChannelOwner *node = GetChannelEntryForType(s, type);
    if (node == (ChannelOwner *)((char *)s + 0x944))
      MemCopyWrapper(4028);
    if (!IsChannelRegistered(s, node) || key != *(unsigned *)((char *)node + 0x4c))
      return;
    MarkChannelEntryAckBits(s, node, 1u << channel, value);
    return;
  }
entries:
  for (unsigned i = 0; i < s->count; ++i) {
    ChannelEntry *e = &s->entries[i];
    if (e->channel == channel && e->key == key) {
      if (e->owner)
        MarkChannelEntryAckBits(s, e->owner, 1u << channel, value);
      return;
    }
  }
}
