/* WarioWare D.I.Y. USA ov012 021e896c: lay out player entries (hand written). */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define P(o) ((u8 *)self + (o))

extern "C" {
void target_0200ea20(...);
s32 target_02031458(...);
s32 target_02030fec(...);
void target_0200d814(...);
s32 target_020310a4(...);
s32 target_020b3f68(...);
void target_0200d78c(...);
void target_0200aa2c(...);

extern void *target_021cb850;
extern u32 target_021ea1b4[];
extern u8 target_021ecd00[];

void ov012_021e896c_usa_Function(void *self, s32 a, s32 b)
{
    s32 count, i, k, base, j, n;
    if (a == -1) {
        target_0200ea20(P(0xdd8c), 0);
        return;
    }
    target_0200ea20(P(0xdd8c), 1);
    count = 0;
    for (i = 0; i < 4; i++) {
        target_0200ea20(P(0xde64) + i * 0xd8, 0);
        if (target_02031458(target_021cb850, a, i) != 0)
            count++;
    }
    base = target_02030fec(target_021cb850, a);
    k = 0;
    for (i = 0; i < 4; i++) {
        s32 x, y;
        u8 *e;
        u8 *f;
        if (target_02031458(target_021cb850, a, i) == 0)
            continue;
        if (b != 0 && *P(0x1e828 + i) == 0)
            continue;
        x = count < 2 ? 0 : (k % 2) * 0x51 - 0x28;
        x = (s16)(x + 0x64);
        y = count < 3 ? 0 : (k / 2) * 0x45 - 0x22;
        *(s16 *)(P(0xde78) + i * 0xd8) = (s16)x;
        *(s16 *)(P(0xde7a) + i * 0xd8) = (s16)(y + 0x5e);
        target_0200ea20(P(0xde64) + i * 0xd8, 1);

        e = P(0xed44) + i * 0x170;
        e[0x2c] |= 2;
        target_0200d814(e + 0x24);
        *(s32 *)(e + 0x30) = target_020b3f68(0x1000000,
            target_021ea1b4[target_020310a4(target_021cb850, a, i)]);
        target_0200d78c(e + 0x24, 0, -1, 0, 0, 0, 1);
        target_0200d78c(e + 0x24, 1, -1, 0, 0, 0, 9);

        e = P(0xe000) + i * 0x170;
        *(void **)(e + 0xd9c) = self ? P(0x38) : 0;
        {
            s32 px = *(s32 *)(target_021ecd00 + 0x300);
            s32 py = *(s32 *)(target_021ecd00 + 0x304) - 0x70;
            *(s32 *)(e + 0xde8) = px;
            *(s32 *)(e + 0xdec) = py;
        }
        e[0xe00] = (u8)i;
        target_0200aa2c(P(0xe784) + i * 0x170 + 0xc8, (s16)(base + 0x8d));

        n = target_02031458(target_021cb850, a, i);
        f = P(0xf304) + i * 0x5c0;
        target_0200aa2c(f + 0xc8, 0xe2);
        for (j = 1; j < 4; j++)
            target_0200aa2c(f + j * 0x170 + 0xc8, (s16)(j < n ? j + 0xde : j + 0xe6));
        *(s32 *)P(0x1e804 + i * 4) = 0;
        k++;
    }
}
}
