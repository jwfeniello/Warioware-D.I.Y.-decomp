typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

struct TextArgs {
    u32 unk0;
    u8 *text;
    u32 rest[0x11];
};

extern "C" void target_020b68d0(void *buf, s32 size);
extern "C" u8 *target_0200c3cc(void *obj, s32 id);
extern "C" void target_0200c034(TextArgs *args);
extern "C" void target_0200c05c(TextArgs *args);
extern "C" void target_0200c250(TextArgs *args, s32 index, void *value);
extern "C" void target_0200c084(TextArgs *args, void *text);
extern "C" u8 *target_021f3ae0(void *self, void *data, u8 kind);
extern "C" s32 target_0202d690(void *data, s32 offset, s32 bits);
extern "C" s32 target_0202d6f8(void *data, s32 offset, s32 bits);
extern "C" s32 target_021e389c(s32 value, s32 min, s32 max);
extern "C" void *target_02030f94(void *table, u32 index);
extern "C" void *target_02031018(void *table, u32 a, s32 b);
extern "C" s32 target_02206258(void *self);
extern "C" void target_020ab084(void *buf, const void *fmt, ...);
extern "C" void target_0200b574(void *dst, void *src, s32 mode);
extern "C" s32 target_0200b678(void *font, s32 a, u8 *text, s32 b);
extern "C" s32 target_0200bfd4(void *a, s32 b, s32 c, s32 d, u8 *text, void *cb, s32 e, s32 f);
extern "C" void target_0200b9d8(void);
extern "C" void target_02205fc4(void *self, s32 a, s32 b, s32 c, s32 d, void *e, s32 f, s32 g);
extern "C" void target_021f8fe4(void *self, s32 x, s32 y, s32 kind);

extern "C" u8 target_021a2760[];
extern "C" u8 target_021cad24[];
extern "C" void *target_021cb850;
extern "C" u8 target_0220f364[];
extern "C" u8 target_0220f36c[];
extern "C" u8 target_021a0a50[];

#define TABLE_B2C (*(void **)(target_021cad24 + 0xb2c))
#define SELF_768(s) (*(u32 *)((u8 *)(s) + 0x2b768))

#define FormatId(self, data, offset, buf)                                        \
    do {                                                                         \
        s32 v_ = target_0202d6f8(data, offset, 8);                               \
        if (v_ < target_02206258(self)) {                                        \
            s32 a_ = target_0202d6f8(data, offset, 8);                           \
            s32 b_ = target_0202d6f8(data, offset, 8);                           \
            target_020ab084(buf, target_0220f364, b_ / 4 + 1, a_ % 4 + 1);       \
        } else {                                                                 \
            u8 *s_ = target_0200c3cc(target_021a2760, 0x1401a7);                \
            target_020ab084(buf, target_0220f36c, s_);                           \
        }                                                                        \
    } while (0)

