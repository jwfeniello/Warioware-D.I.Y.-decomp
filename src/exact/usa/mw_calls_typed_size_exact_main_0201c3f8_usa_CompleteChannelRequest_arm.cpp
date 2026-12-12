/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompleteChannelRequest main_0201c3f8_usa_CompleteChannelRequest
#define MemCopyWrapper target_0201856c
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define RemoveOwnedChannelEntries target_0201b298
#define ClearChannelEntry target_0201c3ac
#define SetChannelSlotMode target_02018774
/* NAMES END */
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
unsigned DisableIrq();
void SetIrqDisableBit(unsigned), MemCopyWrapper(int),
    RemoveOwnedChannelEntries(Manager *, Owner *, int),
    ClearChannelEntry(Manager *, Request *), SetChannelSlotMode(Owner *, int);
}

// Empty scope object with a user-declared constructor and destructor; it
// owns no data but still reserves the 4-byte frame slot seen in retail.
struct ScopeTag {
  ScopeTag() {}
  ~ScopeTag() {}
};

extern "C" void
CompleteChannelRequest(Manager *s, unsigned key, int result) {
  Request *found;
  ScopeTag scope;
  unsigned irq = DisableIrq();
  found = 0;
  if (!s->count)
    MemCopyWrapper(3769);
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
      MemCopyWrapper(3787);
    found->done = 1;
    found->result = result;
  }
  SetIrqDisableBit(irq);
}
