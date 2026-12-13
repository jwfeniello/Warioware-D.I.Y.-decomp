/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicrogameSceneSprites ov021_021ea394_usa_Function
#define LoadTileResourceAt target_02008fac
#define LoadPaletteFromMemory target_02007bac
#define LoadSceneBackgroundCharData target_02008a28
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define gSubBg1 target_021a0b34
#define SetControlVisibility target_0200ea20
#define UpdateSpriteImageMatrix target_0200a90c
#define gMainBg1 target_021a0ae4
#define _s32_div_f target_020b3f68
#define SetSpritePosition_021e9458 target_021e9458
#define GetSpriteShapeSizeIndex target_02007eb0
#define gPlayTempo target_020c0b70
#define gPalettes target_021a0a6c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
int _s32_div_f(int num, int den);
void SetControlVisibility(void *obj, int on);
void UpdateSpriteImageMatrix(void *anim);
void SetSpritePosition_021e9458(void *obj, int x, int y);
int GetSpriteShapeSizeIndex(int id);
void LoadPaletteFromMemory(void *entry, u32 res, int a, int b, int c);
void LoadSceneBackgroundCharData(int id, u32 res, int a, int b);
void LoadTileResourceAt(void *ctx, int a, void *data);

extern s32 gPlayTempo;
struct G94 { u8 p0[0x10]; u32 f10; u8 p1[0x138 - 0x14]; u32 f138; };
extern struct G94 gScreens;
extern u8 gPalettes[];
extern u32 target_021ed694[];
extern u32 target_021ed700[];
extern u32 target_021ed710[];
extern u32 target_021ed740[];
extern u32 target_021ed750[];
extern u8 target_021a0af8[];
extern u8 target_021a0b48[];
extern u8 gMainBg1[];
extern u8 gBgLayers[];
extern u8 gSubBg1[];
}

struct Anim { u8 p0[0xc]; s32 d4; s32 d8; u16 dc; u8 p1[0x34 - 0x16]; };
struct Obj {
    u8 p0[0x14]; s16 x; s16 y; u8 p1[0xc8 - 0x18];
    Anim anim; s32 q; u8 p2[0x164 - 0x100]; u16 bits; u8 p3[0x170 - 0x166];
};
struct Rec { s32 x, y, dx, dy, c, d, r, n; };
struct Self {
    u8 p0[0x411f4]; s32 idx; u8 p1[0x42890 - 0x411f8];
    u8 snd[0x43138 - 0x42890];
    Obj a[3]; Obj b[4]; Obj c[4]; Obj d[7]; Obj e;
    u8 p2[0x45f38 - 0x44c88];
    s32 px, py, vx, vy; u8 flag; u8 p3[3];
    Rec recs[7];
};
#define FX(a, b) ((a) * (b) / 4096)
#define ENTRY(id) (gPalettes + GetSpriteShapeSizeIndex(id) * 0xc)
#define RAW(off) ((u8 *)o + (off))

#pragma always_inline on
static inline void SetPos(Obj *p, s16 x, s16 y) { p->x = x; p->y = y; }
static inline void StartAnim(Obj *p) { UpdateSpriteImageMatrix(&p->anim); }

extern "C" void UpdateMicrogameSceneSprites(Self *o, s32 t)
{
    s32 f = t >> 12;
    s32 q = _s32_div_f(gPlayTempo << 12, 0x78);
    s32 i;

    if (f > 0x18) {
        s32 x, y;
        o->vy += FX(q, 0x800);
        o->px += FX(o->vx, q);
        o->py += FX(o->vy, q);
        y = o->py >> 12;
        x = o->px >> 12;
        if (y >= 0x180 && o->flag == 0) {
            o->py = 0x180000;
            o->vy *= -1;
            o->vy /= 2;
            o->flag = 1;
            o->vx = 0x8000;
            y = 0x180;
        }
        SetPos(&o->b[o->idx], x, y);
        SetPos(&o->c[o->idx], x - 5, y - 0xf6);
        if (o->flag != 0) {
            Obj *p = &o->c[o->idx];
            p->anim.dc = (p->anim.dc + FX(q, 0x2aaa)) % 0x10000;
            StartAnim(&o->c[o->idx]);
        }
    }

    for (i = 0; i < 7; i++) {
        Obj *p;
        if (f > 0x48) {
            SetControlVisibility(&o->d[i], 0);
            continue;
        }
        if (f < o->recs[i].n)
            continue;
        p = &o->d[i];
        o->recs[i].x += FX(q, o->recs[i].dx);
        o->recs[i].y += FX(q, o->recs[i].dy);
        o->recs[i].c += FX(q, o->recs[i].d);
        SetSpritePosition_021e9458(p, (s16)(o->recs[i].x >> 12), (s16)(o->recs[i].y >> 12));
        {
            s32 c = o->recs[i].c;
            p->anim.d4 = c;
            p->anim.d8 = c;
        }
        UpdateSpriteImageMatrix(&p->anim);
        if (o->recs[i].c > 0x2200)
            SetControlVisibility(p, 0);
    }

    if (f < 0x2e || f > 0x36) {
        LoadPaletteFromMemory(ENTRY(0x14), target_021ed694[0x1c / 4], 0, 0, 0x40);
        LoadPaletteFromMemory(ENTRY(0x24), target_021ed694[0x5c / 4], 0, 0, 0x40);
        LoadSceneBackgroundCharData(0x16, target_021ed694[0xdc / 4], 0, 1);
        LoadTileResourceAt(target_021a0af8, 0, RAW(0x42534));
        LoadSceneBackgroundCharData(0x26, target_021ed694[0x2c / 4], 0, 1);
        LoadTileResourceAt(target_021a0b48, 0, RAW(0x42584));
    } else {
        s32 k = (f - 0x2e) / 2;
        if (k > 3)
            k = 3;
        LoadPaletteFromMemory(ENTRY(0x14), target_021ed740[k], 0, 0, 0x40);
        LoadPaletteFromMemory(ENTRY(0x24), target_021ed750[k], 0, 0, 0x40);
        LoadSceneBackgroundCharData(0x16, target_021ed700[k], 0, 1);
        LoadTileResourceAt(target_021a0af8, 0, RAW(0x425d4) + k * 0x14);
        LoadSceneBackgroundCharData(0x26, target_021ed710[k], 0, 1);
        LoadTileResourceAt(target_021a0b48, 0, RAW(0x42624) + k * 0x14);
    }

    if (f > 0x5c && o->idx != 0) {
        s32 k;
        gScreens.f10 |= 2;
        k = 4 - (f - 0x5c) / 2;
        if (k < 1)
            k = 1;
        LoadTileResourceAt(gMainBg1, 0, RAW(0x42764) + k * 0x14);
        gBgLayers[0x24] = 1;
    } else if (f > 5) {
        s32 k;
        gScreens.f10 |= 2;
        k = f - 6;
        if (k > 5)
            k = 5;
        LoadTileResourceAt(gMainBg1, 0, RAW(0x42764) + k * 0x14);
        gBgLayers[0x24] = 1;
    }

    gScreens.f138 |= 2;
    if (f > 4)
        LoadTileResourceAt(gSubBg1, 0, RAW(0x4287c));
    else if (f > 2)
        LoadTileResourceAt(gSubBg1, 0, RAW(0x42868));
    else
        LoadTileResourceAt(gSubBg1, 0, RAW(0x42854));
    gBgLayers[0x74] = 1;
}
