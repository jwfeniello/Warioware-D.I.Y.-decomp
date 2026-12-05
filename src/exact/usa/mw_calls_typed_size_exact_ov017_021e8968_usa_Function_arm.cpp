typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
int target_021f4ea4(u8 *self);
u8 *target_020b6384(u8 *p, void *src, void *dst, int flags);
void target_021f1dd4(u8 *self);
void *target_02088374(void *res, int id);
int target_0204f2b4(void *s);
void target_0200d814(u8 *w);
void target_0200d78c(u8 *w, u16 x, int id, int a3, int s0, int s1, int s2);
void target_02037cf8(u8 *self, u8 *obj, int a, int b);
void target_02005ba4(u8 *p, int v);

extern u8 target_020c0544[];
extern u8 target_020c0588[];
extern u8 target_02202600[];
}

#define RES(self) (*(void **)((self) + 0x24d4))
#define STRLEN(self, id) target_0204f2b4(target_02088374(RES(self), (id)))
struct Ext { u8 pad0[0x1cd94]; s32 d94; u8 pad[0xd9f - 0xd98]; u8 d9f; u8 pad2[4]; u8 da4; };
union Vec { struct { s32 x, y; } p; };
#define POS(off) \
    { Vec v; \
      v.p.x = ((Vec *)(target_02202600 + (off)))->p.x; \
      v.p.y = ((Vec *)(target_02202600 + (off)))->p.y - 0x70; \
      *(Vec *)(o + 0xa4) = v; }

#define TWO(idA, idB, posoff, snd)                                        \
    {                                                                     \
        a = STRLEN(self, idA);                                        \
        b = a + STRLEN(self, idB);                                    \
        o[0x2c] &= ~1;                                                    \
        target_0200d814(o + 0x24);                                        \
        target_0200d78c(o + 0x24, 0, idA, 0, 0, 0, 1);                    \
        target_0200d78c(o + 0x24, (u16)a, idB, 0, 0, 0, 9);               \
        target_0200d78c(o + 0x24, (u16)b, -1, 0, 0, 0, 9);                \
        POS(posoff)                                                      \
        target_02005ba4(self + 0x2b64, snd);                              \
    }

extern "C" void ov017_021e8968_usa_Function(u8 *self, u8 *obj)
{
    Ext *e;
    int a, b; u16 w; u8 *o;

    if (target_021f4ea4(self) != 0)
        return;
    o = obj; if (obj != 0) o = target_020b6384(obj, target_020c0544, target_020c0588, -1);
    target_021f1dd4(self);
    target_021f4ea4(self);
    e = (Ext *)self;
    e->d94 = 0;
    if (e->d9f == 0) {
        w = (u16)STRLEN(self, 0xd9);
        o[0x2c] &= ~1;
        target_0200d814(o + 0x24);
        target_0200d78c(o + 0x24, 0, 0xd9, 0, 0, 0, 1);
        target_0200d78c(o + 0x24, w, 0xd3, 0, 0, 0, 9);
        POS(0x240)
        target_02037cf8(self, obj, 0, 0);
        target_02005ba4(self + 0x2b64, 3);
    } else if (e->da4 == 0) {
        e->da4 = 1;
        TWO(0xd7, 0xd6, 0x370, 0x11);
    } else {
        e->da4 = 0;
        TWO(0xd8, 0xd5, 0x480, 0x12);
    }
    self[0x58] |= 0x80;
}
