#pragma once
typedef unsigned char RecordByte;
struct PendingRecord {
  RecordByte kind, pad[3];
  unsigned key, argument;
  RecordByte option, pad2[3], channel, pad3[3];
  unsigned short status, reserved;
};
struct RecordQueue {
  RecordByte prefix[428];
  PendingRecord storage[64];
  PendingRecord *items[64];
  unsigned count, sequence;
  RecordByte channelState[0x1714 - 0x8b4];
  unsigned nextTag;
};
struct RecordOwner {
  RecordByte pad[40];
  unsigned kind, channel, tag;
};
