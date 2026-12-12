/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessRecord main_02081a58_usa_ProcessRecord
#define MemFill32_0209561c target_0209561c
#define RecoveredRoutine_02080ac0 target_02080ac0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef void (*FreeFunc)(u8 *);
extern "C" FreeFunc target_021cdb84;
extern "C" u32 target_0208158c(u8 *, u8 *);
extern "C" void MemFill32_0209561c(void *, int, int);
extern "C" void target_02080cf8(u8 *, u8 *);
extern "C" void target_0208129c(u8 *, u8 *);
extern "C" void RecoveredRoutine_02080ac0(u8 *, u8 *);
extern "C" void target_0208089c(u8 *, u8 *);
extern "C" void target_02081490(u8 *, u8 *);
extern "C" void target_02081a2c(u8 *, u8 *, u32);

extern "C" void ProcessRecord(u8 *self, u8 *rec)
{
    u32 state = self[0x455];
    u32 len;
    u32 type;
    u8 *p;

    if (state == 9) {
        target_021cdb84(rec);
        return;
    }
    len = (rec[3] << 8) + rec[4] + 5;
    type = rec[0];
    if (((u8)(state - 7) <= 1 && type != 0x15) || (type == 0x15 && len > 7)) {
        len = target_0208158c(self, rec);
        state = self[0x455];
        if (state == 9) {
            target_021cdb84(rec);
            return;
        }
    }
    p = rec + 5;
    len -= 5;
    switch (type) {
    case 0x14:
        if (*(u32 *)(self + 0x1d4) == 0) {
            self[0x455] = 9;
        } else {
            MemFill32_0209561c(self + 0x2e4, 0, 8);
            self[0x455] = 7;
        }
        break;
    case 0x15:
        if (p[0] == 2)
            self[0x455] = 9;
        break;
    case 0x16:
        for (;;) {
            u32 t = p[0];
            u32 n = (p[1] << 16) + (p[2] << 8) + p[3];
            p += 4;
            switch (t) {
            case 1:
                if (self[0x454] != 0 && state == 0)
                    target_02080cf8(self, p);
                break;
            case 2:
                RecoveredRoutine_02080ac0(self, p);
                break;
            case 0xb:
                target_0208089c(self, p);
                self[0x5ac] = 0;
                break;
            case 0xd:
                self[0x5ac] = 1;
                break;
            case 0xe:
                self[0x455] = 4;
                break;
            case 0x10:
                target_0208129c(self, p);
                break;
            case 0x14:
                target_02081490(self, p);
                break;
            default:
                self[0x455] = 9;
                break;
            }
            target_02081a2c(self, p - 4, n + 4);
            p += n;
            len -= n + 4;
            if (len == 0)
                break;
            state = self[0x455];
            if (state == 9)
                break;
        }
        break;
    case 0x17:
        *(u8 **)(self + 0x824) = rec;
        *(u32 *)(self + 0x82c) = 5;
        *(u32 *)(self + 0x828) = len + 5;
        self[0x456] = 1;
        return;
    default:
        self[0x455] = 9;
        break;
    }
    target_021cdb84(rec);
}
