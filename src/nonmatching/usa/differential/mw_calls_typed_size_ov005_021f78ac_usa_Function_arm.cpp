/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferSlotEnabled target_0220185c
#define SetControlVisibility target_0200ea20
#define HandleResourceChunk1A target_0200b8a0
#define GetMessageString target_0200c3cc
#define DrawCenteredTaggedText target_0200bea0
#define GetTransferContext_020263b8 target_020263b8
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferWidgetAnimations target_022025a8
#define InitWideStringNameEntry target_02020b98
#define InitializeUoreSettings target_021e0bbc
#define TransferInitializeWorkerStorage target_020263f0
#define Transfer_GetByte31F8 target_02026428
#define SaveTransferChanges target_021f8284
#define SetModeIndicatorControlsVisibility target_021fa520
#define UpdateTransferContextByte target_021ffffc
#define ShowTransferModePanelLayout target_021fa784
#define ConfigureTransferSceneLayers target_021fa5b0
#define SetTransferRowCallbacksAndPositions target_021febdc
#define Transfer_GetField9C target_020265c0
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define DrawTextWithRect target_021f7e90
#define MemClear target_020b68d0
#define FormatTransferMessageText target_021decc0
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define CopyTilesWithDefault target_01ff87cc
#define Transfer_Call0202178c target_02026418
#define ResetTransferWidgets10AtE3FC target_021fecd8
#define ResetTransferWidgets5At9B44 target_021fed1c
#define ResetTransferWidgetsAndRefresh target_021ff318
#define RefreshTransferSlotActions target_021f8304
#define SetAnimationTotalDuration target_0200ac00
#define HideTransferPanelControls4 target_02202574
#define SelectTransferListWidget_021f7ecc target_021f7ecc
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned long long u64;

struct Pair { u32 a; u32 b; };
struct Two { u8 a; u8 b; };

extern "C" u8 *target_021a2b90;
extern "C" s32 target_021a2bc8;
extern "C" s32 target_021a2b84;
extern "C" u8 target_021a2b65;
extern "C" u8 target_021a2760[];
extern "C" u8 target_021a2d5f[];
extern "C" u8 target_02204fa0[];
extern "C" void HandleResourceChunk1A(void);

extern "C" void *GetTransferContext_020263b8(void);
extern "C" void DrawTransferModeTilemap(u8 *p);
extern "C" void SetTransferSlotEnabled(u8 *p, s32 a, s32 b, s32 c);
extern "C" void SetTransferWidgetAnimations(u8 *p, s32 a);
extern "C" void InitWideStringNameEntry(void *b);
extern "C" void InitializeUoreSettings(void *b);
extern "C" void TransferInitializeWorkerStorage(void *w, void *b, void *x, void *y, s32 e, s32 f);
extern "C" u8 Transfer_GetByte31F8(void *w);
extern "C" void SaveTransferChanges(u8 *p);
extern "C" void SetControlVisibility(void *p, s32 a);
extern "C" void SetModeIndicatorControlsVisibility(u8 *p, s32 a);
extern "C" void UpdateTransferContextByte(u8 *p);
extern "C" void ShowTransferModePanelLayout(u8 *p, s32 a);
extern "C" void ConfigureTransferSceneLayers(u8 *p, s32 a);
extern "C" void SetTransferRowCallbacksAndPositions(u8 *p, Pair b, Pair a, s32 f);
extern "C" u64 Transfer_GetField9C(void *w);
extern "C" void SetMessageArg(void *o, s32 a, void *s);
extern "C" void *GetMessageString(void *o, u32 id);
extern "C" void ExpandTextMarkers(void *o, void *s);
extern "C" Pair DrawTextWithRect(void *o, u32 v);
extern "C" void DrawCenteredTaggedText(void *o, s32 x, s32 y, s32 d, u32 s, void (*fn)(void), s32 z);
extern "C" void MemClear(void *b, s32 n);
extern "C" void FormatTransferMessageText(void *b, u32 lo, u32 hi);
extern "C" u32 NNSi_G2dGetTextDirection(u32 x);
extern "C" void NNSi_G2dTextCanvasDrawTaggedText(void *o, s32 x, s32 y, s32 d, void *s, void (*fn)(void), s32 z, Two t);
extern "C" void CopyTilesWithDefault(void *p, s32 a, s32 b);
extern "C" void Transfer_Call0202178c(void *w);
extern "C" void ResetTransferWidgets10AtE3FC(u8 *p);
extern "C" void ResetTransferWidgets5At9B44(u8 *p);
extern "C" s32 ResetTransferWidgetsAndRefresh(u8 *p, void *o, s32 a);
extern "C" void RefreshTransferSlotActions(u8 *p);
extern "C" void SetAnimationTotalDuration(void *o);
extern "C" void HideTransferPanelControls4(u8 *p);
extern "C" void SelectTransferListWidget_021f7ecc(u8 *p, void *o);

#define FA(o) (*(u32 *)(target_02204fa0 + (o)))

typedef void (*VFn1)(void *, s32);
typedef void (*VFn2)(void *, s32, s32, s32, s32, s32);

