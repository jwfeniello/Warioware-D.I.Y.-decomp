/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadRecord main_02081cd8_usa_ReadRecord
#define tcp_read_raw_nbytes target_020819c0
#define CPSi_TcpReadRaw target_0207e2d4
#define CPSi_SocConsumeRaw target_0207e3b4
#define client_hello_v2 target_02080c30
#define update_digest target_02081a2c
#define ProcessRecord target_02081a58
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef u8 *(*AllocFunc)(u32);
typedef void (*FreeFunc)(u8 *);
extern "C" AllocFunc target_021cdb58;
extern "C" FreeFunc target_021cdb84;
extern "C" u8 *CPSi_TcpReadRaw(u32 *, u8 *);
extern "C" void CPSi_SocConsumeRaw(int, u8 *);
extern "C" int tcp_read_raw_nbytes(u8 *, u32, u8 *);
extern "C" void client_hello_v2(u8 *, u8 *);
extern "C" void update_digest(u8 *, u8 *, u32);
extern "C" void ProcessRecord(u8 *, u8 *);

#pragma optimize_for_size off
extern "C" u32 ReadRecord(u8 *conn)
{
    u8 *self = *(u8 **)(conn + 0xc);
    u32 n;
    u8 *hdr;
    u8 *buf;

    do {
        hdr = CPSi_TcpReadRaw(&n, conn);
        if (n == 0) {
            self[0x455] = 9;
            return 9;
        }
    } while (n < 5);
    if (hdr[0] == 0x80) {
        if (self[0x454] != 0 && self[0x455] == 0) {
            n = hdr[1];
            CPSi_SocConsumeRaw(2, conn);
            buf = target_021cdb58(n);
            if (buf == 0) {
                self[0x455] = 9;
                return 9;
            }
            if (tcp_read_raw_nbytes(buf, n, conn) != 0 || buf[0] != 1)
                self[0x455] = 9;
            else
                client_hello_v2(self, buf + 1);
            update_digest(self, buf, n);
            target_021cdb84(buf);
        } else {
            self[0x455] = 9;
        }
    } else {
        n = (hdr[3] << 8) + hdr[4] + 5;
        if (n > 0x4805) {
            self[0x455] = 9;
            return 9;
        }
        buf = target_021cdb58(n);
        if (buf == 0) {
            self[0x455] = 9;
            return 9;
        }
        if (tcp_read_raw_nbytes(buf, n, conn) != 0) {
            target_021cdb84(buf);
            self[0x455] = 9;
            return 9;
        }
        ProcessRecord(self, buf);
    }
    return self[0x455];
}
