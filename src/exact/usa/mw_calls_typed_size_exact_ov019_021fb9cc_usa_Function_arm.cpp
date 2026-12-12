/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorObjectPositionClamped ov019_021fb9cc_usa_Function
#define ClampS16_021eb858 target_021eb858
#define SubmitMicrogameObjectPosition target_01ffdcbc
#define GetObjectAnimationByte target_02030fec
#define ApplySpriteOnce target_02005bbc
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define MoveControlToControl target_0200ef78
#define SetMicrogameObjectPosAndUpdateOthers target_01ffd8f4
/* NAMES END */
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
s32 GetObjectAnimationByte(void *p, s32 idx);
void ClampS16_021eb858(s16 *v, s32 lo, s32 hi);
void ApplySpriteOnce(void *p, s32 id);
void PlaySoundEffect(void *p, s32 id);
void StopSoundHandle_02005be0(void *p, s32 v);
void MoveControlToControl(void *a, void *b);
void SetMicrogameObjectPosAndUpdateOthers(void *p, s32 idx, s32 x, s32 y);
void SubmitMicrogameObjectPosition(void *p, s32 idx, s32 v, s32 z);

void SetEditorObjectPositionClamped(Self *self, s32 x, s32 y, s32 sound)
{
    s32 h = ((GetObjectAnimationByte(*(void **)(target_021cad24 + 0xb2c), self->cur) + 1) << 4) / 2;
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
    ClampS16_021eb858(&self->posX, (s16)(lox - 0x20), (s16)(hx - 0x20));
    ClampS16_021eb858(&self->posY, (s16)(loy - 0x20), (s16)(hy - 0x20));
    px = (s16)(self->posX + 0x20);
    py = (s16)(self->posY + 0x20);
    if (sound) {
        if (px != self->lastX || py != self->lastY || (G_FLAGS() & 0xcf3)) {
            ApplySpriteOnce(self->sndB, 0x2f);
        } else if (!(G_FLAGS() & 0xcf3)) {
            if (self->sndFlag)
                PlaySoundEffect(self->sndA, 0x30);
            StopSoundHandle_02005be0(self->sndB, 0);
        }
    }
    self->lastX = px;
    self->lastY = py;
    MoveControlToControl(self->objA, self->objB);
    switch (self->mode) {
    case 0xb:
    case 0x24:
    case 0x2f:
    case 0x36: {
        Entry *src = &self->entries[self->srcIndex];
        self->entries[self->cur].x = ((self->posX - 0x60) << 12) + src->x;
        self->entries[self->cur].y = ((self->posY - 0x40) << 12) + src->y;
        SubmitMicrogameObjectPosition(self->actors, self->cur, self->z, 0);
        break;
    }
    default:
        SetMicrogameObjectPosAndUpdateOthers(self->actors, self->cur, self->posX << 12, self->posY << 12);
        SubmitMicrogameObjectPosition(self->actors, self->cur, self->z, 0);
        break;
    }
}
}
