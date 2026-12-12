/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleConnectEvent main_02020350_usa_HandleConnectEvent
#define CopyConnectionSlotData target_0201f248
#define RequestChannelState target_0201ef74
#define FlagChannelEventPending target_0201ef1c
#define FlagChannelEventMatch target_0201eef0
/* NAMES END */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
extern "C" void RequestChannelState(u8 *, int);
extern "C" void FlagChannelEventPending(u8 *, int);
extern "C" void FlagChannelEventMatch(u8 *, int);
extern "C" void CopyConnectionSlotData(u8 *, int, u32, void *, void *);
#define FAIL(s, code) do { RequestChannelState(s, code); FlagChannelEventPending(s, 5); } while (0)

extern "C" void HandleConnectEvent(u8 *s, u8 *e)
{
    u16 st = *(u16 *)(e + 2);
    if (st != 0) {
        switch (st) {
        case 0xc:
            if (s[0x1c92] < 4) {
                s[0x1c91] = 1;
                return;
            }
            FAIL(s, 2);
            return;
        case 0xb:
            FAIL(s, 3);
            return;
        case 1:
            FAIL(s, 3);
            return;
        default:
            FAIL(s, 5);
            return;
        }
    }
    switch (*(u16 *)(e + 8)) {
    case 8:
        return;
    case 7:
        s[0x17c9] = (u8)*(u16 *)(e + 0xa);
        FlagChannelEventMatch(s, 5);
        CopyConnectionSlotData(s, 1, 0, s + 0x17cc, e + 0x10);
        return;
    case 6:
        return;
    case 9:
        CopyConnectionSlotData(s, 0, s[0x17c9], 0, 0);
        FAIL(s, 4);
        return;
    case 0x1a:
        CopyConnectionSlotData(s, 0, s[0x17c9], 0, 0);
        return;
    default:
        FAIL(s, 5);
        return;
    }
}
