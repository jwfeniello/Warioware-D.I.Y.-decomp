/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMessageString target_0200c3cc
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationIfChanged target_0200aa6c
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptPositions_0203822c target_0203822c
#define AnimatePromptText target_0203956c
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetWidgetValueAndAnimate target_02039324
#define ResetInstrumentPickerSprites target_021deb10
#define UploadDrumPreviewTiles target_021def24
#define MemCopyAsm target_020956d8
#define SetSoundPatternColumnValue target_021f4d20
#define SetSoundSlotParameter target_021f4ca0
#define SetSoundSlotSelection target_021f4ce0
#define ShowElementAtD4C target_02039834
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))

struct Pt {
    s32 x;
    s32 y;
};

extern "C" void *GetMessageString(void *, s32);
extern "C" void SetSelectionPromptLayout(void *, s32, s32, s32, s32, s32, s32, s32, s32, void *, void *, s32, s32, s32,
                                s32, s32, s32);
extern "C" void ConfigurePromptPositions_0203822c(void *, void *, Pt, Pt, Pt, Pt);
extern "C" void SetWidgetValueAndAnimate(void *, void *);
extern "C" void AnimatePromptText(void *, void *, s32);
extern "C" void ResetInstrumentPickerSprites(void *);
extern "C" void UploadDrumPreviewTiles(void *);
extern "C" void MemCopyAsm(void *, void *, s32);
extern "C" void SetSoundPatternColumnValue(void *, s32, s32);
extern "C" void SetSoundSlotParameter(void *, s32, s32);
extern "C" void SetSoundSlotSelection(void *, s32, s32);
extern "C" void SetSpriteAnimationIndex(void *, s32);
extern "C" void SetAnimationIfChanged(void *, s32);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetControlPositionAndRefresh(void *, s32, s32);
extern "C" void MoveWidgetToAbsolutePositionAlt(void *, s32, s32, s32, s32);
extern "C" void ShowElementAtD4C(void *);

extern "C" u8 target_021a2760[];
extern "C" u8 target_0220a244[];
extern "C" u8 *target_021a2c1c;
extern "C" u8 target_0220ae9e[];
extern "C" u8 target_0220aea0[];
extern "C" u8 target_0220b09e[];
extern "C" u8 target_0220b0a0[];
extern "C" u8 target_0220ad1c[];

#define KIND F32(a, 0x209ec)

/* Point from the layout table, y shifted up by 0x70. */
#define MKPT(p, off)                                   \
    do {                                               \
        (p).x = F32(target_0220a244, (off));           \
        (p).y = F32(target_0220a244, (off) + 4) - 0x70; \
    } while (0)

#define TAIL()                                                    \
    do {                                                          \
        F8(a, 0x1c5d0) = 1;                                       \
        if (F8(a, 0x1c5d2) != 0) {                                \
            SetSpriteAnimationIndex(a + 0xddbc, 0xb0);                    \
            FS16(a, 0xdd0a) = KIND * 0x14 + 0x46;                 \
        } else {                                                  \
            SetSpriteAnimationIndex(a + 0xddbc, 0xae);                    \
            FS16(a, 0xdd0a) = 0x6e;                               \
        }                                                         \
    } while (0)

#define COPYLOOP(dst, src)                                                        \
    do {                                                                          \
        for (i = 0; i < target_021a2c1c[6]; i++)                                  \
            F8(a + i, dst) = F8(target_021a2c1c + i * 0x114 + KIND, src);         \
        F8(a, 0x2244b) = 1;                                                       \
        MemCopyAsm(target_021a2c1c, a + 0x20a64, 0x19e7);                   \
    } while (0)

