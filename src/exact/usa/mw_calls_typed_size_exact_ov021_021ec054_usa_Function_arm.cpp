/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePhaseMeterDisplay ov021_021ec054_usa_Function
#define SetSpriteAnimationIndex target_0200aa2c
#define CopyTilesWithDefault target_01ff87cc
#define LoadTileResourceAt target_02008fac
#define _s32_div_f target_020b3f68
#define SetControlVisibility target_0200ea20
#define CopyTilemapRectangle target_0200906c
#define ApplySpriteIfEnabled target_02005b84
#define ConfigureSceneBackgroundBanks target_021ece94
#define UpdateStageLayerBlendAndVisibility target_021ed0b4
#define SetLayerBlendAlpha target_021ed220
#define LoadPhaseMeterTiles target_021ed160
#define MathOp208f764ThenConvert target_0208f6e8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
int _s32_div_f(int num, int den);
void SetControlVisibility(void *obj, int on);
void SetSpriteAnimationIndex(void *anim, int id);
void CopyTilesWithDefault(void *p, int id, int a);
void LoadTileResourceAt(void *ctx, int a, void *data);
void CopyTilemapRectangle(void *ctx, int a, int b, int c, int d, void *data, int e, int g);
void ApplySpriteIfEnabled(void *p, int v);
void ConfigureSceneBackgroundBanks(void *o);
void UpdateStageLayerBlendAndVisibility(void *o, void *p, int d);
void SetLayerBlendAlpha(void *o, int v);
void LoadPhaseMeterTiles(void *o, int d);
int MathOp208f764ThenConvert(int v);

extern s32 target_021ed34c[];
struct G94 {
    u8 pad0[0xc8];
    s32 f0c8;
    u8 pad1[0x138 - 0xcc];
    s32 f138;
    u8 pad2[0x1bc - 0x13c];
    s32 f1bc, f1c0, f1c4, f1c8;
    u8 pad3[0x1f0 - 0x1cc];
    s32 f1f0;
};
extern G94 target_020c94f4;
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b48[];
extern s16 target_020ba9c0[];
}

#define O32(off) (*(s32 *)(o + (off)))
#define S16(off) (*(s16 *)(o + (off)))
#define STAGE O32(0x461a0)

#define ON(off, v) SetControlVisibility(o + (off), v)

extern "C" int UpdatePhaseMeterDisplay(u8 *o, s32 t)
{
    s32 ret = 0;
    s32 f = t >> 12;
    s32 ang = 0;
    s32 scale = 0x1000;
    s32 st = STAGE;
    s32 d;
    s32 x;
    s32 a;

    if (target_021ed34c[st] <= f && st < 6) {
        STAGE = st + 1;
        switch (st + 1) {
        case 1:
            ON(0x42898, 0);
            ON(0x42a08, 1);
            ON(0x42b78, 1);
            ON(0x42ce8, 1);
            target_020c94f4.f138 &= ~8;
            CopyTilesWithDefault(o + 0x4232c, 0x16, 0);
            LoadTileResourceAt(target_021a0af8, 0, o + 0x423f4);
            CopyTilesWithDefault(o + 0x42354, 0x17, 0);
            LoadTileResourceAt(target_021a0b0c, 0, o + 0x42408);
            CopyTilesWithDefault(o + 0x4237c, 0x26, 0);
            LoadTileResourceAt(target_021a0b48, 0, o + 0x4241c);
            break;
        case 2:
            SetSpriteAnimationIndex(o + 0x42ad0, 6);
            ON(0x42b78, 0);
            SetSpriteAnimationIndex(o + 0x42db0, 7);
            S16(0x42cfc) = 0x7d;
            S16(0x42cfe) = 0x40;
            ON(0x42e58, 1);
            break;
        case 3:
            ON(0x42a08, 0);
            ON(0x42b78, 0);
            ON(0x42ce8, 0);
            ON(0x42e58, 0);
            CopyTilesWithDefault(o + 0x423a4, 0x16, 0);
            CopyTilemapRectangle(target_021a0af8, 0, 0, 0x20, 0x21, o + 0x42430, 0, 0x19);
            CopyTilesWithDefault(o + 0x423a4, 0x26, 0);
            LoadTileResourceAt(target_021a0b48, 0, o + 0x42430);
            break;
        case 4:
            ApplySpriteIfEnabled(o + 0x411c8, 0x1bd);
            ON(0x42fc8, 1);
            break;
        case 5:
            ON(0x42fc8, 0);
            ConfigureSceneBackgroundBanks(o);
            break;
        case 6:
            break;
        }
    }

    st = STAGE;
    d = st != 0 ? f - target_021ed34c[st - 1] : f;
    switch (st) {
    case 0:
        if (d <= 0x1e) {
            ON(0x42898, 1);
            ang = (d * -0x14db + 0x271c7) % 0x10000;
            scale = d * -0xf5 + 0xcc + 0x2c00;
        } else if (d <= 0x24) {
            scale = (d - 0x1e) * 0xcc + 0x1000;
        } else if (f <= 0x2a) {
            scale = 0x14cc - (d - 0x24) * 0xcc;
            if (scale < 0x1000)
                scale = 0x1000;
        }
        SetSpriteAnimationIndex(o + 0x42ad0, 3);
        SetSpriteAnimationIndex(o + 0x42c40, 4);
        SetSpriteAnimationIndex(o + 0x42db0, 5);
        break;
    case 3: {
        s32 v = 0x60 - d / 2;
        target_020c94f4.f1f0 = v;
        if (v < 0)
            target_020c94f4.f1f0 = 0;
        target_020c94f4.f0c8 = target_020c94f4.f1f0;
        break;
    }
    case 4:
        UpdateStageLayerBlendAndVisibility(o, o + 0x42fc8, d);
        break;
    case 5:
        SetLayerBlendAlpha(o, 0x10 - d / 2);
        break;
    case 6:
        LoadPhaseMeterTiles(o, d);
        break;
    }

    S16(0x428ae) = (s16)(0x87 - _s32_div_f(f, 0x18));
    a = (ang >> 4) * 2;
    s32 t1 = MathOp208f764ThenConvert(scale % 0x10000);
    s32 sn, c;
    s32 vc = target_020ba9c0[a + 1];
    s32 vs = target_020ba9c0[a];
    c = vc * t1;
    sn = vs * t1;
    c >>= 12;
    sn >>= 12;
    target_020c94f4.f1bc = c;
    target_020c94f4.f1c0 = sn;
    target_020c94f4.f1c4 = -sn;
    target_020c94f4.f1c8 = c;
    if (f > 0x384)
        ret = 1;
    return ret;
}
