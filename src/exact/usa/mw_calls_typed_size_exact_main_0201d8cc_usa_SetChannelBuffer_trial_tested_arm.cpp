/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetChannelBuffer main_0201d8cc_usa_SetChannelBuffer_v0
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
void MemCopyWrapper(int);
}

struct Channel {
    u8 pad0[0xc];
    int active;
    u8 pad1[0x38 - 0x10];
    u8 buffer[0x1750 - 0x38];
    void *current;
};
struct ScopeTag { ScopeTag() {} ~ScopeTag() {} };
struct Saved2 { unsigned p; unsigned q; };

extern "C" void SetChannelBuffer(Channel *s, void *ptr)
{
    ScopeTag scope;
    unsigned prior = DisableIrq();
    if (s->active)
        MemCopyWrapper(0x14a4);
    if (!ptr)
        ptr = s->buffer;
    s->current = ptr;
    SetIrqDisableBit(prior);

}
