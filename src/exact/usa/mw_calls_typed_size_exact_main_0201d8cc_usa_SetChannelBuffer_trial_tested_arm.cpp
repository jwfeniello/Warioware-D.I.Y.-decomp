typedef unsigned char u8;
extern "C" {
unsigned target_02094b6c();
void target_02094b80(unsigned);
void target_0201856c(int);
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

extern "C" void main_0201d8cc_usa_SetChannelBuffer_v0(Channel *s, void *ptr)
{
    ScopeTag scope;
    unsigned prior = target_02094b6c();
    if (s->active)
        target_0201856c(0x14a4);
    if (!ptr)
        ptr = s->buffer;
    s->current = ptr;
    target_02094b80(prior);

}
