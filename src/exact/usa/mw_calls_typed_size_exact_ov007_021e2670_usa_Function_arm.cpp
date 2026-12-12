/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayRecordInstrumentSelection ov007_021e2670_usa_Function
#define SetEntryAnimation target_02011960
#define ComputeMusicPlaybackPosition target_02034728
#define RefreshRecordPlaybackOrder target_021e37d0
#define PlayRecordInstrumentVoice target_021e28b0
#define PlayRecordSequenceVoice target_021e2a44
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define VBASE(s) ((s) + (*(s32 **)(s))[-3])

extern "C" {
void SetEntryAnimation(u8 *, s32, s32);
void ComputeMusicPlaybackPosition(u8 *, s32);
void RefreshRecordPlaybackOrder(u8 *);
void PlayRecordInstrumentVoice(u8 *, s32, s32, s32, s32);
void PlayRecordSequenceVoice(u8 *, s32, s32, s32);
void SetSpriteAnimationIndex(u8 *, s32);
}

extern "C" void PlayRecordInstrumentSelection(u8 *s)
{
#define T (s + 0x11000)
    if (T[0xc3c] != 0 && T[0xf64] == 0) {
        s32 t = W(T, 0xf30);
        if (t != 0) {
            W(T, 0xf30) = t - W(VBASE(s), 0x1c);
            SetEntryAnimation(s + 0xae3c, 0, 0);
            SetEntryAnimation(s + 0xafac, 0, 0);
            if (W(T, 0xf30) < 0) {
                W(T, 0xf30) = 0;
                SetEntryAnimation(s + 0xae3c, 0, 1);
                SetEntryAnimation(s + 0xafac, 0, 1);
            }
        } else {
            ComputeMusicPlaybackPosition(s + 0x11f14, W(VBASE(s), 0x1c));
        }
    }
    if (T[0xf2c] == 0)
        return;
    u8 *p = *(u8 **)(T + 0xfb0);
    s32 n = W(T, 0xf20);
    if (n >= (p[0x102] << 5)) {
        RefreshRecordPlaybackOrder(s);
        return;
    }
    s32 row = n / 32;
    s32 col = n % 32;
    s32 i;
    u8 *base = p + 0x107 + row * 0x114 + col;
    for (i = 0; i < 4; i++) {
        s32 c = (s8)base[i * 32];
        if (c != -1) {
            PlayRecordInstrumentVoice(s, row, i + 0xb, i, c);
            ComputeMusicPlaybackPosition(s + 0x11f14, 0);
        }
    }
    for (i = 0; i < 4; i++) {
        s32 c = (s8)base[0x80 + i * 32];
        if (c != -1) {
            PlayRecordSequenceVoice(s, row, 0xf, c);
            ComputeMusicPlaybackPosition(s + 0x11f14, 0);
        }
    }
    s32 q = col % 4;
    if (q == 0) {
        SetEntryAnimation(s + 0xae3c, 0, 1);
        SetEntryAnimation(s + 0xafac, 0, 1);
    }
    if (q != 0)
        return;
    for (i = 0; i <= 0xf; i++) {
        u8 *o = s + 0xb43c + i * 0x170;
        if (*(s16 *)(o + 0x140) != 0x95)
            SetSpriteAnimationIndex(o + 0xc8, 0x93);
    }
}
