/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReceiveChannelPacket main_0201d00c_usa_ReceiveChannelPacket
#define MemCopyWrapper target_0201856c
#define EnqueueChannelPacketRecord target_0201bde8
#define GetPacketType target_0201d344
#define GetPacketHighByte target_0201d360
#define GetPacketNibble target_0201d380
#define GetPendingByteCount target_02018be8
#define ReceiveChannelPacketData target_0201ce00
#define GetReceiveBufferSize target_0201d3ec
#define GetSendBufferSize target_0201d454
#define HandleChannelPacketCommand target_0201c1dc
#define ResetChannelRequest target_020186dc
#define CloseChannelSlotsForOwner target_02019e10
/* NAMES END */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
struct Chan;
struct ChanVtbl { void *p0, *p4, *p8, *pc; void (*receive)(Chan *, u8 *, int, int); };
struct Chan {
    ChanVtbl *vtbl; u8 pad04[8]; int xc; int x10; u32 x14; int x18; u32 x1c; u8 x20; u8 x21;
    u8 pad22[6]; int x28; int x2c; int x30; u8 x34;
};
struct Global { u8 pad[0x24]; u8 x24; u8 pad25[3]; int x28; };
#define SLOT(s, i) (((Chan **)((s) + 0x16d4))[i])
extern "C" Global *target_021a2b34;
extern "C" int GetReceiveBufferSize(u8 *);
extern "C" int GetSendBufferSize(u8 *);
extern "C" void MemCopyWrapper(int, ...);
extern "C" void GetPacketType(u8 *, int);
extern "C" int GetPacketHighByte(u8 *, int);
extern "C" int GetPacketNibble(u8 *, int);
extern "C" int GetPendingByteCount(Chan *);
extern "C" void HandleChannelPacketCommand(u8 *, u8 *, int);
extern "C" void EnqueueChannelPacketRecord(u8 *, Chan *);
extern "C" void ReceiveChannelPacketData(u8 *, Chan *, int);
extern "C" void ResetChannelRequest(Chan *);
extern "C" void CloseChannelSlotsForOwner(u8 *, Chan *);

extern "C" void ReceiveChannelPacket(u8 *s, int idx, u8 *pkt, int len)
{
    Global *g = target_021a2b34;
    int isZero = idx == 0;
    int total = isZero ? GetReceiveBufferSize(s) : GetSendBufferSize(s);
    int hdr = isZero ? 4 : 2;
    int mult = isZero ? g->x24 + 1 : 1;
    int skip = g->x28 * mult;
    int size = total - (skip + hdr);
    u8 *body = pkt + hdr;
    if (total != len) MemCopyWrapper(0x1162, body, 0, skip + hdr);
    u32 mask;
    int arg, type;
    if (isZero) {
        GetPacketType(pkt, 0);
        arg = GetPacketHighByte(pkt, 0);
        mask = *(u16 *)(pkt + 2);
        type = GetPacketNibble(pkt, 0);
    } else {
        GetPacketType(pkt, 0);
        arg = GetPacketHighByte(pkt, 0);
        mask = 1;
        type = GetPacketNibble(pkt, 0);
    }
    if (!(mask & (1 << s[4]))) return;
    if (type == 0xd || type == 0xe) {
        int isE = type == 0xe;
        Chan *ch = (Chan *)((isE ? s + 0xf54 : s + 0x994) + idx * 0x5c);
        ch->x10 = size;
        ch->x1c = 0x100;
        ch->vtbl->receive(ch, body + skip, size, arg);
        if (ch->xc != 0 && !GetPendingByteCount(ch)) {
            HandleChannelPacketCommand(s, (u8 *)ch + 0x3c, idx);
            if (!isE) EnqueueChannelPacketRecord(s, ch);
            ReceiveChannelPacketData(s, ch, ch->x18);
            if (ch->x20 == 0) MemCopyWrapper(0x11c2);
            ch->x21 = 1;
            ResetChannelRequest(ch);
            return;
        }
        if (ch->x14 < ch->x1c) return;
        if (isE) MemCopyWrapper(0x11d1);
        EnqueueChannelPacketRecord(s, ch);
        return;
    }
    if ((u32)type > 0xc) return;
    if (s[0x1515] == 0) return;
    Chan *it = 0;
    for (u32 i = 0; i < 16; i++) {
        Chan *c = SLOT(s, i);
        if (c != 0 && idx == c->x2c && type == c->x28) { it = c; break; }
    }
    if (it == 0 || it->x34 == 0) return;
    it->x10 = size;
    it->x1c = 0x100;
    it->vtbl->receive(it, body + skip, size, arg);
    if (it->xc != 0 && !GetPendingByteCount(it)) {
        EnqueueChannelPacketRecord(s, it);
        ReceiveChannelPacketData(s, it, it->x18);
        if (it->x20 == 0) MemCopyWrapper(0x1206);
        it->x21 = 1;
        CloseChannelSlotsForOwner(s, it);
        return;
    }
    if (it->x14 >= it->x1c) EnqueueChannelPacketRecord(s, it);
}
