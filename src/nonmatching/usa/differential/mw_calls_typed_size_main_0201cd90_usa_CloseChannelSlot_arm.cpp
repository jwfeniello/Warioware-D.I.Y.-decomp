typedef unsigned char u8; typedef unsigned int u32;
#define SLOT(s, i) (((u8 **)((s) + 0x16d4))[i])
extern "C" void target_0201856c(int);
extern "C" void target_0201bc50(u8 *, u8 *);
extern "C" void target_02018774(u8 *, int);

extern "C" void main_0201cd90_usa_CloseChannelSlot(u8 *s, u32 slot, ...)
{
    if (slot >= 16) target_0201856c(0x10ba);
    u8 *p = SLOT(s, slot);
    if (p == 0) return;
    if (p[0x21] == 0) target_0201bc50(s, p);
    target_02018774(SLOT(s, slot), 0);
    SLOT(s, slot) = 0;
}
