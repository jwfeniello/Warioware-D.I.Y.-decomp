struct Item;
typedef void (*Method)(Item *);
struct Item {
  Method *methods;
};
struct Iterator {
  void *context;
  Item **cursor;
};
struct Collection {
  int pad;
  void *list;
};
extern "C" {
void target_020017e4(Iterator *, void *), target_02001840(Iterator *, void *),
    target_02001820(Iterator *, Iterator *, int);
int target_020017cc(Iterator *, Iterator *);
Item **target_0200180c(Iterator *);
}

extern "C" void main_02001750_usa_DispatchCollectionItems(Collection *owner) {
  Iterator it, previous, end;
  target_020017e4(&it, &owner->list);
  while ((target_02001840(&end, &owner->list), target_020017cc(&it, &end))) {
    Item *item = *target_0200180c(&it);
    item->methods[7](item);
    target_02001820(&previous, &it, 0);
  }
}
