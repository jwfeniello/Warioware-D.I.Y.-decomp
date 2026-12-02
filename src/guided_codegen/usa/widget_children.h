#ifndef WARIO_WIDGET_CHILDREN_H
#define WARIO_WIDGET_CHILDREN_H

struct Item;
typedef void (*Method)(Item *);
struct Item {
  Method *methods;
};
struct Iterator {
  void *context;
  Item **cursor;
};
extern "C" {
void target_0200ffb8(Iterator *, void *), target_02010028(Iterator *, void *),
    target_02010008(Iterator *, Iterator *, int);
int target_0200ffa0(Iterator *, Iterator *);
Item **target_0200fff4(Iterator *);
}

struct Collection {
  char pre[32];
  struct {
    unsigned char lo : 3, visible : 1, other : 1, enabled : 1;
  } flags;
  char gap[31];
  struct {
    unsigned char active : 1;
  } state;
  char pad[135];
  Item **list;
};
extern "C" {
void target_0200dfd4(Collection *), target_0200dffc(Collection *),
    target_0200ffe0(Item ***, void *);
}

#endif
