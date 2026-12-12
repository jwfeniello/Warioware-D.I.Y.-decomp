/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WirelessUpdate main_0201a108_usa_WirelessUpdate
#define MemCopyWrapper target_0201856c
#define PackNibbleIntoHalfword target_0201a67c
#define PackByteIntoHalfword target_0201a6dc
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define ServiceSendQueue target_0201b56c
#define StoreSwappedHalfword target_0201a73c
#define CompleteChannelRequest target_0201c3f8
#define DrainReceivedPackets target_0201d3a0
#define GetChannelSlotValue target_0201a64c
#define UpdateChannelRecordQueue_0201bb20 target_0201bb20
#define RemoveMarkedChannelEntries target_0201af2c
#define ProcessChannelOwnerClose target_0201cce4
#define EnqueueChannelRecordsForMask target_0201bac4
#define DecrementChannelTimers target_0201b520
#define UpdateChildStates target_0201ace4
#define HasPendingChannelRequests target_0201d4f8
#define ProcessSendResults target_0201c4c0
#define IsWirelessPeerIdle target_0201d4bc
#define GetReceiveBufferSize target_0201d3ec
#define GetSendBufferSize target_0201d454
#define SelectNextItem target_0201c9d4
#define ComputeChannelMask target_0201c684
#define GetActiveChannelMask_0201996c target_0201996c
#define WM_SetMPDataToPortEx target_0209f914
#define Wireless_CompleteChannelRequestWithCopy target_0201fdf4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


extern "C" u8 *target_021a2b34;
extern "C" u8 target_020c090c[];
extern "C" void DrainReceivedPackets(u8 *self);
extern "C" u32 DisableIrq(void);
extern "C" void SetIrqDisableBit(u32 state);
extern "C" int GetChannelSlotValue(u8 *self, int a);
extern "C" void UpdateChannelRecordQueue_0201bb20(u8 *self, int aid, int flag);
extern "C" void RemoveMarkedChannelEntries(u8 *self);
extern "C" void ProcessChannelOwnerClose(u8 *self);
extern "C" void EnqueueChannelRecordsForMask(u8 *self, u32 flags);
extern "C" void DecrementChannelTimers(u8 *self);
extern "C" void UpdateChildStates(u8 *self);
extern "C" int HasPendingChannelRequests(u8 *self);
extern "C" void ProcessSendResults(u8 *self);
extern "C" int IsWirelessPeerIdle(u8 *self);
extern "C" void ServiceSendQueue(u8 *self, u8 *queue);
extern "C" u32 GetReceiveBufferSize(u8 *self);
extern "C" u32 GetSendBufferSize(u8 *self);
extern "C" void MemCopyWrapper(int line);
extern "C" u8 *SelectNextItem(u8 *self);
extern "C" void PackNibbleIntoHalfword(const void *v, u8 *dst, int f);
extern "C" void PackByteIntoHalfword(const void *v, u8 *dst, int f);
extern "C" void StoreSwappedHalfword(const void *v, u8 *dst, int f);
extern "C" u16 ComputeChannelMask(u8 *self, u32 a, u32 b);
extern "C" int GetActiveChannelMask_0201996c(u8 *self, int a);
extern "C" void CompleteChannelRequest(u8 *self, u32 a, int f);
extern "C" int WM_SetMPDataToPortEx(void *cb, u32 a, u8 *buf, u32 size, int b, int c, int d);
extern "C" void Wireless_CompleteChannelRequestWithCopy(void);

#define B(o) (*(u8 *)(self + (o)))
#define W(o) (*(u32 *)(self + (o)))

typedef u32 (*PackFn)(u8 *item, u8 *dst, u32 size);

