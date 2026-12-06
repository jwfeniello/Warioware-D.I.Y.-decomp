struct Owner {
  char pad[33];
  unsigned char closed;
};
struct Request {
  Owner *owner;
  unsigned other, key;
  unsigned char done, result, pad[2];
};
struct Manager {
  char pad[0x15e0];
  Owner *slots[16];
  char gap[16];
  unsigned count;
  Request requests[10];
};
extern "C" {
unsigned target_02094b6c();
void target_02094b80(unsigned), target_0201856c(int),
    target_0201b298(Manager *, Owner *, int),
    target_0201c3ac(Manager *, Request *), target_02018774(Owner *, int);
}

// Empty scope object with a user-declared constructor and destructor; it
// owns no data but still reserves the 4-byte frame slot seen in retail.
struct ScopeTag {
  ScopeTag() {}
  ~ScopeTag() {}
};

extern "C" void
main_0201c3f8_usa_CompleteChannelRequest(Manager *s, unsigned key, int result) {
  Request *found;
  ScopeTag scope;
  unsigned irq = target_02094b6c();
  found = 0;
  if (!s->count)
    target_0201856c(3769);
  if (s->count)
    --s->count;
  for (unsigned i = 0; i < 10; ++i) {
    if (s->requests[i].owner && key == s->requests[i].key) {
      found = &s->requests[i];
      break;
    }
  }
  if (found) {
    if (found->done)
      target_0201856c(3787);
    found->done = 1;
    found->result = result;
  }
  target_02094b80(irq);
}
