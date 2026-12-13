/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gScreens target_020c94f4
#define SetTransferSlotEnabled target_0220185c
#define gMessageBank target_021a2760
#define SetTransferPromptEnabled target_02201bec
#define GetMessageString target_0200c3cc
#define SetTransferDialogText target_021fc71c
#define DisableAllTransferSlots target_0220193c
#define ShowTransferModePanelLayout target_021fa784
#define DC_FlushRange target_02093e28
#define InitMainExtPaletteAddress target_0209205c
#define GX_LoadOBJExtPltt target_020920a4
#define GX_EndLoadOBJExtPltt target_02092110
#define FlushCopyGraphicsTiles target_020086d8
#define DmaCopyGraphicsTiles_020084d0 target_020084d0
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawString target_0208b5ac
#define QueueCanvasToVram target_01ff87cc
#define SetTransferBrowserControlsVisibility target_021f46a4
#define HideTransferPanelControls4 target_02202574
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct Two { u8 a; u8 b; };

extern "C" u8 *target_021a2b90;
extern "C" u8 gMessageBank[];
extern "C" u8 target_02204fa0[];
extern "C" u8 gScreens[];

extern "C" void SetTransferPromptEnabled(u8 *p, s32 a, s32 b);
extern "C" void *GetMessageString(void *o, u32 id);
extern "C" void SetTransferDialogText(u8 *p, void *r, s32 b);
extern "C" void DisableAllTransferSlots(u8 *p);
extern "C" void SetTransferSlotEnabled(u8 *p, s32 a, s32 b, s32 c);
extern "C" void ShowTransferModePanelLayout(u8 *p, s32 a);
extern "C" void DC_FlushRange(void *p, u32 n);
extern "C" void InitMainExtPaletteAddress(void);
extern "C" void GX_LoadOBJExtPltt(void *p, u32 a, u32 n);
extern "C" void GX_EndLoadOBJExtPltt(void);
extern "C" void FlushCopyGraphicsTiles(s32 ch, void *src, u32 dst, u32 n);
extern "C" void DmaCopyGraphicsTiles_020084d0(s32 ch, u32 dst, u32 n);
extern "C" u32 NNSi_G2dGetTextDirection(u32 x);
extern "C" void NNSi_G2dTextCanvasDrawString(void *o, s32 x, s32 y, s32 d, void *s, void **out, Two c);
extern "C" void QueueCanvasToVram(void *p, s32 a, s32 b);
extern "C" void SetTransferBrowserControlsVisibility(u8 *p);
extern "C" void HideTransferPanelControls4(u8 *p);
extern "C" void SetControlVisibility(void *p, s32 a);

typedef void (*VFn)(void *, s32);

extern "C" void ov005_021f69a4_usa_Function(u8 *p, s32 a, s32 b, s32 c)
{
    s32 both;
    if (c != 0)
        return;
    both = 0;
    if (a != 0 && b != 0)
        both = 1;
    if (a != 0) {
        SetTransferPromptEnabled(p, 1, 1);
        SetTransferDialogText(p, GetMessageString(gMessageBank, 0x70023), 0);
        DisableAllTransferSlots(p);
        *(u32 *)(p + 0x28dcc) = *(u32 *)(target_02204fa0 + 0x568);
        *(u32 *)(p + 0x28dd0) = *(u32 *)(target_02204fa0 + 0x56c);
        SetTransferSlotEnabled(p, 0xf, 1, 0);
        SetTransferSlotEnabled(p, 0xf, 1, 1);
        ShowTransferModePanelLayout(p, 0x13);
    }
    if (both) {
        u8 *base = p + 0x39fb4;
        u8 *text = base + 0x1000;
        void *out;
        s32 i, col, row;
        for (i = 0; i < 6; i++)
            text[0x1f3 - i] = 0;
        DC_FlushRange(base, 0x11f4);
        InitMainExtPaletteAddress();
        GX_LoadOBJExtPltt(base + 0xe00, 0, 0x200);
        GX_EndLoadOBJExtPltt();
        for (i = 0; i < 8; i++) {
            u32 dst = (i << 9) + 0x13000;
            FlushCopyGraphicsTiles(0x18, base, dst, 0x1c0);
            DmaCopyGraphicsTiles_020084d0(0x18, dst + 0x1c0, 0x40);
            base += 0x1c0;
        }
        ((VFn *)(*(u8 **)(p + 0x28c14)))[1](p + 0x28c00, 0);
        out = 0;
        col = 0x5c;
        row = 0x23;
        for (i = 0; i < 9 && text != 0; i++) {
            u32 r;
            Two t;
            if (i == 3)
                col = 0x20;
            r = NNSi_G2dGetTextDirection(*(u32 *)(p + 0x28c1c));
            t.a = (u8)r;
            t.b = (u8)(r >> 8);
            NNSi_G2dTextCanvasDrawString(p + 0x28c18, col, row, 1, text, &out, t);
            text = (u8 *)out;
            row += 0xb;
        }
        QueueCanvasToVram(p + 0x28bd8, 0x16, 0x20);
        {
            u16 h = *(u16 *)(p + 0x18628);
            u32 v = (*(s32 *)(target_021a2b90 + 0xf88) + 1) * 5 + 0x1c5;
            *(u16 *)(p + 0x18628) = (h & 0xfc00) | (v & 0x3ff);
        }
        *(s32 *)(gScreens + 0xc8) = -0x20;
        *(s32 *)(gScreens + 0xd0) = 0;
    }
    if (a != 0) {
        SetTransferBrowserControlsVisibility(p);
        HideTransferPanelControls4(p);
        SetControlVisibility(p + 0x1827c, 1);
    }
}
