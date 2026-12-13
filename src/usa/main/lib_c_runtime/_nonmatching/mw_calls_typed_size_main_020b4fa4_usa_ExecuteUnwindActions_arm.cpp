/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExecuteUnwindActions main_020b4fa4_usa_ExecuteUnwindActions
#define DecodeSignedNumber target_020b497c
#define DecodeUnsignedNumber target_020b4a08
#define CallTerminate target_020b646c
#define RestoreUnwindRegisters target_020b666c
#define FindExceptionRecord target_020b4af8
#define ReadExceptionActionEntry target_020b66c8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
// The comparison sees 020b666c read r2; retail always holds the null action pointer there.
u8 *RestoreUnwindRegisters(u8 *, u8 *, u8 *);
void FindExceptionRecord(u8 *, u8 *);
void CallTerminate(void);
void ReadExceptionActionEntry(u8 *, u8 *);
u8 *DecodeSignedNumber(u8 *, u32 *);
u8 *DecodeUnsignedNumber(u8 *, u32 *);
}

typedef void (*Action2)(u32, u32);
typedef void (*Action1)(u32);

#define R32(q) ((u32)(q)[0] | ((u32)(q)[1] << 8) | ((u32)(q)[2] << 16) | ((u32)(q)[3] << 24))
#define BASE (*(u8 **)(ctx + 0x18))
#define REG(n) (*(u32 *)(ctx + 0x1c + (n) * 4))
#define VAL(flag, n) ((flag) ? REG(n) : *(u32 *)(BASE + (n)))
#define CUR (*(u8 **)(st + 8))
#define L(off) v[((off) - 4) / 4]

