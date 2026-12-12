/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuListRowInput ov004_021e8f48_usa_Function
#define SetMenuRecordButtonState target_021e4eb4
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define GetAbsoluteY target_0200eeec
#define HwDivide64ThenConvert target_0208f6d8
#define GetMenuSlotValue target_021e7c00
#define AdvanceMenuListScroll target_021e8618
#define ApplySpriteOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
#define InvokeWidgetCallback target_0200e814
#define DrawCachedRowLabel target_021de8ec
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" u8 target_021a2b5d[];
extern "C" u8 target_021a2b71[];
extern "C" u8 target_020c97d8[];
extern "C" u8 target_021ea6c4[];
extern "C" s32 GetMenuSlotValue(void *a);
extern "C" s32 HwDivide64ThenConvert(s32 a, s32 b);
extern "C" s32 GetSceneSelectionIndex_021ea4b8(void *p, s32 mode);
extern "C" void AdvanceMenuListScroll(void *p, void *obj);
extern "C" void ApplySpriteOnce(void *a, s32 b);
extern "C" void StopSoundHandle_02005be0(void *a, s32 b);
extern "C" void InvokeWidgetCallback(void *obj);
extern "C" s32 GetAbsoluteY(void *obj);
extern "C" void SetMenuRecordButtonState(void *p, void *obj, s32 a, s32 b, s32 c);
extern "C" void DrawCachedRowLabel(void *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void fn1c();
};

#define B(x) (*(u8 *)(x))
#define H(x) (*(u16 *)(x))
#define SH(x) (*(s16 *)(x))
#define S(x) (*(s32 *)(x))

#define SET_TILT(p, val)                                         \
    do {                                                         \
        S(p + 0x2b54) = (val);                                   \
        s32 a_ = SH(p + 0x23ad2) + 4;                            \
        if (a_ < 0) {                                            \
            a_ = -a_;                                            \
        }                                                        \
        H(p + 0x2b6c) = (u16)(a_ / 32);                          \
        AdvanceMenuListScroll(p, p + 0x23abc);                         \
        ApplySpriteOnce(p + 0x128, 0x2e);                        \
    } while (0)

#define SHOW1(p, idx, kind, o) DrawCachedRowLabel(p + 0x3160, 0x14, 4, S(p + (idx) * 4 + o), 8, 4, 6, kind)
#define SHOW(p, obj, idx, kind, sel)                 \
    switch (sel) {                                   \
    case 0: SHOW1(p, idx, kind, 0x24e0); break;      \
    case 1: SHOW1(p, idx, kind, 0x24f8); break;      \
    case 2: SHOW1(p, idx, kind, 0x2518); break;      \
    }

extern "C" void HandleMenuListRowInput(u8 *p, Obj *obj)
{
    u8 *o = (u8 *)obj;
    u8 mode = B(target_021a2b5d);
    if (B(p + 0x2b49) == 1) {
        H(o + 0x16) = (u16)(GetMenuSlotValue(target_020c97d8) - H(p + 0x2b58) + H(p + 0x2b5a));
        s32 y = SH(o + 0x16);
        if (y < 0x32) {
            H(o + 0x16) = 0x32;
        } else {
            s32 m = H(p + 0x2b5c) + 0x32;
            if (m < y) {
                H(o + 0x16) = (u16)m;
            }
        }
        s32 num = B(p + 0x2b3e) - 4;
        s32 den = H(p + 0x2b5c);
        s32 f = 0;
        if (den != 0) {
            f = HwDivide64ThenConvert(num << 5, den);
        }
        s32 prod = f * (SH(o + 0x16) - 0x32);
        s32 r = GetSceneSelectionIndex_021ea4b8(p, mode);
        H(p + 0x23ad2) = (u16)((s16)(r << 5) + (s16)(-4 - (prod >> 12)));
        s32 w = SH(p + 0x23ad2);
        if (w <= -0x24) {
            SET_TILT(p, 1);
        } else if (w >= 0x1c) {
            SET_TILT(p, 2);
        } else {
            StopSoundHandle_02005be0(p + 0x128, 0);
        }
        InvokeWidgetCallback(p + 0x23abc);
    } else {
        s32 r = GetSceneSelectionIndex_021ea4b8(p, mode);
        s32 d = (r << 5) - GetAbsoluteY(p + 0x23abc) - 4;
        u8 c = B(p + 0x2b3f);
        s32 f = 0;
        if (c != 0) {
            f = HwDivide64ThenConvert(H(p + 0x2b5c), c << 5);
        }
        H(p + 0x187b6) = (u16)(((d * f) >> 12) + 0x32);
    }
    u8 lim[3];
    lim[0] = target_021ea6c4[3];
    lim[1] = target_021ea6c4[4];
    lim[2] = target_021ea6c4[5];
    s32 idx = GetSceneSelectionIndex_021ea4b8(p, mode);
    u8 m2 = B(target_021a2b5d);
    u8 sel = B(target_021a2b71);
    if (m2 == 4) {
        if (GetAbsoluteY(p + 0x23abc) > -4 && S(p + 0x2b4c) != 1) {
            if (idx != 0) {
                if (SH(p + 0x2b40) >= -1) {
                    SetMenuRecordButtonState(p, p + 0x1a5d0, idx, 0, 1);
                    SHOW(p, obj, idx - 1, 1, sel);
                } else {
                    SetMenuRecordButtonState(p, p + 0x1a5d0, idx, 0, 0);
                }
            }
            S(p + 0x2b4c) = 1;
        } else if (GetAbsoluteY(p + 0x23abc) <= -4 && S(p + 0x2b4c) != 2) {
            if (idx != lim[sel] - 4) {
                if (SH(p + 0x2b40) >= 4) {
                    SetMenuRecordButtonState(p, p + 0x1ad00, idx + 5, 0, 1);
                    SHOW(p, obj, idx + 4, 0x15, sel);
                } else {
                    SetMenuRecordButtonState(p, p + 0x1ad00, idx + 5, 0, 0);
                }
            }
            S(p + 0x2b4c) = 2;
        }
    }
    obj->fn1c();
}
