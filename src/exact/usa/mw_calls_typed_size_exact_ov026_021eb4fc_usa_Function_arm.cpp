/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneSpriteForTransferValue ov026_021eb4fc_usa_Function
#define SetAnimationIfChanged target_0200aa6c
#define SetAnimationTotalDuration target_0200ac00
#define gPlayMaxLives target_021a2c44
#define SetControlVisibility target_0200ea20
#define SetSceneSpriteFromTransferValue target_021ec804
#define SelectTimedEntry target_021ebc74
#define SetSceneBackground target_021ec000
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

extern "C" {
void SetSceneSpriteFromTransferValue(u8 *);
s32 SelectTimedEntry(u8 *, s32, void *, s32, s32);
void SetSceneBackground(u8 *, s32);
void SetAnimationIfChanged(void *, s32);
void SetAnimationTotalDuration(void *);
void SetControlVisibility(void *, s32);
int _s32_div_f(int, int);
extern s16 target_021ec97c[];
extern s16 target_021ec9dc[];
extern s16 target_021eca0c[];
extern s16 target_021ec94c[];
extern s16 target_021eca18[];
extern s16 target_021ec9b8[];
extern s16 target_021ec964[];
extern s16 target_021eca3c[];
extern s32 gPlayMaxLives;
extern u8 target_021ecbac[];
}

struct Slot { u8 head[0xc8]; u8 tail[0x170 - 0xc8]; };
#define SLOTS ((Slot *)(p + 0x42a34))
#define IDX (*(s32 *)(p + 0x43e54))
#define AT(o) ((void *)(p + (o)))

extern "C" s32 SetSceneSpriteForTransferValue(u8 *p, s32 t)
{
    s32 f;
    s32 i; s32 n; s32 j;
    SetSceneSpriteFromTransferValue(p);
    f = t >> 12;
    SetSceneBackground(p, SelectTimedEntry(p, f, target_021ecbac, 0xf, 0xc));
    if (f >= 0x78) {
        SetAnimationIfChanged(AT(0x430bc), target_021ec97c[IDX]);
        for (i = 0; i < gPlayMaxLives; i++)
            SetAnimationIfChanged(SLOTS[i].tail, (s16)(target_021ec9dc[IDX] + 1));
        if (*(s32 *)(p + 0x43e58) != -1)
            SetControlVisibility(AT(0x43b74), 1);
        SetAnimationIfChanged(AT(0x437ec), (s16)(target_021eca0c[IDX] + 1));
        SetAnimationIfChanged(AT(0x4395c), (s16)(target_021eca0c[IDX] + 1));
        SetAnimationIfChanged(AT(0x4350c), target_021ec94c[IDX]);
        SetAnimationIfChanged(AT(0x4367c), target_021eca18[IDX]);
    } else if (f >= 0x23) {
        SetAnimationIfChanged(AT(0x430bc), target_021ec9b8[IDX]);
        SetAnimationIfChanged(AT(0x437ec), (s16)(target_021eca0c[IDX] + 2));
        SetAnimationIfChanged(AT(0x4395c), (s16)(target_021eca0c[IDX] + 2));
        SetAnimationIfChanged(AT(0x4350c), target_021ec964[IDX]);
        SetAnimationIfChanged(AT(0x4367c), target_021eca3c[IDX]);
        n = _s32_div_f(f - 0x23, 10) + 1;
        if (n > gPlayMaxLives)
            n = gPlayMaxLives;
        for (j = 0; j < n; j++) {
            Slot *q = &SLOTS[j];
            SetAnimationIfChanged(q->tail, (s16)(target_021ec9dc[IDX] + 3));
            if (p[0x43e66] != 0)
                SetControlVisibility(q, 1);
        }
    } else {
        SetAnimationTotalDuration(AT(0x430bc));
        SetAnimationTotalDuration(AT(0x437ec));
        SetAnimationTotalDuration(AT(0x4395c));
        SetAnimationTotalDuration(AT(0x4350c));
        SetAnimationTotalDuration(AT(0x4367c));
    }
    return f >= 0xf0;
}