extern "C" void WirelessUpdate(u8 *self) {
    u8 *cfg = target_021a2b34;
    DrainReceivedPackets(self);
    if (B(0x1515) == 0 && B(4) != 0x10) {
        if (B(4) == 0) {
            B(0x1515) = 1;
        } else {
            u32 s = DisableIrq();
            if (B(0x1514) >= 2 && GetChannelSlotValue(self, 0) != 0) {
                B(0x1515) = 1;
                UpdateChannelRecordQueue_0201bb20(self, B(4), 1);
            }
            SetIrqDisableBit(s);
        }
    }
    RemoveMarkedChannelEntries(self);
    ProcessChannelOwnerClose(self);
    if (*(u16 *)(self + 0x1518) != 0) {
        EnqueueChannelRecordsForMask(self, *(u16 *)(self + 0x1518));
        *(u16 *)(self + 0x1518) = 0;
    }
    DecrementChannelTimers(self);
    UpdateChildStates(self);
    if (HasPendingChannelRequests(self) != 0)
        return;
    ProcessSendResults(self);
    if (IsWirelessPeerIdle(self) == 0)
        return;
    ServiceSendQueue(self, self + 0x8f4);
    ServiceSendQueue(self, self + 0x944);
    int parent = B(4) == 0;
    u32 size = parent ? GetReceiveBufferSize(self) : GetSendBufferSize(self);
    u32 header = parent ? 4 : 2;
    u32 extra = *(u32 *)(cfg + 0x28) * (parent ? cfg[0x24] + 1 : 1);
    u32 room = size - (extra + header);
    if (size > W(0x1628))
        MemCopyWrapper(0x72b);
    W(0x1630) = 0;
    for (int i = 0;; i++) {
        int limit = cfg[0x34];
        if (limit < *(s32 *)(target_020c090c + 0x1c))
            limit = *(s32 *)(target_020c090c + 0x1c);
        if (!(i < limit))
            break;
        u8 *buf = W(0x1620) + W(0x1628) * i + (u8 *)0;
        if ((u32)(buf + size) > W(0x1620) + W(0x1624))
            MemCopyWrapper(0x747);
        u8 *body = buf + header;
        int stop = 1;
        for (u32 j = 0; j < header; j++)
            buf[j] = 0;
        u8 *item = SelectNextItem(self);
        if (item == 0) {
            if (parent) {
                PackNibbleIntoHalfword(target_020c090c + 8, buf, 0);
                PackByteIntoHalfword(target_020c090c + 4, buf, 0);
                StoreSwappedHalfword(target_020c090c, buf, 0);
            } else {
                PackNibbleIntoHalfword(target_020c090c + 6, buf, 0);
                PackByteIntoHalfword(target_020c090c + 2, buf, 0);
            }
        } else {
            u32 kind = *(u32 *)(item + 0x28);
            u32 slot = 10;
            *(u32 *)(item + 0x10) = room;
            u32 len = (*(PackFn *)(*(u8 **)item + 0x14))(item, body + extra, room);
            if (len >= 0x100)
                MemCopyWrapper(0x78f);
            if (parent) {
                u16 a = kind;
                PackNibbleIntoHalfword(&a, buf, 0);
                u16 b = len;
                PackByteIntoHalfword(&b, buf, 0);
                u16 c = ComputeChannelMask(self, *(u32 *)(item + 0x34), *(u32 *)(item + 0x24));
                StoreSwappedHalfword(&c, buf, 0);
            } else {
                u16 a = kind;
                PackNibbleIntoHalfword(&a, buf, 0);
                u16 b = len;
                PackByteIntoHalfword(&b, buf, 0);
            }
            u32 s = DisableIrq();
            for (u32 k = 0; k < 10; k++) {
                if (W(0x1634 + k * 16) == 0) {
                    slot = k;
                    break;
                }
            }
            if (slot >= 10)
                MemCopyWrapper(0x7ac);
            u32 *entry = (u32 *)(self + slot * 16 + 0x1634);
            entry[0] = (u32)item;
            entry[1] = len;
            entry[2] = W(0x162c);
            W(0x162c) = W(0x162c) == 0xffffffff ? 0 : W(0x162c) + 1;
            SetIrqDisableBit(s);
            s = DisableIrq();
            W(0x1630)++;
            SetIrqDisableBit(s);
            if (B(4) == 0 && GetActiveChannelMask_0201996c(self, 0) == 0) {
                CompleteChannelRequest(self, entry[2], 0);
            } else if (WM_SetMPDataToPortEx((void *)Wireless_CompleteChannelRequestWithCopy, entry[2], buf, (u16)size, 0xffff, 0xc, 2) == 2) {
                stop = 0;
            } else {
                CompleteChannelRequest(self, entry[2], 1);
            }
        }
        if (stop)
            return;
    }
}
