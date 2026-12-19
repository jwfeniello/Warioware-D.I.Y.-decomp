/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectSpriteAnimation main_020323c4_usa_UpdateObjectSpriteAnimation
#define gDisplayFrameTimes target_020b7d60
#define GetObjectArtFrameCount target_02031458
#define GetObjectArtRate target_020310a4
#define UpdateObjectAnimationRecord target_02033140
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern int gDisplayFrameTimes[];
u8 GetObjectArtFrameCount(u8 *, int, int);
int GetObjectArtRate(u8 *, int, int);
void UpdateObjectAnimationRecord(u8 *), SetSpriteAnimationIndex(u8 *, short);
}

struct Bits {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1;
};

extern "C" void UpdateObjectSpriteAnimation(u8 *const s, int delta) {
    if (!(*(u8 **)(s + 0xc8)) || !s[0xcc])
        return;
    (*(int *)(s + 0xf8)) += delta;
    if (!((Bits *)(s + 0x20))->b3)
        return;
    if (!((Bits *)(s + 0x40))->b0)
        return;
    u8 *top = (*(u8 **)(s + 0x104));
    if (top) {
        int half = (((*(int *)(s + 0x114)) + 1) * 16) / 2;
        int d = (*(int *)(top + 12) / 4096) & 63;
        if (d >= 32) {
            d -= 32;
            d = -d;
        }
        int dy = d / 16;
        int y = (*(short *)(s + 0x16)) - half;
        int x = (*(short *)(s + 0x14)) + half;
        *(short *)(top + 20) = x;
        *(short *)(top + 22) = dy + y;
        top = (*(u8 **)(s + 0x104));
        SetSpriteAnimationIndex(top + 0xc8, (short)(top[0xbc] + s[0x101]));
        int t;
        if ((t = (*(short *)(s + 0x14)) + half) >= 32 && t <= 224 &&
            (t = (*(short *)(s + 0x16)) - half) >= 32 && t <= 160)
            *(u16 *)((*(u8 **)(s + 0x104)) + 0x164) &= ~0xc00;
        else
            *(u16 *)((*(u8 **)(s + 0x104)) + 0x164) =
                (*(u16 *)((*(u8 **)(s + 0x104)) + 0x164) & ~0xc00) | 0x800;
    }
    u8 *other = (*(u8 **)(s + 0x108));
    if (other) {
        short y = (*(short *)(s + 0x16)), x = (*(short *)(s + 0x14));
        *(short *)(other + 20) = x;
        *(short *)(other + 22) = y;
    }
    if (!s[0xec])
        return;
    switch ((*(int *)(s + 0xf0))) {
    case 0:
        break;
    case 1: {
        u8 frames = GetObjectArtFrameCount((*(u8 **)(s + 0xc8)), (*(int *)(s + 0xe0)),
                                           (*(int *)(s + 0xe4)));
        int speed =
            GetObjectArtRate((*(u8 **)(s + 0xc8)), (*(int *)(s + 0xe0)), (*(int *)(s + 0xe4)));
        if ((*(int *)(s + 0xf4)) != -1)
            speed = (*(int *)(s + 0xf4));
        int interval = gDisplayFrameTimes[speed];
        if ((*(int *)(s + 0xf8)) >= interval * frames)
            (*(int *)(s + 0xe8)) = frames - 1;
        else
            (*(int *)(s + 0xe8)) = (*(int *)(s + 0xf8)) / interval;
        break;
    }
    case 2: {
        unsigned frames = GetObjectArtFrameCount((*(u8 **)(s + 0xc8)), (*(int *)(s + 0xe0)),
                                                 (*(int *)(s + 0xe4)));
        int speed =
            GetObjectArtRate((*(u8 **)(s + 0xc8)), (*(int *)(s + 0xe0)), (*(int *)(s + 0xe4)));
        if ((*(int *)(s + 0xf4)) != -1)
            speed = (*(int *)(s + 0xf4));
        unsigned interval = gDisplayFrameTimes[speed];
        (*(int *)(s + 0xe8)) = (unsigned)(*(int *)(s + 0xf8)) / interval % frames;
        break;
    }
    }
    UpdateObjectAnimationRecord(s);
}
