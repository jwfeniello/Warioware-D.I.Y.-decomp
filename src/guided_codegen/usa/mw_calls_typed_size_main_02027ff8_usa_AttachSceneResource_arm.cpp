typedef unsigned char u8;
extern "C" {
void *target_02002840(unsigned);
extern char target_020c0c20;
void *target_020021d4(void *, void *, int);
void *target_0200189c(void *, void *);
}

extern "C" void main_02027ff8_usa_AttachSceneResource(u8 *owner, int argument) {
  void *resource = target_02002840(0xa8);
  if (resource) {
    void **handler = (void **)target_02002840(4);
    if (handler)
      *handler = &target_020c0c20;
    resource = target_020021d4(resource, handler, argument);
  }
  *(void **)(owner + 16) = target_0200189c(owner, resource);
}