// Interprets exception-unwinding actions until the stop action is reached.
extern "C" void ExecuteUnwindActions(u8 *ctx, u8 *st, u8 *stop) {
    u32 v[40];
    for (;;) {
        u8 *p;
        while ((p = CUR) == 0) {
            FindExceptionRecord(RestoreUnwindRegisters(ctx, st, p), st);
            if (*(u32 *)(st + 4) == 0)
                CallTerminate();
            ReadExceptionActionEntry(ctx, st);
        }
        u8 op = *p;
        switch (op & 0x1f) {
        case 1:
            DecodeSignedNumber(p + 1, &L(0xa0));
            CUR = CUR + L(0xa0);
            break;
        case 2: {
            u8 *q = DecodeSignedNumber(p + 1, &L(0x9c));
            ((Action2)R32(q))((u32)(BASE + L(0x9c)), (u32)-1);
            CUR = q + 4;
            break;
        }
        case 3: {
            int flag = op & 0x40;
            u8 *q = DecodeSignedNumber(p + 1, &L(0x94));
            q = DecodeSignedNumber(q, &L(0x98));
            Action2 fn = (Action2)R32(q);
            u8 *next = q + 4;
            u8 c = flag ? (u8)REG(L(0x94)) : *(BASE + L(0x94));
            if (c)
                fn((u32)(BASE + L(0x98)), (u32)-1);
            CUR = next;
            break;
        }
        case 4: {
            int flag = op & 0x20;
            u8 *q = DecodeSignedNumber(p + 1, &L(0x90));
            Action2 fn = (Action2)R32(q);
            u8 *next = q + 4;
            fn(VAL(flag, L(0x90)), (u32)-1);
            CUR = next;
            break;
        }
        case 5: {
            u8 *q = DecodeSignedNumber(p + 1, &L(0x84));
            q = DecodeUnsignedNumber(q, &L(0x88));
            q = DecodeUnsignedNumber(q, &L(0x8c));
            u32 n = L(0x88);
            u8 *e = BASE + L(0x84) + n * L(0x8c);
            Action2 fn = (Action2)R32(q);
            u8 *next = q + 4;
            if (n) {
                do {
                    e -= L(0x8c);
                    fn((u32)e, (u32)-1);
                } while (--n);
            }
            CUR = next;
            break;
        }
        case 6:
        case 7: {
            int flag = op & 0x20;
            int kind = op & 0x1f;
            u8 *q = DecodeSignedNumber(p + 1, &L(kind == 6 ? 0x7c : 0x74));
            q = DecodeSignedNumber(q, &L(kind == 6 ? 0x80 : 0x78));
            Action2 fn = (Action2)R32(q);
            u8 *next = q + 4;
            u32 a = kind == 6 ? L(0x7c) : L(0x74);
            u32 b = kind == 6 ? L(0x80) : L(0x78);
            fn(VAL(flag, a) + b, kind == 6 ? 0 : (u32)-1);
            CUR = next;
            break;
        }
        case 8: {
            int flag = op & 0x20;
            u8 *q = DecodeSignedNumber(p + 1, &L(0x68));
            q = DecodeSignedNumber(q, &L(0x6c));
            q = DecodeSignedNumber(q, &L(0x70));
            Action2 fn = (Action2)R32(q);
            u8 *next = q + 4;
            short c = (op & 0x40) ? (short)REG(L(0x68)) : *(short *)(BASE + L(0x68));
            if (c)
                fn(VAL(flag, L(0x6c)) + L(0x70), (u32)-1);
            CUR = next;
            break;
        }
        case 9: {
            int flag = op & 0x20;
            u8 *q = DecodeSignedNumber(p + 1, &L(0x58));
            q = DecodeSignedNumber(q, &L(0x5c));
            q = DecodeUnsignedNumber(q, &L(0x60));
            q = DecodeUnsignedNumber(q, &L(0x64));
            Action2 fn = (Action2)R32(q);
            u8 *next = q + 4;
            u32 e = VAL(flag, L(0x58)) + L(0x5c);
            u32 n = L(0x60);
            e += n * L(0x64);
            if (n) {
                do {
                    e -= L(0x64);
                    fn(e, (u32)-1);
                } while (--n);
            }
            CUR = next;
            break;
        }
        case 10: {
            int flag = op & 0x20;
            u8 *q = DecodeSignedNumber(p + 1, &L(0x54));
            Action1 fn = (Action1)R32(q);
            u8 *next = q + 4;
            fn(VAL(flag, L(0x54)));
            CUR = next;
            break;
        }
        case 11: {
            int flag = op & 0x20;
            u8 *q = DecodeSignedNumber(p + 1, &L(0x4c));
            q = DecodeSignedNumber(q, &L(0x50));
            Action1 fn = (Action1)R32(q);
            u8 *next = q + 4;
            u8 c = (op & 0x40) ? (u8)REG(L(0x4c)) : *(BASE + L(0x4c));
            if (c)
                fn(VAL(flag, L(0x50)));
            CUR = next;
            break;
        }
        case 12: {
            if (stop == p)
                return;
            u8 *q = DecodeUnsignedNumber(p + 5, &L(0x44));
            CUR = DecodeSignedNumber(q, &L(0x48));
            break;
        }
        case 13: {
            u8 *q = DecodeSignedNumber(p + 1, &L(0x40));
            u32 *ent = (u32 *)(BASE + L(0x40));
            u32 fn = ent[2];
            if (fn) {
                if (*(u32 *)(ctx + 4) == ent[0])
                    *(u32 *)(ctx + 8) = fn;
                else
                    ((Action2)fn)(ent[0], (u32)-1);
            }
            CUR = q;
            break;
        }
        case 15: {
            if (stop == p)
                return;
            u8 *q = DecodeUnsignedNumber(p + 1, &L(0x34));
            q = DecodeUnsignedNumber(q, &L(0x38));
            q = DecodeSignedNumber(q, &L(0x3c));
            CUR = q + L(0x34) * 4;
            break;
        }
        case 16: {
            int flag = op & 0x20;
            u8 *q = DecodeSignedNumber(p + 1, &L(0x24));
            q = DecodeSignedNumber(q, &L(0x28));
            L(0x30) = R32(q);
            q = DecodeSignedNumber(q + 4, &L(0x2c));
            Action2 fn = (Action2)R32(q);
            u8 *next = q + 4;
            fn(VAL(flag, L(0x24)) + L(0x28), L(0x30) + L(0x2c));
            CUR = next;
            break;
        }
        case 17: {
            int flag = op & 0x20;
            u8 *q = DecodeSignedNumber(p + 1, &L(0x14));
            q = DecodeSignedNumber(q, &L(0x1c));
            int flag2 = *q++ & 0x20;
            q = DecodeSignedNumber(q, &L(0x18));
            q = DecodeSignedNumber(q, &L(0x20));
            Action2 fn = (Action2)R32(q);
            u8 *next = q + 4;
            u32 a = VAL(flag, L(0x14));
            u32 b = VAL(flag2, L(0x18));
            fn(a + L(0x1c), b + L(0x20));
            CUR = next;
            break;
        }
        case 18: {
            int flag = op & 0x20;
            u8 *q = DecodeSignedNumber(p + 1, &L(0x8));
            int flag2 = *q++ & 0x20;
            q = DecodeSignedNumber(q, &L(0xc));
            q = DecodeUnsignedNumber(q, &L(0x10));
            Action2 fn = (Action2)R32(q);
            u8 *next = q + 4;
            u32 a = VAL(flag, L(0x8));
            u32 b = VAL(flag2, L(0xc));
            u32 e = a + b;
            u32 n = b / L(0x10);
            if (n) {
                do {
                    e -= L(0x10);
                    fn(e, (u32)-1);
                } while (--n);
            }
            CUR = next;
            break;
        }
        case 19:
            CUR = DecodeSignedNumber(p + 1, &L(0x4));
            break;
        default:
            CallTerminate();
            break;
        }
        if (op & 0x80)
            CUR = 0;
    }
}
