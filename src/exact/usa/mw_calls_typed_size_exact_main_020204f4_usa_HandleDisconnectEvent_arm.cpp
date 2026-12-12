/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleDisconnectEvent main_020204f4_usa_HandleDisconnectEvent
#define RequestChannelState target_0201ef74
#define FlagChannelEventPending target_0201ef1c
#define FlagChannelEventMatch target_0201eef0
#define CloseConnectionSlot target_0201f2f0
/* NAMES END */
typedef unsigned char u8; typedef unsigned short u16;
extern "C" void RequestChannelState(u8 *, int);
extern "C" void FlagChannelEventPending(u8 *, int);
extern "C" void FlagChannelEventMatch(u8 *, int);
extern "C" void CloseConnectionSlot(u8 *, int);

extern "C" void HandleDisconnectEvent(u8 *s, u8 *e)
{
    u16 status = *(u16 *)(e + 2);
    if (status != 0) {
        switch (status) { case 9: return; case 0xd: return; case 0xf: return; }
        RequestChannelState(s, 5);
        FlagChannelEventPending(s, 6);
        return;
    }
    switch (*(u16 *)(e + 4)) {
    case 0xa:
        FlagChannelEventMatch(s, 6);
        CloseConnectionSlot(s, 1);
        return;
    case 0xc:
        return;
    case 0xd:
        return;
    case 0x1a:
        break;
    }
    RequestChannelState(s, 5);
    FlagChannelEventPending(s, 6);
}
