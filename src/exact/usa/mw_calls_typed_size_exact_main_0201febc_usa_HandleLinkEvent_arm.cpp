/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleLinkEvent main_0201febc_usa_HandleLinkEvent
#define CopyLinkPoolElement target_0201aa3c
#define RequestChannelState target_0201ef74
/* NAMES END */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
struct Event { u16 x0; u16 status; u16 kind; u16 x6; u8 pad08[4]; u32 xc; u16 x10; u16 x12; };
extern "C" int CopyLinkPoolElement(u8 *, u32, u32, u32);
extern "C" void RequestChannelState(u8 *, int);

extern "C" void HandleLinkEvent(u8 *s, Event *e)
{
    if (e->status != 0) return;
    switch (e->kind) {
    case 7:
    case 9:
        break;
    case 0x15:
        if (CopyLinkPoolElement(*(u8 **)(s + 0x1750), e->x12, e->xc, e->x10) == 0)
            RequestChannelState(s, 5);
        break;
    case 0x19:
    case 0x1a:
        break;
    }
}