extern "C" void ov018_021f1fd4_usa_Function(u8 *a)
{
    s32 row = (F32(a, 0x1c5f0) + 1) / 32;
    s32 i, v, k, n;
    void *res;
    s16 x, y;
    Pt p0, p1, p2, p3;

    switch (F32(a, 0x209f0)) {
    case 0:
        k = KIND;
        res = GetMessageString(target_021a2760, k == 4 ? 0x160006 : 0x16000a);
        n = k == 4 ? 6 : 4;
        SetSelectionPromptLayout(a, 1, 0, 0x1e, 0x15, 7, 1, 0x12, 2, a + 0x2500, res, 0x220, n, 1, 2, 0xb, 0xc);
        MKPT(p0, 0x150);
        MKPT(p1, 0x148);
        MKPT(p2, 0x2a8);
        MKPT(p3, 0x2a0);
        ConfigurePromptPositions_0203822c(a, a + 0x25a8, p0, p1, p2, p3);
        k = KIND;
        v = F8(target_021a2c1c + row * 0x114 + k, 0x111);
        SetWidgetValueAndAnimate(a, GetMessageString(target_021a2760, 0x130008 + v + (k == 4 ? 0x30 : 0)));
        F32(a, 0xa814) = row;
        F32(a, 0xa818) = KIND;
        F8(a, 0xa81c) = v;
        ResetInstrumentPickerSprites(a + 0x25a8);
        if (KIND == 4)
            UploadDrumPreviewTiles(a + 0x25a8);
        COPYLOOP(0x20a00, 0x111);
        SetSoundPatternColumnValue(a, (u8)KIND, v);
        TAIL();
        if (F8(a, 0x22459) == 0)
            ShowElementAtD4C(a);
        break;
    case 1:
        res = GetMessageString(target_021a2760, 0x16000b);
        SetSelectionPromptLayout(a, 6, 4, 0x14, 0x10, 8, 6, 0x10, 2, a + 0x2500, res, 0x220, 0, 1, 2, 0xb, 0xc);
        MKPT(p0, 0x130);
        MKPT(p1, 0x128);
        MKPT(p2, 0x88);
        MKPT(p3, 0x260);
        ConfigurePromptPositions_0203822c(a, a + 0x1a3d4, p0, p1, p2, p3);
        F32(a, 0x209f8) = F8(target_021a2c1c + row * 0x114 + KIND, 0x107);
        AnimatePromptText(a, GetMessageString(target_021a2760, F32(a, 0x209f8) + 0x13004e), 0);
        v = F32(a, 0x209f8);
        SetControlPositionAndRefresh(a + 0x1abdc, FS16(target_0220ae9e, v << 6), FS16(target_0220aea0, v << 6));
        SetSpriteAnimationIndex(a + 0x1ae14, (s16)(F32(a, 0x209f8) + 0x6a));
        v = F32(a, 0x209f8);
        if (v != 0) {
            SetSpriteAnimationIndex(a + 0x1af84, (s16)(v + 0x6e));
            SetControlVisibility(a + 0x1aebc, 1);
        } else {
            SetControlVisibility(a + 0x1aebc, 0);
        }
        COPYLOOP(0x20a18, 0x107);
        SetSoundSlotParameter(a, (u8)KIND, (u8)F32(a, 0x209f8));
        TAIL();
        break;
    case 2:
        res = GetMessageString(target_021a2760, 0x160005);
        SetSelectionPromptLayout(a, 6, 4, 0x14, 0x10, 8, 6, 0x10, 2, a + 0x2500, res, 0x220, 0, 1, 2, 0xb, 0xc);
        MKPT(p0, 0x250);
        MKPT(p1, 0x240);
        MKPT(p2, 0x228);
        MKPT(p3, 0x218);
        ConfigurePromptPositions_0203822c(a, a + 0x1b02c, p0, p1, p2, p3);
        F32(a, 0x209fc) = F8(target_021a2c1c + row * 0x114 + KIND, 0x10c);
        AnimatePromptText(a, GetMessageString(target_021a2760, F32(a, 0x209fc) + 0x130001), 0);
        v = F32(a, 0x209fc);
        SetControlPositionAndRefresh(a + 0x1b834, FS16(target_0220b09e, v << 6), FS16(target_0220b0a0, v << 6));
        FS16(a, 0x1bb28) = FS16(a + F32(a, 0x209fc) * 0x170, 0x1b118);
        v = FS16(a, 0x1bc54);
        if (F32(a, 0x1c5cc) == 1) {
            switch (v) {
            case 0x62:
            case 0x66:
            case 0x68:
                SetAnimationIfChanged(a + 0x1bbdc, 0x64);
                break;
            case 0x63:
            case 0x67:
            case 0x69:
                SetAnimationIfChanged(a + 0x1bbdc, 0x65);
                break;
            }
        } else {
            switch (v) {
            case 0x64:
            case 0x66:
            case 0x68:
                SetAnimationIfChanged(a + 0x1bbdc, 0x62);
                break;
            case 0x65:
            case 0x67:
            case 0x69:
                SetAnimationIfChanged(a + 0x1bbdc, 0x63);
                break;
            }
        }
        COPYLOOP(0x20a30, 0x10c);
        SetSoundSlotSelection(a, (u8)KIND, (u8)F32(a, 0x209fc));
        TAIL();
        break;
    }
    y = FS16(target_0220ad1c, 0x44);
    x = FS16(target_0220ad1c, 0x42);
    MoveWidgetToAbsolutePositionAlt(a + 0xabec, x, y, 8, 4);
    MoveWidgetToAbsolutePositionAlt(a + 0xb114, x, (s16)(y + 0x20), 8, 4);
    F8(a, 0x1c5d1) = 0;
}
