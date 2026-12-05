typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

extern "C" {
void target_021ec804(u8 *);
s32 target_021ebc74(u8 *, s32, void *, s32, s32);
void target_021ec000(u8 *, s32);
void target_0200aa6c(void *, s32);
void target_0200ac00(void *);
void target_0200ea20(void *, s32);
int target_020b3f68(int, int);
extern s16 target_021ec97c[];
extern s16 target_021ec9dc[];
extern s16 target_021eca0c[];
extern s16 target_021ec94c[];
extern s16 target_021eca18[];
extern s16 target_021ec9b8[];
extern s16 target_021ec964[];
extern s16 target_021eca3c[];
extern s32 target_021a2c44;
extern u8 target_021ecbac[];
}

struct Slot { u8 head[0xc8]; u8 tail[0x170 - 0xc8]; };
#define SLOTS ((Slot *)(p + 0x42a34))
#define IDX (*(s32 *)(p + 0x43e54))
#define AT(o) ((void *)(p + (o)))

extern "C" s32 ov026_021eb4fc_usa_Function(u8 *p, s32 t)
{
    s32 f;
    s32 i; s32 n; s32 j;
    target_021ec804(p);
    f = t >> 12;
    target_021ec000(p, target_021ebc74(p, f, target_021ecbac, 0xf, 0xc));
    if (f >= 0x78) {
        target_0200aa6c(AT(0x430bc), target_021ec97c[IDX]);
        for (i = 0; i < target_021a2c44; i++)
            target_0200aa6c(SLOTS[i].tail, (s16)(target_021ec9dc[IDX] + 1));
        if (*(s32 *)(p + 0x43e58) != -1)
            target_0200ea20(AT(0x43b74), 1);
        target_0200aa6c(AT(0x437ec), (s16)(target_021eca0c[IDX] + 1));
        target_0200aa6c(AT(0x4395c), (s16)(target_021eca0c[IDX] + 1));
        target_0200aa6c(AT(0x4350c), target_021ec94c[IDX]);
        target_0200aa6c(AT(0x4367c), target_021eca18[IDX]);
    } else if (f >= 0x23) {
        target_0200aa6c(AT(0x430bc), target_021ec9b8[IDX]);
        target_0200aa6c(AT(0x437ec), (s16)(target_021eca0c[IDX] + 2));
        target_0200aa6c(AT(0x4395c), (s16)(target_021eca0c[IDX] + 2));
        target_0200aa6c(AT(0x4350c), target_021ec964[IDX]);
        target_0200aa6c(AT(0x4367c), target_021eca3c[IDX]);
        n = target_020b3f68(f - 0x23, 10) + 1;
        if (n > target_021a2c44)
            n = target_021a2c44;
        for (j = 0; j < n; j++) {
            Slot *q = &SLOTS[j];
            target_0200aa6c(q->tail, (s16)(target_021ec9dc[IDX] + 3));
            if (p[0x43e66] != 0)
                target_0200ea20(q, 1);
        }
    } else {
        target_0200ac00(AT(0x430bc));
        target_0200ac00(AT(0x437ec));
        target_0200ac00(AT(0x4395c));
        target_0200ac00(AT(0x4350c));
        target_0200ac00(AT(0x4367c));
    }
    return f >= 0xf0;
}
