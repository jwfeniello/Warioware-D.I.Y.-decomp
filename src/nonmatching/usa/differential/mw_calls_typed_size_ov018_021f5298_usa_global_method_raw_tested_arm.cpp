/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
#define UpdateTrackPlayMarker target_021f706c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Config { u8 pad[6]; u8 count; };
struct Scroll { u8 pad[0x1f4]; s32 y; };
struct Row5 { s16 v[5]; };

extern "C" int _s32_div_f(int, int);
extern "C" Scroll target_020c94f4;
extern "C" s32 target_021a2bf4;
extern "C" Config *target_021a2c1c;
extern "C" const Row5 target_021fef88;
extern "C" const s16 target_021fef9c[];
extern "C" const s32 target_021fefcc[];
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void SetControlVisibility(void *, int);
extern "C" void UpdateTrackPlayMarker(void *, int, int, int);

struct Object_021a0b5c {
    void method_0200906c(s32, s32, s32, s32, void *, s32, s32);
};
extern "C" Object_021a0b5c target_021a0b5c;

#define F8(o) (*(u8 *)(self + (o)))
#define F16(o) (*(s16 *)(self + (o)))
#define F32(o) (*(s32 *)(self + (o)))

extern "C" void ov018_021f5298_usa_global_method_raw(u8 *self)
{
    int cur = target_021a2bf4;
    int next = cur + 1;
    int pos = F32(0x1c600);
    int v;
    int base8;
    int y0;
    int i, j, k;
    int flag;
    Row5 arr;
    u8 *st;

    if (next >= target_021a2c1c->count)
        next = 0;
    if (cur % 2 != 0)
        target_021a0b5c.method_0200906c(0, 6, 0x18, 0xf, self + 0x2528, 0x18, 6);
    else
        target_021a0b5c.method_0200906c(0, 6, 0x18, 0xf, self + 0x2528, 0, 6);
    if (next % 2 != 0)
        target_021a0b5c.method_0200906c(0x18, 6, 0x10, 0xf, self + 0x2528, 0x18, 6);
    else
        target_021a0b5c.method_0200906c(0x18, 6, 0x10, 0xf, self + 0x2528, 0, 6);
    target_020c94f4.y = -0x20;
    v = _s32_div_f((pos - cur * 0xf0000) * 0xc0, 0xf0000) + 0x20;
    F16(0xda28) = (s16)v;
    F16(0xdb98) = (s16)v;
    F16(0xdd08) = v - 1;
    F16(0x18128) = -target_020c94f4.y;
    F16(0x18408) = 2 - target_020c94f4.y;
    if (cur % 2 != 0)
        SetSpriteAnimationIndex(self + 0x181dc, 0xe2);
    else
        SetSpriteAnimationIndex(self + 0x181dc, 0xe1);
    SetSpriteAnimationIndex(self + 0x184bc, cur * 2 + 0xb2);
    F16(0x18298) = 0xc0 - target_020c94f4.y;
    F16(0x18578) = 0xc2 - target_020c94f4.y;
    if (next % 2 != 0)
        SetSpriteAnimationIndex(self + 0x1834c, 0xe2);
    else
        SetSpriteAnimationIndex(self + 0x1834c, 0xe1);
    SetSpriteAnimationIndex(self + 0x1862c, next * 2 + 0xb2);

    base8 = target_021a2bf4 * 8;
    y0 = 0xf - target_020c94f4.y;
    arr = target_021fef88;
    st = self + 0x1c000;
    for (i = 0; i < 11; i++) {
        int y = i * 0x18 + y0;
        for (j = 0; j < 5; j++) {
            int col = i + base8;
            int cnt = target_021a2c1c->count;
            int off;
            u8 *item;
            int bits;
            if (cnt == 0)
                cnt = 1;
            if (col >= (cur + 1) * 8 && col >= cnt * 8) {
                base8 = -i;
                col = i + base8;
            }
            bits = self[0x1c620 + j * 0xc0 + col];
            off = (j * 11 + i) * 0x170;
            item = self + 0x13204 + off;
            if (bits != 0) {
                SetSpriteAnimationIndex(item + 0xc8, bits + target_021fef9c[j]);
                SetControlVisibility(item, 1);
            } else {
                SetControlVisibility(item, 0);
            }
            F16(off + 0x13218) = y;
            F16(off + 0x1321a) = j * 0x14 + 0x46;
            item[0xde] = 1;
            for (k = 0; k < 4; k++) {
                if (bits & (1 << k)) {
                    if (k + col * 4 == *(s32 *)(st + 0x5f0) && arr.v[j] == -1)
                        arr.v[j] = target_021fefcc[k] + y;
                } else if (st[0x5d0] != 0) {
                    if (k + col * 4 == *(s32 *)(st + 0x5f0) && *(s32 *)(st + 0x5cc) == 1)
                        st[0x5d3] = 1;
                }
            }
        }
    }
    flag = 0;
    for (i = 0; i < 5; i++) {
        if (self[(i + 11) * 0x170 + 0xceb4] & 8)
            flag = 1;
    }
    for (i = 0; i < 5; i++)
        UpdateTrackPlayMarker(self, i, arr.v[i], flag);
}
