/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadRecord main_02081cd8_usa_ReadRecord
#define ProcessRecord target_02081a58
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef u8 *(*AllocFunc)(u32);
typedef void (*FreeFunc)(u8 *);
extern "C" AllocFunc target_021cdb58;
extern "C" FreeFunc target_021cdb84;
extern "C" u8 *target_0207e2d4(u32 *, u8 *);
extern "C" void target_0207e3b4(int, u8 *);
extern "C" int target_020819c0(u8 *, u32, u8 *);
extern "C" void target_02080c30(u8 *, u8 *);
extern "C" void target_02081a2c(u8 *, u8 *, u32);
extern "C" void ProcessRecord(u8 *, u8 *);

#pragma optimize_for_size off
extern "C" u32 ReadRecord(u8 *conn)
{
    u8 *self = *(u8 **)(conn + 0xc);
    u32 n;
    u8 *hdr;
    u8 *buf;

    do {
        hdr = target_0207e2d4(&n, conn);
        if (n == 0) {
            self[0x455] = 9;
            return 9;
        }
    } while (n < 5);
    if (hdr[0] == 0x80) {
        if (self[0x454] != 0 && self[0x455] == 0) {
            n = hdr[1];
            target_0207e3b4(2, conn);
            buf = target_021cdb58(n);
            if (buf == 0) {
                self[0x455] = 9;
                return 9;
            }
            if (target_020819c0(buf, n, conn) != 0 || buf[0] != 1)
                self[0x455] = 9;
            else
                target_02080c30(self, buf + 1);
            target_02081a2c(self, buf, n);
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
        if (target_020819c0(buf, n, conn) != 0) {
            target_021cdb84(buf);
            self[0x455] = 9;
            return 9;
        }
        ProcessRecord(self, buf);
    }
    return self[0x455];
}
