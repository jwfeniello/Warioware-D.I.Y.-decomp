/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceEditorListPanels ov019_021fbc8c_usa_Function
#define PushMotionKeyframe target_0200d78c
#define PushShownMotionKeyframe target_0200d75c
#define SetEntryAnimation target_02011960
#define _s32_div_f target_020b3f68
#define ClearMotion target_0200d814
#define gNoCallback target_020bfc00
#define PlaceDisplayObject target_0200ef44
#define SetControlVisibility target_0200ea20
#define MovePositionIntoMotion target_0200ef04
#define GetEditorMaxScroll target_021f0d64
#define gMicrogameEditorCallbacks target_0220b5e0
#define MoveMotionIntoPosition target_0200ee98
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" u8 target_0220c870[];
extern "C" u8 target_02209c3c[];
extern "C" u8 gMicrogameEditorCallbacks[];
extern "C" u32 gNoCallback[];
extern "C" void PlaceDisplayObject(void *obj, s32 x, s32 y);
extern "C" void SetEntryAnimation(void *obj, s32 a, s32 b);
extern "C" void SetControlVisibility(void *obj, s32 a);
extern "C" void ClearMotion(void *obj);
extern "C" void PushMotionKeyframe(void *obj, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" void MovePositionIntoMotion(void *obj);
extern "C" void PushShownMotionKeyframe(void *obj, s32 a, s32 b, s32 x, s32 y, s32 f);
extern "C" s32 _s32_div_f(s32 a, s32 b);
extern "C" s32 GetEditorMaxScroll(void *p);
extern "C" void MoveMotionIntoPosition(void *obj);

#define W(o) (*(s32 *)(p + (o)))
#define TX(t, i) (*(s16 *)((t) + (i) * 0x40 + 2))
#define TY(t, i) (*(s16 *)((t) + (i) * 0x40 + 4))
#define BW(o) (*(s32 *)(gMicrogameEditorCallbacks + (o)))

#define CopyZero(p, off) \
    do { \
        *(u32 *)((p) + (off)) = gNoCallback[0]; \
        *(u32 *)((p) + (off) + 4) = gNoCallback[1]; \
    } while (0)

/* Places the list's two panels with its scroll bar and arrows. With `mode`
 * set the bar slides in and takes touches for a list of choices; else it
 * stands at its place for the rule lists. The thumb gets its travel from the
 * list's length, and the arrows are dark when nothing can scroll. */
extern "C" void PlaceEditorListPanels(u8 *p, s32 mode, s32 flag)
{
    s32 i;
    u8 *q = p + 0x2b000;

    for (i = 0; i < 7; i++) {
        u8 *o = p + 0x11d58 + i * 0x170;
        o[0x2c] &= ~1;
        PlaceDisplayObject(o, TX(target_0220c870, i), TY(target_0220c870, i));
    }
    for (i = 0; i < 0x16; i++) {
        u8 *o = p + 0x12840 + i * 0x170;
        o[0x2c] &= ~1;
        PlaceDisplayObject(o, TX(target_02209c3c, i), TY(target_02209c3c, i));
    }

    if (mode != 0) {
        for (i = 0; i < 0x16; i++)
            *(u16 *)(p + i * 0x170 + 0x129ac) = target_02209c3c[i * 0x40] | 8;
        *(u16 *)(p + 0x14686) = 0x32;
        SetEntryAnimation(p + 0x14670, 0, 0);
        SetEntryAnimation(p + 0x11d58, 0, 0);
        p[0x12618] &= ~0x80;
        SetEntryAnimation(p + 0x125f8, 0, 2);
        W(0x13e3c) = BW(0x248);
        W(0x13e40) = BW(0x24c) - 0x70;
        W(0x13e44) = BW(0x240);
        W(0x13e48) = BW(0x244) - 0x70;
        W(0x13e5c) = BW(0xe0);
        W(0x13e60) = BW(0xe4) - 0x70;
        W(0x13e64) = BW(0x268);
        W(0x13e68) = BW(0x26c) - 0x70;
        CopyZero(p, 0x1359c);
        CopyZero(p, 0x135a4);
        CopyZero(p, 0x135bc);
        CopyZero(p, 0x135c4);
        CopyZero(p, 0x11cdc);
    } else {
        for (i = 0; i < 0x16; i++)
            *(u16 *)(p + i * 0x170 + 0x129ac) = 0x18;
        *(u16 *)(p + 0x14686) = 0x22;
        SetEntryAnimation(p + 0x14670, 0, 1);
        SetEntryAnimation(p + 0x11d58, 0, 1);
        p[0x12618] |= 0x80;
        SetEntryAnimation(p + 0x125f8, 0, 3);
        W(0x1359c) = BW(0xb0);
        W(0x135a0) = BW(0xb4) - 0x70;
        W(0x135a4) = BW(0x4d0);
        W(0x135a8) = BW(0x4d4) - 0x70;
        W(0x135bc) = BW(0xd0);
        W(0x135c0) = BW(0xd4) - 0x70;
        W(0x135c4) = BW(0x210);
        W(0x135c8) = BW(0x214) - 0x70;
        CopyZero(p, 0x13e3c);
        CopyZero(p, 0x13e44);
        CopyZero(p, 0x13e5c);
        CopyZero(p, 0x13e64);
        W(0x11cdc) = BW(0x208);
        W(0x11ce0) = BW(0x20c) - 0x70;
    }

    SetControlVisibility(p + 0x11c80, 1);
    SetControlVisibility(p + 0x12768, 1);
    p[0x11cac] &= ~1;
    p[0x12794] &= ~1;
    ClearMotion(p + 0x11ca4);
    ClearMotion(p + 0x1278c);
    if (mode != 0) {
        PushMotionKeyframe(p + 0x11ca4, 0, -1, 0, 0, 0, 0);
        PushMotionKeyframe(p + 0x11ca4, 0x10, -1, 0, 0, 0, 1);
        PushMotionKeyframe(p + 0x11ca4, 0x1c, -1, 0, 0, 0, 1);
        PushMotionKeyframe(p + 0x1278c, 0, -1, 0, 0, 0, 0);
        PushMotionKeyframe(p + 0x1278c, 0x10, -1, 0, 0, 0, 1);
        PushMotionKeyframe(p + 0x1278c, 0x1c, -1, 0, 0, 0, 1);
    } else {
        PushMotionKeyframe(p + 0x11ca4, 0, -1, 0, 0, 0, 0);
        PushMotionKeyframe(p + 0x11ca4, 1, -1, 0, 0, 0, 1);
        PushMotionKeyframe(p + 0x11ca4, 8, -1, 0, 0, 0, 1);
        PushMotionKeyframe(p + 0x1278c, 0, -1, 0, 0, 0, 0);
        PushMotionKeyframe(p + 0x1278c, 1, -1, 0, 0, 0, 1);
        PushMotionKeyframe(p + 0x1278c, 8, -1, 0, 0, 0, 1);
    }

    s32 d = *(s32 *)(q + 0x860) - (*(s32 *)(q + 0x864) + *(s32 *)(q + 0x868));
    *(s32 *)(q + 0x870) = d << 2;
    if ((d << 2) > 0x50)
        *(s32 *)(q + 0x870) = 0x50;

    for (i = 0; i <= 0x14; i++) {
        u8 *e = target_02209c3c + i * 0x40;
        u8 *o = p + 0x12840 + i * 0x170;
        s16 *slot = (s16 *)(p + i * 0x170 + 0x12856);
        MovePositionIntoMotion(o);
        if (mode != 0) {
            s32 a = -1, b = -1;
            if (i == 9 || i == 0xf) {
                a = 0x67;
                b = 0x66;
            } else if (i == 0x14) {
                a = 0x63;
                b = 0x64;
            }
            s16 y = (s16)(*(s16 *)(e + 4) + (flag != 0 ? 0 : 0x38));
            if (i >= 0x10) {
                PushShownMotionKeyframe(o + 0x24, 0, a, (s16)(*(s16 *)(e + 2) + 0x20), y, 4);
                PushShownMotionKeyframe(o + 0x24, 4, b, *(s16 *)(e + 2), y, 4);
                PushShownMotionKeyframe(o + 0x24, 0xc, a, *(s16 *)(e + 2), y, 4);
            } else {
                s32 t = _s32_div_f(*(s32 *)(q + 0x858) * *(s32 *)(q + 0x870), d);
                PushShownMotionKeyframe(o + 0x24, 0, a, (s16)(*(s16 *)(e + 2) + 0x20), (s16)(y - t), 4);
                t = _s32_div_f(*(s32 *)(q + 0x858) * *(s32 *)(q + 0x870), d);
                PushShownMotionKeyframe(o + 0x24, 4, b, *(s16 *)(e + 2), (s16)(y - t), 4);
                PushShownMotionKeyframe(o + 0x24, 0xc, a, *(s16 *)(e + 2), (s16)(*(s16 *)(e + 4) + 0x94), 4);
                t = _s32_div_f(*(s32 *)(q + 0x858) * *(s32 *)(q + 0x870), d);
                *slot = (s16)t;
            }
        } else {
            s16 y = (s16)(i >= 0x10 ? *(s16 *)(e + 4) - 0x10 : *(s16 *)(e + 4) - 2);
            PushShownMotionKeyframe(o + 0x24, 0, -1, *(s16 *)(e + 2), y, 4);
            PushShownMotionKeyframe(o + 0x24, 4, -1, *(s16 *)(e + 2), y, 4);
            if (i < 0x10) {
                s32 t = _s32_div_f(*(s32 *)(q + 0x858) * *(s32 *)(q + 0x870), d);
                *slot = (s16)t;
            }
        }
    }

    SetEntryAnimation(p + 0x13530, 0, GetEditorMaxScroll(p) >= 1 ? 0 : 2);
    SetEntryAnimation(p + 0x13dd0, 0, GetEditorMaxScroll(p) >= 1 ? 0 : 2);
    if (mode != 0)
        *(s16 *)(p + 0x14686) = (flag != 0 ? 0 : 0x38) + 0x32;

    for (i = 1; i <= 6; i++) {
        u8 *o = p + 0x11d58 + i * 0x170;
        MovePositionIntoMotion(o);
        s32 x = TX(target_0220c870, i);
        if (mode != 0) {
            s32 y = TY(target_0220c870, i);
            s16 y2 = (s16)(*(s32 *)(q + 0x870) + (y + 0x1c));
            PushShownMotionKeyframe(o + 0x24, 0, -1, x, y, 0);
            PushShownMotionKeyframe(o + 0x24, 4, -1, x, y, 4);
            PushShownMotionKeyframe(o + 0x24, 0xc, -1, x, y2, 4);
        } else {
            s16 y = (s16)(*(s32 *)(q + 0x870) + (TY(target_0220c870, i) + 0x46));
            PushShownMotionKeyframe(o + 0x24, 0, -1, x, y, 4);
            PushShownMotionKeyframe(o + 0x24, 1, -1, x, y, 4);
            PushShownMotionKeyframe(o + 0x24, 4, -1, x, y, 4);
        }
    }

    if (mode != 0) {
        MoveMotionIntoPosition(p + 0x2f18);
        p[0x2f44] &= ~1;
        ClearMotion(p + 0x2f3c);
        PushMotionKeyframe(p + 0x2f3c, 0, -1, 0, 0, 0, 1);
        PushMotionKeyframe(p + 0x2f3c, 0x14, -1, 0, 0, 0, 0);
        PushMotionKeyframe(p + 0x2f3c, 0x1c, -1, 0, 0, 0, 0);
    }
}
