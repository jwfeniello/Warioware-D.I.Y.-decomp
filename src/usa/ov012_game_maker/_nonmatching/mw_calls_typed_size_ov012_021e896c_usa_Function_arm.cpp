/* WarioWare D.I.Y. USA ov012 021e896c: lay out player entries (hand written). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutMakerAnimationPreviews ov012_021e896c_usa_Function
#define gSaveWriteRecord target_021cb850
#define SetControlVisibility target_0200ea20
#define GetObjectArtFrameCount target_02031458
#define SetSpriteAnimationIndex target_0200aa2c
#define PushMotionKeyframe target_0200d78c
#define gMakerCallbacks target_021ecd00
#define GetObjectSize target_02030fec
#define ClearMotion target_0200d814
#define GetObjectArtRate target_020310a4
#define _s32_div_f target_020b3f68
#define LayoutMakerAnimationPreviews_data_021ea1b4 target_021ea1b4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define P(o) ((u8 *)self + (o))

extern "C" {
void SetControlVisibility(...);
s32 GetObjectArtFrameCount(...);
s32 GetObjectSize(...);
void ClearMotion(...);
s32 GetObjectArtRate(...);
s32 _s32_div_f(...);
void PushMotionKeyframe(...);
void SetSpriteAnimationIndex(...);

extern void *gSaveWriteRecord;
extern u32 LayoutMakerAnimationPreviews_data_021ea1b4[];
extern u8 gMakerCallbacks[];

/* Lays out the previews of object `a`'s animations (its one to four arts):
 * one in the middle, two side by side, three or four in two rows, each
 * playing at its own speed with marks for its frames. With `b` set it shows
 * only the animations chosen for an import; `a` -1 hides them all. */
void LayoutMakerAnimationPreviews(void *self, s32 a, s32 b)
{
    s32 count, i, k, base, j, n;
    if (a == -1) {
        SetControlVisibility(P(0xdd8c), 0);
        return;
    }
    SetControlVisibility(P(0xdd8c), 1);
    count = 0;
    for (i = 0; i < 4; i++) {
        SetControlVisibility(P(0xde64) + i * 0xd8, 0);
        if (GetObjectArtFrameCount(gSaveWriteRecord, a, i) != 0)
            count++;
    }
    base = GetObjectSize(gSaveWriteRecord, a);
    k = 0;
    for (i = 0; i < 4; i++) {
        s32 x, y;
        u8 *e;
        u8 *f;
        if (GetObjectArtFrameCount(gSaveWriteRecord, a, i) == 0)
            continue;
        if (b != 0 && *P(0x1e828 + i) == 0)
            continue;
        x = count < 2 ? 0 : (k % 2) * 0x51 - 0x28;
        x = (s16)(x + 0x64);
        y = count < 3 ? 0 : (k / 2) * 0x45 - 0x22;
        *(s16 *)(P(0xde78) + i * 0xd8) = (s16)x;
        *(s16 *)(P(0xde7a) + i * 0xd8) = (s16)(y + 0x5e);
        SetControlVisibility(P(0xde64) + i * 0xd8, 1);

        e = P(0xed44) + i * 0x170;
        e[0x2c] |= 2;
        ClearMotion(e + 0x24);
        *(s32 *)(e + 0x30) = _s32_div_f(0x1000000,
            LayoutMakerAnimationPreviews_data_021ea1b4[GetObjectArtRate(gSaveWriteRecord, a, i)]);
        PushMotionKeyframe(e + 0x24, 0, -1, 0, 0, 0, 1);
        PushMotionKeyframe(e + 0x24, 1, -1, 0, 0, 0, 9);

        e = P(0xe000) + i * 0x170;
        *(void **)(e + 0xd9c) = self ? P(0x38) : 0;
        {
            s32 px = *(s32 *)(gMakerCallbacks + 0x300);
            s32 py = *(s32 *)(gMakerCallbacks + 0x304) - 0x70;
            *(s32 *)(e + 0xde8) = px;
            *(s32 *)(e + 0xdec) = py;
        }
        e[0xe00] = (u8)i;
        SetSpriteAnimationIndex(P(0xe784) + i * 0x170 + 0xc8, (s16)(base + 0x8d));

        n = GetObjectArtFrameCount(gSaveWriteRecord, a, i);
        f = P(0xf304) + i * 0x5c0;
        SetSpriteAnimationIndex(f + 0xc8, 0xe2);
        for (j = 1; j < 4; j++)
            SetSpriteAnimationIndex(f + j * 0x170 + 0xc8, (s16)(j < n ? j + 0xde : j + 0xe6));
        *(s32 *)P(0x1e804 + i * 4) = 0;
        k++;
    }
}
}
