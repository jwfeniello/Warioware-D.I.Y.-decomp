struct Item;
typedef void (*Method)(Item *);
struct Item {
  Method *methods;
};
/* A std::reverse_iterator over a vector of Item pointers: `cursor` caches
 * base - 1 when it is dereferenced. */
struct ReverseIterator {
  Item **cursor;
  Item **base;
};
struct Collection {
  int pad0;
  void *list;                      /* 0x04 a PointerVector of Item (address taken) */
};
extern "C" {
void GetVectorReverseBegin(ReverseIterator *, void *),       /* rbegin() */
    MakeReverseIterator(ReverseIterator *, void *),     /* rend() */
    PostIncrementReverseIterator(ReverseIterator *, ReverseIterator *, int); /* it++ */
int IteratorNotEqual_020017cc(ReverseIterator *, ReverseIterator *);
Item **DereferenceReverseIterator(ReverseIterator *);               /* &*it */
}

/* Calls virtual slot 7 of every item of the owner's list, from the last
 * to the first. */
extern "C" void DispatchCollectionItems(Collection *owner) {
  ReverseIterator it, previous, end;
  GetVectorReverseBegin(&it, &owner->list);
  while ((MakeReverseIterator(&end, &owner->list), IteratorNotEqual_020017cc(&it, &end))) {
    Item *item = *DereferenceReverseIterator(&it);
    item->methods[7](item);
    PostIncrementReverseIterator(&previous, &it, 0);
  }
}
