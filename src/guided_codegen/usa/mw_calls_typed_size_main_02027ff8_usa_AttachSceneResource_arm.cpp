/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachSceneResource main_02027ff8_usa_AttachSceneResource
#define Alloc target_02002840
#define CreateSceneResourceChild target_020021d4
#define AttachChildToVector_0200189c target_0200189c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void *Alloc(unsigned);
extern char target_020c0c20;
void *CreateSceneResourceChild(void *, void *, int);
void *AttachChildToVector_0200189c(void *, void *);
}

extern "C" void AttachSceneResource(u8 *owner, int argument) {
  void *resource = Alloc(0xa8);
  if (resource) {
    void **handler = (void **)Alloc(4);
    if (handler)
      *handler = &target_020c0c20;
    resource = CreateSceneResourceChild(resource, handler, argument);
  }
  *(void **)(owner + 16) = AttachChildToVector_0200189c(owner, resource);
}
