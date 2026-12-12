/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicrogameEditorFrame ov019_021e03a4_usa_Function
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define ReleaseImageBuffer target_01ff8364
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define AdvanceSequenceCounter target_02001c50
#define UpdateMicrogameInputAndSimulation target_01ffae8c
#define SetEntryAnimationIfChanged target_02011994
#define IsMicrogameEndDelayElapsed target_01ffd368
#define IsMicrogameTimeUp target_01ffd2b8
#define CloseEditorPreview target_021e40ac
#define IsEditorFeatureUnlocked target_022063dc
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define UpdatePreviewTimeDisplay target_021e9c3c
#define DrawNextMessageGlyph target_02039198
#define NNS_SndPlayerSetVolume target_0208c368
#define GetSpriteTileNumber target_0200aa84
#define DecrementCounter_02039d1c target_02039d1c
#define IncrementCounter target_02039d4c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct Iface;
typedef void (*IfaceFn)(Iface *self, u32 arg);
struct Iface {
    IfaceFn *vtbl;
};

extern "C" {
extern u8 target_0219f010[];
extern u8 gMessageBank[];
extern u8 target_021cad24[];
void AdvanceSequenceCounter(u8 *p, u32 v);
void ReleaseImageBuffer(u8 *p);
void UpdateMicrogameInputAndSimulation(u8 *p);
void SetControlVisibility(u8 *p, int v);
void SetEntryAnimationIfChanged(u8 *p, int a, int b);
int IsMicrogameEndDelayElapsed(u8 *p);
int IsMicrogameTimeUp(u8 *p);
void CloseEditorPreview(u8 *o, u8 *p);
int IsEditorFeatureUnlocked(u8 *o);
u32 GetMessageString(u8 *p, u32 id);
void SetPromptTextImmediate(u8 *o, u32 v);
void UpdatePreviewTimeDisplay(u8 *o);
void DrawNextMessageGlyph(u8 *o);
void NNS_SndPlayerSetVolume(u8 *p, s32 v);
int GetSpriteTileNumber(u8 *p);
void QueueCanvasToVramDmaCopy(u8 *p, int a, int b, int c, int d);
int DecrementCounter_02039d1c(u8 *o);
void IncrementCounter(u8 *o, int v);
}

struct VIface {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(u32 arg);
};

/* member of the virtual base: offset from vtable[-3] */
#define VBASE_FIELD(o) (*(u32 *)((o) + (*(s32 **)(o))[-3] + 0x1c))
#define B(off) (*(u8 *)(o + (off)))
#define W(off) (*(s32 *)(o + (off)))

extern "C" void UpdateMicrogameEditorFrame(u8 *o)
{
    AdvanceSequenceCounter(o + 0x2b730, VBASE_FIELD(o));
    ReleaseImageBuffer(o + 0x2870);
    ReleaseImageBuffer(o + 0x2848);

    if (B(0x2b9c1) == 0) {
        UpdateMicrogameInputAndSimulation(o + 0x2b99c);
        if (B(0x2b765) != 0) {
            if (B(0x2b9dc) != 0 || B(0x2b9dd) != 0) {
                SetControlVisibility(o + 0x6d28, 1);
                SetEntryAnimationIfChanged(o + 0x6d28, 0, B(0x2b9dd));
            } else {
                SetControlVisibility(o + 0x6d28, 0);
            }
        }
        if (IsMicrogameEndDelayElapsed(o + 0x2b99c) != 0) {
            B(0x2b764) = B(0x2b9dc);
            CloseEditorPreview(o, o + 0x56c0);
            if (IsEditorFeatureUnlocked(o) == 0)
                SetPromptTextImmediate(o, GetMessageString(gMessageBank, 0x150017));
        }
        UpdatePreviewTimeDisplay(o);
    }

    {
        ((VIface *)(o + 0x38))->f3(VBASE_FIELD(o));
    }
    DrawNextMessageGlyph(o);

    if (target_0219f010[0xd3] != 0) {
        W(0x2b760) -= 4;
        if (W(0x2b760) < 0)
            W(0x2b760) = 0;
    } else if ((u32)(W(0x2b730) - 0x3c) <= 1) {
        W(0x2b760) -= 4;
        if (W(0x2b760) < 0x3f)
            W(0x2b760) = 0x3f;
    } else if (IsMicrogameTimeUp(o + 0x2b99c) != 0 || B(0x2b9c1) != 0) {
        W(0x2b760) += 4;
        if (W(0x2b760) > 0x7f)
            W(0x2b760) = 0x7f;
    } else {
        W(0x2b760) -= 4;
        if (W(0x2b760) < 0)
            W(0x2b760) = 0;
    }
    NNS_SndPlayerSetVolume(o + 0x29e8, W(0x2b760));

    if (B(0x2b9c1) != 0) {
        int y = GetSpriteTileNumber(o + 0x19d70) << 7;
        int x = (int)((u32)((W(0x44) / 4096 / 4) << 28) >> 18);
        QueueCanvasToVramDmaCopy(o + 0x28c0, 0x18, x, y, 0x400);
        QueueCanvasToVramDmaCopy(o + 0x28c0, 0x18, x, y + 0x400, 0x400);
        QueueCanvasToVramDmaCopy(o + 0x28c0, 0x28, x, y, 0x400);
        QueueCanvasToVramDmaCopy(o + 0x28c0, 0x28, x, y + 0x400, 0x400);
    }

    if (DecrementCounter_02039d1c(o) != 0) {
        u32 *counter = (u32 *)(*(u8 **)(target_021cad24 + 0xb2c) + 0xea6c);
        if (counter[2] < 0x9e340)
            counter[2]++;
    }
    IncrementCounter(o, 0);
}
