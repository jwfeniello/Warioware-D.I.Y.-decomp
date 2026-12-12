/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define gMusicEditTrack target_021a2c48
#define SetSpriteAnimationIndex target_0200aa2c
#define gMusicEditPatternIndex target_021a2bac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS8(p, o) (*(s8 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetSpriteAnimationIndex(void *, s32);
extern "C" s32 gMusicEditTrack;
extern "C" s32 gMusicEditPatternIndex;

extern "C" void ov018_021eaa44_usa_Function(u8 *a)
{
    s32 base = FS16(a, 0xafc8) - 0x78;
    s32 i, v;
    u8 *o;

    if (gMusicEditTrack != 4) {
        for (i = 0; i < 0x20; i++) {
            v = FS8(a + gMusicEditPatternIndex * 0x114 + (gMusicEditTrack << 5) + i, 0x2b781);
            o = a + 0x175bc + i * 0x170;
            SetControlVisibility(o, v != -1);
            if ((F8(o, 0x20) >> 3) & 1) {
                SetSpriteAnimationIndex(o + 0xc8, (s16)(gMusicEditTrack + 0x100));
                FS16(a + i * 0x170, 0x175d2) = -v * 6 + 0x48;
                if (base + FS16(a + i * 0x170, 0x175d0) < -0x60)
                    SetControlVisibility(o, 0);
                if (base + FS16(a + i * 0x170, 0x175d0) > 0x60)
                    SetControlVisibility(o, 0);
            }
        }
    } else {
        for (i = 0; i < 0x20; i++) {
            o = a + 0x175bc + i * 0x170;
            v = FS8(a + gMusicEditPatternIndex * 0x114 + i, 0x2b801);
            SetControlVisibility(o, v != -1);
            if ((F8(o, 0x20) >> 3) & 1) {
                SetSpriteAnimationIndex(o + 0xc8, (s16)(v + 0x98));
                F32(o, 0xf4) = 0;
                FS16(a + i * 0x170, 0x175d2) = -v * 11 + 0x48;
                if (base + FS16(a + i * 0x170, 0x175d0) < -0x60)
                    SetControlVisibility(o, 0);
                if (base + FS16(a + i * 0x170, 0x175d0) > 0x60)
                    SetControlVisibility(o, 0);
            }
        }
    }
}
