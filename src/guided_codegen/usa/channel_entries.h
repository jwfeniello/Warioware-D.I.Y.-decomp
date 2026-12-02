#pragma once
struct ChannelOwner {
  char pad[36];
  unsigned mask, type, channel, unused, group;
};
struct ChannelEntry {
  unsigned key;
  unsigned char channel, type, ready, removed;
  ChannelOwner *owner;
};
struct ChannelList {
  char pad[40];
  ChannelEntry entries[32];
  unsigned count;
};
