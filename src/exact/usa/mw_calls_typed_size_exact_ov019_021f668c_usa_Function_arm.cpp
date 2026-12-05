typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

#define TEXT(id) target_0200c3cc(target_021a2760, (id))
#define FIELD(st, o) (*(s32 *)((u8 *)(st) + (o)))
#define SET_COUNT_ARG(st, a2) \
    target_0200c250((st), 2, target_02030f94(*(void **)(target_021cad24 + 0xb2c), target_0202d690((a2), 4, 4)))

extern "C" {
extern u8 target_021a2760[];
extern u8 target_021cad24[];
extern u8 target_0220f360[];
extern u8 target_021a0a50[];
void target_0200b9d8(void);
void target_020b68d0(void *buf, s32 size);
void *target_0200c3cc(void *t, s32 id);
void target_0200c034(void *st);
void target_0200c05c(void *st);
void target_0200c250(void *st, s32 slot, s32 v);
s32 target_0202d690(void *p, s32 off, s32 bits);
s32 target_02030f94(void *p, s32 v);
void target_0200c084(void *st, void *text);
s32 target_0200bfd4(void *a, s32 x, s32 y, s32 m, s32 s0, void *fn, s32 z, s32 c);
void target_0200b574(void *buf, void *text, s32 z);
s32 target_0200b678(void *font, s32 a, s32 s, s32 b);
void target_021f8fe4(void *self, s32 x, s32 y, s32 kind);

s32 ov019_021f668c_usa_Function(u8 *self, s32 enabled, void *data, void *target,
                                s32 x, s32 y, u8 color, s32 arg7, s32 arg8)
{
    u8 bufA[0x80];
    u8 bufB[0x80];
    u8 st[0x4c];
    void *text;
    s32 k, result;

    target_020b68d0(bufA, 0x80);
    target_020b68d0(bufB, 0x80);
    TEXT(0x1401a8);
    TEXT(0x1401a9);
    target_0200c034(st);
    target_0200c250(st, 0, arg7);
    target_0200c250(st, 1, arg8);
    text = 0;
    switch (target_0202d690(data, 0, 4)) {
    case 3:
        k = target_0202d690(data, 4, 4);
        if (k >= 0 && k < 0xf) {
            text = TEXT(0x14018b);
            SET_COUNT_ARG(st, data);
        } else {
            text = target_0220f360;
        }
        break;
    case 1:
        text = TEXT(color + 0x1401b7);
        SET_COUNT_ARG(st, data);
        break;
    case 2:
        text = TEXT(color + 0x1401b9);
        SET_COUNT_ARG(st, data);
        break;
    }
    if (enabled != 0 && text != 0) {
        s32 w;
        target_0200c084(st, text);
        w = target_0200bfd4(target, x, y, 2, FIELD(st, 4), (void *)target_0200b9d8, 0, color);
        if (target_0202d690(data, 0, 4) == 3) {
            if (target_0202d690(data, 4, 4) != 0xf) {
                target_0200b574(bufA, text, 0);
                target_0200c084(st, bufA);
                k = target_0200b678(target_021a0a50, 0, FIELD(st, 4), 0);
                target_021f8fe4(self, (s16)(k + (w + 0x10)), (s16)(y + 0x35), 1);
            } else {
                target_021f8fe4(self, (s16)(x + 0x10), (s16)(y + 0x35), 2);
            }
        }
    }
    result = text ? 2 : 0;
    target_0200c05c(st);
    return result;
}
}
