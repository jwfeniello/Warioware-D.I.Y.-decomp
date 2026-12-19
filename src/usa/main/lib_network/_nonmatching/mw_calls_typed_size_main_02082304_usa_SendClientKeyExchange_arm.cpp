/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define send_client_key_exchange main_02082304_usa_SendClientKeyExchange
#define CPSi_big_from_char target_02084a50
#define CPSi_TcpWrite2Raw target_0207e57c
#define set_random target_02081e78
#define send_client_key_exchange_data_020ba8c0 target_020ba8c0
#define MemCopyAsm target_020956d8
#define enter_computebound target_0207fe70
#define CPSi_big_power target_0208443c
#define exit_computebound target_0207febc
#define update_digest target_02081a2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef u8 *(*AllocFunc)(u32);
typedef void (*FreeFunc)(void *);
extern "C" AllocFunc target_021cdb58;
extern "C" FreeFunc target_021cdb84;
extern "C" u8 send_client_key_exchange_data_020ba8c0[];
extern "C" void CPSi_TcpWrite2Raw(void *, u32, int, int, u8 *);
extern "C" void set_random(u8 *, s32);
extern "C" void MemCopyAsm(void *, void *, u32);
extern "C" void CPSi_big_from_char(u16 *, void *, s32, s32);
extern "C" u32 enter_computebound(void);
extern "C" void CPSi_big_power(u16 *, u16 *, u16 *, s32, u16 *);
extern "C" void exit_computebound(u32);
extern "C" void update_digest(u8 *, u8 *, s32);

extern "C" void send_client_key_exchange(u8 *conn)
{
    u8 *self = *(u8 **)(conn + 0xc);
    s32 k;
    s32 words;
    u8 *msg;
    u16 *big;
    u16 *a;
    u16 *b;
    u16 *c;
    u8 *out;
    u8 *p;
    u32 lock;
    s32 i;

    if (self[0x5ac] != 0)
        CPSi_TcpWrite2Raw(send_client_key_exchange_data_020ba8c0, 7, 0, 0, conn);
    self[0] = 3;
    self[1] = 0;
    set_random(self + 2, 0x2e);
    k = *(s32 *)(self + 0x594);
    words = (s32)((u32)k << 1) / 2;
    msg = target_021cdb58(k);
    if (msg == 0) {
        self[0x455] = 9;
        return;
    }
    msg[0] = 0;
    msg[1] = 2;
    set_random(msg + 2, k - 0x33);
    msg[k - 0x31] = 0;
    MemCopyAsm(self, msg + k - 0x30, 0x30);
    big = (u16 *)target_021cdb58(words << 3);
    if (big == 0) {
        target_021cdb84(msg);
        self[0x455] = 9;
        return;
    }
    a = big + words;
    b = a + words;
    c = b + words;
    CPSi_big_from_char(a, msg, k, words);
    CPSi_big_from_char(b, self + 0x598, *(s32 *)(self + 0x5a0), words);
    CPSi_big_from_char(c, self + 0x494, k, words);
    lock = enter_computebound();
    CPSi_big_power(big, a, b, words, c);
    exit_computebound(lock);
    out = target_021cdb58(k + 0x49);
    if (out == 0) {
        target_021cdb84(msg);
        target_021cdb84(big);
        self[0x455] = 9;
        return;
    }
    out[0] = 0x16;
    out[1] = 3;
    out[2] = 0;
    out[3] = (u8)((k + 4) >> 8);
    out[4] = (u8)(k + 4);
    out[5] = 0x10;
    out[6] = (u8)(k >> 16);
    out[7] = (u8)(k >> 8);
    out[8] = (u8)k;
    p = out + 9;
    if (k & 1) {
        *p++ = (u8)big[k / 2];
    }
    for (i = k / 2 - 1; i >= 0; i--) {
        *p++ = (u8)(big[i] >> 8);
        *p++ = (u8)big[i];
    }
    CPSi_TcpWrite2Raw(out, k + 9, 0, 0, conn);
    update_digest(self, out + 5, k + 4);
    target_021cdb84(out);
    target_021cdb84(big);
    target_021cdb84(msg);
}