extern "C" s32 ov019_021f3fd4_usa_Function(void *self, s32 enabled, void *data, void *dest,
                                           void *arg4, s32 x, s32 y, u8 kind, void *p8, void *p9)
{
    TextArgs args;
    u8 buf24[0x40];
    u8 bufB0[0x80];
    u8 buf130[0x80];
    u8 *text;
    u8 *defaultText;
    u8 *altText;
    s32 alt;
    s32 v;

    target_020b68d0(buf130, 0x80);
    target_020b68d0(bufB0, 0x80);
    defaultText = target_0200c3cc(target_021a2760, 0x1401a8);
    altText = target_0200c3cc(target_021a2760, 0x1401a9);
    target_0200c034(&args);
    target_0200c250(&args, 0, p8);
    target_0200c250(&args, 1, p9);
    text = target_021f3ae0(self, data, kind);
    alt = target_021e389c(target_0202d690(data, 0x34, 2), 0, 2) == 1;
    if (alt) {
        text = target_0200c3cc(target_021a2760, kind + 0x1401ab);
    }

    switch (target_021e389c(target_0202d690(data, 0, 4), 0, 7)) {
    case 1:
        v = target_021e389c(target_0202d690(data, 4, 2), 0, 2);
        if (v == 0) {
            target_0200c250(&args, 2, target_02030f94(TABLE_B2C, SELF_768(self)));
        } else if (v != 1) {
            target_0200c250(&args, 0, defaultText);
        }
        break;
    case 2:
        v = target_021e389c(target_0202d690(data, 4, 8), 0, 2);
        if (v == 0) {
            if (target_0202d6f8(data, 0xc, 8) == 0x41) {
                target_0200c250(&args, 0, defaultText);
            } else {
                FormatId(self, data, 0xc, buf130);
                target_0200c250(&args, 6, buf130);
            }
        } else if (v == 1) {
            if (target_0202d6f8(data, 0xc, 8) == 0x41) {
                target_0200c250(&args, 0, defaultText);
                target_0200c084(&args, text);
            } else {
                FormatId(self, data, 0xc, buf130);
                FormatId(self, data, 0x14, bufB0);
                target_0200c250(&args, 6, buf130);
                target_0200c250(&args, 7, bufB0);
            }
        } else {
            target_0200c250(&args, 6, defaultText);
        }
        break;
    case 3:
        target_0200c250(&args, 1, target_02030f94(target_021cb850, SELF_768(self)));
        v = target_021e389c(target_0202d690(data, 4, 2), 0, 2);
        if (v == 0 || v == 1) {
            v = target_021e389c(target_0202d690(data, 0x32, 2), 0, 2);
            if (v == 0) {
                if (target_021e389c(target_0202d690(data, 6, 4), 0, 0xe) != 0xf) {
                    v = target_021e389c(target_0202d690(data, 6, 4), 0, 0xe);
                    target_0200c250(&args, 2, target_02030f94(target_021cb850, v));
                }
            } else if (v == 1) {
                target_0200c250(&args, 8, altText);
            } else {
                target_0200c250(&args, 2, defaultText);
            }
        } else {
            target_0200c250(&args, 2, defaultText);
        }
        break;
    case 4:
        v = target_021e389c(target_0202d690(data, 0xc, 4), 0, 0xf);
        if (v >= 0 && v < 0xf) {
            v = target_021e389c(target_0202d690(data, 0xc, 4), 0, 0xf);
            target_0200c250(&args, 2, target_02030f94(TABLE_B2C, v));
        }
        break;
    case 5:
        v = target_021e389c(target_0202d690(data, 4, 8), 0, 2);
        if (v == 0) {
            if ((u32)target_021e389c(target_0202d690(data, 0xc, 8), 0, 4) < 4) {
                v = target_021e389c(target_0202d690(data, 0xc, 8), 0, 3);
                target_0200c250(&args, 3, target_02031018(TABLE_B2C, SELF_768(self), v));
            } else {
                target_0200c250(&args, 3, defaultText);
            }
        } else if (v != 1) {
            target_0200c250(&args, 3, defaultText);
        }
        break;
    }

    if (enabled != 0 && text != 0) {
        s32 width;
        s32 mark;
        s32 cross;
        s32 mode;

        target_0200c084(&args, text);
        width = target_0200bfd4(dest, x, y, 2, args.text, (void *)target_0200b9d8, 0, kind);
        mark = 0;
        cross = 0;
        mode = 0;
        if (!alt) {
            switch (target_021e389c(target_0202d690(data, 0, 4), 0, 7)) {
            case 1:
                if (enabled != 0 && text != 0) {
                    v = target_021e389c(target_0202d690(data, 4, 2), 0, 2);
                    if (v != 0 && v != 1) {
                        mark = 1;
                    }
                }
                break;
            case 2:
                v = target_021e389c(target_0202d690(data, 4, 8), 0, 2);
                if (v == 0 || v == 1) {
                    if (target_0202d6f8(data, 0xc, 8) == 0x41) {
                        mark = 1;
                        mode = 0;
                    }
                } else {
                    mark = 1;
                    mode = 6;
                }
                break;
            case 3:
                v = target_021e389c(target_0202d690(data, 4, 2), 0, 2);
                if (v == 0 || v == 1) {
                    v = target_021e389c(target_0202d690(data, 0x32, 2), 0, 2);
                    if (v == 0) {
                        break;
                    }
                    if (v == 1) {
                        s16 a = target_0202d6f8(data, 0x28, 10);
                        s16 b = target_0202d6f8(data, 0x1e, 10);
                        s16 c = target_0202d6f8(data, 0x14, 10);
                        s16 d = target_0202d6f8(data, 10, 10);
                        s32 w;
                        target_0200b574(buf24, text, 8);
                        target_0200c084(&args, buf24);
                        w = target_0200b678(target_021a0a50, 0, args.text, 0);
                        target_02205fc4(self, d, c, b, a, arg4, width + w, y - 2);
                    } else {
                        mark = 1;
                        mode = 2;
                    }
                } else {
                    mark = 1;
                    mode = 2;
                }
                break;
            case 4:
                if (target_021e389c(target_0202d690(data, 0xc, 4), 0, 0xf) == 0xf) {
                    cross = 1;
                } else if (target_021e389c(target_0202d690(data, 0x10, 8), 0, 4) == 4) {
                    cross = 1;
                }
                break;
            case 5:
                if (target_021e389c(target_0202d690(data, 4, 8), 0, 2) == 2) {
                    cross = 1;
                } else if (target_021e389c(target_0202d690(data, 4, 8), 0, 2) == 0) {
                    if (target_021e389c(target_0202d690(data, 0xc, 8), 0, 4) == 4) {
                        mark = 1;
                        mode = 3;
                    }
                }
                break;
            case 6:
                if (target_021e389c(target_0202d690(data, 4, 8), 0, 6) == 6) {
                    cross = 1;
                }
                break;
            case 7:
                cross = 1;
                break;
            }
        }
        if (mark) {
            s32 w;
            target_0200b574(buf130, text, mode);
            target_0200c084(&args, buf130);
            w = target_0200b678(target_021a0a50, 0, args.text, 0);
            target_021f8fe4(self, (s16)(w + (width + 0x10)), (s16)(y + 0x35), 1);
        }
        if (cross) {
            target_021f8fe4(self, (s16)(x + 0x10), (s16)(y + 0x35), 2);
        }
    }

    v = target_021e389c(target_0202d690(data, 0, 4), 0, 6) == 0 ? 0 : 2;
    target_0200c05c(&args);
    return v;
}
