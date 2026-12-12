/* WarioWare D.I.Y. USA ov012 021e896c: lay out player entries (hand written). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define GetObjectAnimationByte16 target_02031458
#define SetSpriteAnimationIndex target_0200aa2c
#define StartWidgetMotion target_0200d78c
#define GetObjectAnimationByte target_02030fec
#define UpdateAnimationTimer target_0200d814
#define GetObjectAnimationByte15 target_020310a4
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define P(o) ((u8 *)self + (o))

extern "C" {
void SetControlVisibility(...);
s32 GetObjectAnimationByte16(...);
s32 GetObjectAnimationByte(...);
void UpdateAnimationTimer(...);
s32 GetObjectAnimationByte15(...);
s32 _s32_div_f(...);
void StartWidgetMotion(...);
void SetSpriteAnimationIndex(...);

extern void *target_021cb850;
extern u32 target_021ea1b4[];
extern u8 target_021ecd00[];

void ov012_021e896c_usa_Function(void *self, s32 a, s32 b)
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
        if (GetObjectAnimationByte16(target_021cb850, a, i) != 0)
            count++;
    }
    base = GetObjectAnimationByte(target_021cb850, a);
    k = 0;
    for (i = 0; i < 4; i++) {
        s32 x, y;
        u8 *e;
        u8 *f;
        if (GetObjectAnimationByte16(target_021cb850, a, i) == 0)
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
        UpdateAnimationTimer(e + 0x24);
        *(s32 *)(e + 0x30) = _s32_div_f(0x1000000,
            target_021ea1b4[GetObjectAnimationByte15(target_021cb850, a, i)]);
        StartWidgetMotion(e + 0x24, 0, -1, 0, 0, 0, 1);
        StartWidgetMotion(e + 0x24, 1, -1, 0, 0, 0, 9);

        e = P(0xe000) + i * 0x170;
        *(void **)(e + 0xd9c) = self ? P(0x38) : 0;
        {
            s32 px = *(s32 *)(target_021ecd00 + 0x300);
            s32 py = *(s32 *)(target_021ecd00 + 0x304) - 0x70;
            *(s32 *)(e + 0xde8) = px;
            *(s32 *)(e + 0xdec) = py;
        }
        e[0xe00] = (u8)i;
        SetSpriteAnimationIndex(P(0xe784) + i * 0x170 + 0xc8, (s16)(base + 0x8d));

        n = GetObjectAnimationByte16(target_021cb850, a, i);
        f = P(0xf304) + i * 0x5c0;
        SetSpriteAnimationIndex(f + 0xc8, 0xe2);
        for (j = 1; j < 4; j++)
            SetSpriteAnimationIndex(f + j * 0x170 + 0xc8, (s16)(j < n ? j + 0xde : j + 0xe6));
        *(s32 *)P(0x1e804 + i * 4) = 0;
        k++;
    }
}
}
