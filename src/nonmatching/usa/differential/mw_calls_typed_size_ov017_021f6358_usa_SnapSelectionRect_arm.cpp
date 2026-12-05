typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern u8 target_020c975c[];
s32 target_021f5d68(u8 *self, s32 x);
s32 target_021f5da8(u8 *self, s32 y);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
#define STATE FLD(self, 0x1cd94, u32)
#define X0 FLD(self, 0x1dda0, s32)
#define Y0 FLD(self, 0x1dda4, s32)
#define X1 FLD(self, 0x1dda8, s32)
#define Y1 FLD(self, 0x1ddac, s32)
#define SNAP(v) (((v) + 4) & ~7)

#define ORDER(a, b)                  \
    if ((a) < (b)) {                 \
        (a) = SNAP(a);               \
        (b) = SNAP(b) - 1;           \
    } else {                         \
        (a) = SNAP(a) - 1;           \
        (b) = SNAP(b);               \
    }
#define ORDER_STRICT(a, b)           \
    if ((a) < (b)) {                 \
        (a) = SNAP(a);               \
        (b) = SNAP(b) - 1;           \
    } else if ((a) > (b)) {          \
        (a) = SNAP(a) - 1;           \
        (b) = SNAP(b);               \
    }

extern "C" void ov017_021f6358_usa_SnapSelectionRect(u8 *self)
{
    u32 keys = target_020c975c[0x78] != 0 ? FLD(target_020c975c, 0, u32) : 0;
    if (!(keys & 0x300)) return;

    switch (STATE) {
    case 4:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        ORDER(X0, X1);
        ORDER(Y0, Y1);
        break;
    case 2:
    case 17:
        X0 = SNAP(X0);
        Y0 = SNAP(Y0);
        X1 = SNAP(X1);
        Y1 = SNAP(Y1);
        break;
    case 8:
    case 9:
    case 10:
        X0 = SNAP(X0);
        X1 = SNAP(X1);
        Y0 = SNAP(Y0);
        Y1 = SNAP(Y1);
        ORDER_STRICT(X0, X1);
        ORDER_STRICT(Y0, Y1);
        break;
    }

    if (STATE == 8 || STATE == 9 || STATE == 10) {
        X0 = target_021f5d68(self, X0);
        Y0 = target_021f5da8(self, Y0);
        X1 = target_021f5d68(self, X1);
        Y1 = target_021f5da8(self, Y1);
    }
}