extern "C" void ov005_021f78ac_usa_Function(u8 *p, s32 a, s32 b, s32 c)
{
    void *w;
    if (c != 0)
        return;
    w = GetTransferContext_020263b8();
    if (a != 0) {
        u8 info[0x70];
        s8 digits[40];
        volatile u32 s[2];
        s8 tmp[4];
        Pair pb, pa;
        Pair q;
        Two t;
        u64 r;
        u32 lo, hi;
        s32 i;
        *(u32 *)(p + 0x28d50) = 8;
        DrawTransferModeTilemap(p);
        *(u32 *)(p + 0x28d5c) = FA(0x4e0);
        *(u32 *)(p + 0x28d60) = FA(0x4e4);
        SetTransferSlotEnabled(p, 1, 1, 0);
        SetTransferSlotEnabled(p, 2, 0, b);
        SetTransferWidgetAnimations(p, 5);
        if (b != 0) {
            u8 *g;
            target_021a2bc8 = -1;
            target_021a2b84 = -1;
            InitWideStringNameEntry(info);
            InitializeUoreSettings(info);
            g = target_021a2b90;
            TransferInitializeWorkerStorage(w, info, g + 0x1c, g + 0x8c, 0x32, 1);
            target_021a2b65 = Transfer_GetByte31F8(w);
        } else {
            SaveTransferChanges(p);
        }
        SetControlVisibility(p + 0x31ec, 1);
        SetModeIndicatorControlsVisibility(p, 0);
        SetControlVisibility(p + 0x32c4, 1);
        SetControlVisibility(p + 0x3434, 1);
        UpdateTransferContextByte(p);
        if (b != 0)
            ShowTransferModePanelLayout(p, 7);
        ConfigureTransferSceneLayers(p, 0);
        {
            pa.a = FA(0x4d0);
            pb.a = FA(0x4d8);
            pb.b = FA(0x4dc) - 0x70;
            pa.b = FA(0x4d4) - 0x70;
            SetTransferRowCallbacksAndPositions(p, pb, pa, 1);
        }
        r = Transfer_GetField9C(w);
        lo = (u32)r;
        hi = (u32)(r >> 32);
        ((VFn1 *)(*(u8 **)(p + 0x28bc4)))[1](p + 0x28bb0, 2);
        if (r != 0) {
            for (i = 0; i < 3; i++)
                ((VFn2 *)(*(u8 **)(p + 0x28bc4)))[2](p + 0x28bb0, 0, i * 0x48, 0x18, 0x40, 0x10);
        }
        SetMessageArg(p + 0x28cc8, 0, target_021a2d5f);
        ExpandTextMarkers(p + 0x28cc8, GetMessageString(target_021a2760, 0x700a1));
        {
            q = DrawTextWithRect(p + 0x28bc8, *(u32 *)(p + 0x28ccc));
            s[1] = q.b;
            s[0] = q.a;
        }
        DrawCenteredTaggedText(p + 0x28bc8, 0x68, 0xf - (s32)s[1] / 2, 1, *(u32 *)(p + 0x28ccc), HandleResourceChunk1A, 0);
        if (r != 0) {
            u8 *o6 = p + 0x3434;
            s32 x, y;
            MemClear(tmp, 4);
            y = *(s16 *)(o6 + 0x16) - 0x34;
            x = *(s16 *)(o6 + 0x14) - 0x85;
            FormatTransferMessageText(digits, lo, hi);
            for (i = 0; i < 12; i++) {
                s32 j;
                u32 v;
                if (i % 4 == 0)
                    x += 8;
                for (j = 0; j < 3; j++)
                    tmp[j] = digits[i * 3 + j];
                v = NNSi_G2dGetTextDirection(*(u32 *)(p + 0x28bcc));
                t.a = (u8)v;
                t.b = (u8)(v >> 8);
                NNSi_G2dTextCanvasDrawTaggedText(p + 0x28bc8, x, y, 1, tmp, HandleResourceChunk1A, 0, t);
                x += 0x10;
            }
        } else {
            DrawCenteredTaggedText(p + 0x28bc8, 0x68, *(s16 *)(p + 0x344a) - 0x34, 1,
                            (u32)GetMessageString(target_021a2760, 0x700a0), HandleResourceChunk1A, 0);
        }
        CopyTilesWithDefault(p + 0x28b88, 0x27, 0x6fc0);
        p[0x3218] = (p[0x3218] & ~1) | 1;
    } else {
        if (b == 0) {
            Transfer_Call0202178c(w);
            SetControlVisibility(p + 0x31ec, 0);
        }
        SetTransferSlotEnabled(p, 7, 0, 0);
        SetTransferSlotEnabled(p, 8, 0, 0);
        SetTransferSlotEnabled(p, 0xa, 0, 0);
        SetTransferSlotEnabled(p, 9, 0, 0);
        SetTransferSlotEnabled(p, 7, 0, 1);
        SetTransferSlotEnabled(p, 8, 0, 1);
        SetTransferSlotEnabled(p, 0xa, 0, 1);
        SetTransferSlotEnabled(p, 9, 0, 1);
    }
    SetControlVisibility(p + 0x9a6c, a);
    SetControlVisibility(p + 0xe324, a);
    ResetTransferWidgets10AtE3FC(p);
    ResetTransferWidgets5At9B44(p);
    if (a != 0) {
        s32 r4 = target_021a2b84;
        s32 r3 = target_021a2bc8;
        u8 *o;
        target_021a2b84 = -1;
        target_021a2bc8 = -1;
        if (r3 < 0)
            r3 = 0;
        o = p + 0xe3fc + r3 * 0x170;
        if (ResetTransferWidgetsAndRefresh(p, o, 1) != 0)
            RefreshTransferSlotActions(p);
        SetAnimationTotalDuration(o + 0xc8);
        if (b == 0 && r4 >= 0) {
            target_021a2b84 = -1;
            HideTransferPanelControls4(p);
            SelectTransferListWidget_021f7ecc(p, p + 0x9b44 + r4 * 0x170);
        }
    }
}
