typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

#define G_FLAGS() (target_020c975c[0x78] ? *(u32 *)target_020c975c : 0u)

struct Entry { u8 pad0[8]; s32 x; s32 y; u8 pad1[0x2a14 - 0x10]; };

struct Self {
    u8 pad0[0x29d8];
    u8 sndA[8];            /* 0x29d8 */
    u8 sndB[4];            /* 0x29e0 */
    u8 sndFlag;            /* 0x29e4 */
    u8 pad1[0x1f1a0 - 0x29e5];
    u8 objA[0x170];        /* 0x1f1a0 */
    u8 objB[0x14];         /* 0x1f310 */
    s16 lastX;             /* 0x1f324 */
    s16 lastY;             /* 0x1f326 */
    u8 pad2[0x1f508 - 0x1f328];
    s32 srcIndex;          /* 0x1f508 */
    u8 pad3[0x2b730 - 0x1f50c];
    s32 mode;              /* 0x2b730 */
    u8 pad4[0x2b768 - 0x2b734];
    s32 cur;               /* 0x2b768 */
    u8 pad5[0x2b7f4 - 0x2b76c];
    s32 z;                 /* 0x2b7f4 */
    u8 pad6[0x2b82e - 0x2b7f8];
    s16 posX;              /* 0x2b82e */
    s16 posY;              /* 0x2b830 */
    u8 pad7[0x2b99c - 0x2b832];
    u8 actors[0x50];       /* 0x2b99c */
    Entry entries[4];      /* 0x2b9ec */
};

extern "C" {
extern u8 target_020c975c[];
extern u8 target_021cad24[];
s32 target_02030fec(void *p, s32 idx);
void target_021eb858(s16 *v, s32 lo, s32 hi);
void target_02005bbc(void *p, s32 id);
void target_02005ba4(void *p, s32 id);
void target_02005be0(void *p, s32 v);
void target_0200ef78(void *a, void *b);
void target_01ffd8f4(void *p, s32 idx, s32 x, s32 y);
void target_01ffdcbc(void *p, s32 idx, s32 v, s32 z);

void ov019_021fb9cc_usa_Function(Self *self, s32 x, s32 y, s32 sound)
{
    s32 h = ((target_02030fec(*(void **)(target_021cad24 + 0xb2c), self->cur) + 1) << 4) / 2;
    s32 lox = 0x20 - h;
    s32 loy, hx, hy, px, py;
    if (lox > h)
        lox = h;
    loy = 0x20 - h;
    if (loy > h)
        loy = h;
    hx = h + 0xe0;
    if (hx < 0x100 - h)
        hx = 0x100 - h;
    hy = h + 0xa0;
    if (hy < 0xc0 - h)
        hy = 0xc0 - h;
    self->posX = x;
    self->posY = y;
    target_021eb858(&self->posX, (s16)(lox - 0x20), (s16)(hx - 0x20));
    target_021eb858(&self->posY, (s16)(loy - 0x20), (s16)(hy - 0x20));
    px = (s16)(self->posX + 0x20);
    py = (s16)(self->posY + 0x20);
    if (sound) {
        if (px != self->lastX || py != self->lastY || (G_FLAGS() & 0xcf3)) {
            target_02005bbc(self->sndB, 0x2f);
        } else if (!(G_FLAGS() & 0xcf3)) {
            if (self->sndFlag)
                target_02005ba4(self->sndA, 0x30);
            target_02005be0(self->sndB, 0);
        }
    }
    self->lastX = px;
    self->lastY = py;
    target_0200ef78(self->objA, self->objB);
    switch (self->mode) {
    case 0xb:
    case 0x24:
    case 0x2f:
    case 0x36: {
        Entry *src = &self->entries[self->srcIndex];
        self->entries[self->cur].x = ((self->posX - 0x60) << 12) + src->x;
        self->entries[self->cur].y = ((self->posY - 0x40) << 12) + src->y;
        target_01ffdcbc(self->actors, self->cur, self->z, 0);
        break;
    }
    default:
        target_01ffd8f4(self->actors, self->cur, self->posX << 12, self->posY << 12);
        target_01ffdcbc(self->actors, self->cur, self->z, 0);
        break;
    }
}
}
