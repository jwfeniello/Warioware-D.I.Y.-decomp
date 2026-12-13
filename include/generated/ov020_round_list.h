#ifndef OV020_ROUND_LIST_H
#define OV020_ROUND_LIST_H
typedef unsigned char u8;
struct Entry {
  unsigned short kind, id;
};
struct RoundList {
  u8 *scene;
  u8 speedChanged;
  u8 special;
  u8 unknown[2];
  int order[256];
  int count;
  Entry entries[256];
  int selectedKind, selectedId;
};
#endif
