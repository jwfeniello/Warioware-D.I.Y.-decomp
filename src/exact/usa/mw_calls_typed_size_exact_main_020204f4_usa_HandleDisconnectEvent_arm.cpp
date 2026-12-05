typedef unsigned char u8; typedef unsigned short u16;
extern "C" void target_0201ef74(u8 *, int);
extern "C" void target_0201ef1c(u8 *, int);
extern "C" void target_0201eef0(u8 *, int);
extern "C" void target_0201f2f0(u8 *, int);

extern "C" void main_020204f4_usa_HandleDisconnectEvent(u8 *s, u8 *e)
{
    u16 status = *(u16 *)(e + 2);
    if (status != 0) {
        switch (status) { case 9: return; case 0xd: return; case 0xf: return; }
        target_0201ef74(s, 5);
        target_0201ef1c(s, 6);
        return;
    }
    switch (*(u16 *)(e + 4)) {
    case 0xa:
        target_0201eef0(s, 6);
        target_0201f2f0(s, 1);
        return;
    case 0xc:
        return;
    case 0xd:
        return;
    case 0x1a:
        break;
    }
    target_0201ef74(s, 5);
    target_0201ef1c(s, 6);
}
