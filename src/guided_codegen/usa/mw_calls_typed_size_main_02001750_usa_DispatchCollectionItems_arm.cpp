/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DispatchCollectionItems main_02001750_usa_DispatchCollectionItems
#define InitializeReverseEnd target_020017e4
#define InitializeReverseCursor target_02001840
#define PopVectorBack_02001820 target_02001820
#define IteratorNotEqual_020017cc target_020017cc
#define DecrementIterator target_0200180c
/* NAMES END */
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
void InitializeReverseEnd(Iterator *, void *), InitializeReverseCursor(Iterator *, void *),
    PopVectorBack_02001820(Iterator *, Iterator *, int);
int IteratorNotEqual_020017cc(Iterator *, Iterator *);
Item **DecrementIterator(Iterator *);
}

extern "C" void DispatchCollectionItems(Collection *owner) {
  Iterator it, previous, end;
  InitializeReverseEnd(&it, &owner->list);
  while ((InitializeReverseCursor(&end, &owner->list), IteratorNotEqual_020017cc(&it, &end))) {
    Item *item = *DecrementIterator(&it);
    item->methods[7](item);
    PopVectorBack_02001820(&previous, &it, 0);
  }
}
