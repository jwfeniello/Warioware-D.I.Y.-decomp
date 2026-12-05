typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

typedef void (*Callback)(void *self, u8 *obj);

extern "C" {
s16 target_0200e268(u8 *obj);
s16 target_0200e290(u8 *obj);
}

#define B(off) (*(u8 *)(obj + (off)))
#define W(off) (*(u32 *)(obj + (off)))
#define H(off) (*(s16 *)(obj + (off)))
#define BIT(off, n) ((B(off) >> (n)) & 1)
#define SET_COUNT(v) (B(0x1f) = (u8)((B(0x1f) & ~0x3f) | ((v) & 0x3f)))
#define CALL(off)                                                          \
    do {                                                                   \
        u32 adj_ = W((off) + 4);                                           \
        u8 *self_ = *(u8 **)(obj + 0x58) + ((s32)adj_ >> 1);               \
        Callback fn_;                                                      \
        if (adj_ & 1)                                                      \
            fn_ = *(Callback *)(*(u8 **)self_ + W(off));                   \
        else                                                               \
            fn_ = (Callback)W(off);                                        \
        fn_(self_, obj);                                                   \
    } while (0)

extern "C" int main_0200ea68_usa_UpdateButton(u8 *obj, int active, int pressed, int held,
                                               u8 notify, u8 notifyMove, int result)
{
    B(0x21) |= 4;
    if (result != 0 && BIT(0x21, 1) == 0)
        return 1;
    B(0x21) &= ~4;

    if (active == 0) {
        B(0x1f) &= ~0x3f;
        if (BIT(0x21, 4) && BIT(0x21, 6) && W(0x64) != 0 && notify != 0)
            CALL(0x64);
        if (W(0x74) != 0 && notify != 0)
            CALL(0x74);
        B(0x21) &= ~0x10;
        B(0x21) &= ~0x60;
        return result;
    }

    if (pressed != 0 && held == 0 && BIT(0x21, 4) == 0 && BIT(0x21, 5) && W(0x84) != 0)
        CALL(0x84);

    if (BIT(0x21, 5)) {
        if (notifyMove != 0) {
            if (BIT(0x21, 4) == 0 && pressed == 0) {
                if (W(0x94) != 0)
                    CALL(0x94);
            } else {
                if (W(0x8c) != 0)
                    CALL(0x8c);
            }
        }
    } else {
        H(0x50) = H(0x10);
        H(0x52) = H(0x12);
        H(0x54) = target_0200e268(obj);
        H(0x56) = target_0200e290(obj);
    }

    if (pressed != 0) {
        if (held != 0) {
            B(0x21) |= 0x40;
            if (W(0x6c) != 0) {
                SET_COUNT(B(0x22) & 0x1f);
                CALL(0x6c);
                result = (result != 0 || BIT(0x20, 6) == 0) ? 1 : 0;
            }
        } else {
            u32 count = B(0x1f) & 0x3f;
            if (count != 0) {
                count = (count - 1) & 0x3f;
                SET_COUNT(count);
                if (count == 0) {
                    if (W(0x9c) != 0)
                        CALL(0x9c);
                    SET_COUNT(B(0x23) & 0x1f);
                }
            }
        }
    } else {
        B(0x1f) &= ~0x3f;
        if (BIT(0x21, 4) && W(0x7c) != 0)
            CALL(0x7c);
    }
    B(0x21) = (u8)((B(0x21) & ~0x10) | ((pressed & 1) << 4) | 0x20);
    return result;
}
