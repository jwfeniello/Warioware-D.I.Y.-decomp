/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferSelectionDialog_021e5ddc ov005_021e5ddc_usa_Function
#define SetTransferSlotEnabled target_0220185c
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define StartTransferPromptAnimation target_02202800
#define gMessageBank target_021a2760
#define SetTransferPromptEnabled target_02201bec
#define GetMessageString target_0200c3cc
#define SetTransferDialogText target_021fc71c
#define SetTransferSelectionAnimation target_021fce78
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferSelectionPreview target_02201e48
#define SetTransferSelectionControlVisibility target_02201cac
/* NAMES END */
#pragma always_inline on
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

struct Pair { u32 w[2]; };

extern "C" u8 gMessageBank[];
extern "C" u8 target_02205fa0[];
extern "C" Pair gNoCallback;
extern "C" Pair target_02206000;

extern "C" void SetTransferPromptEnabled(u8 *p, s32 a, s32 b);
extern "C" void *GetMessageString(void *o, u32 id);
extern "C" void SetTransferDialogText(u8 *p, void *r, s32 b);
extern "C" void SetTransferSlotEnabled(u8 *p, s32 a, s32 b, s32 c);
extern "C" void SetTransferSelectionAnimation(u8 *p, s32 a, s32 b, s32 c);
extern "C" void target_021fcbf4(u8 *p, s32 a, s32 b, u32 c, s32 d);
extern "C" void SetControlVisibility(void *p, s32 a);
extern "C" void StartTransferPromptAnimation(u8 *p, Pair s);
extern "C" void ConfigureTransferPrompt(u8 *p, s32 a, s32 b, Pair s);
extern "C" void StartTransferPromptAction(u8 *p, Pair s);
extern "C" void ShowTransferModePanelLayout(u8 *p, s32 a);
extern "C" void SetTransferSelectionPreview(u8 *p, s32 a, s32 b, s32 c);
extern "C" void SetTransferSelectionControlVisibility(u8 *p, s32 a, s32 b);

#define U8(o) (*(u8 *)(p + (o)))
#define U32(o) (*(u32 *)(p + (o)))
#define GP(o) (*(Pair *)(target_02205fa0 + (o)))

extern "C" void ShowTransferSelectionDialog_021e5ddc(u8 *p, s32 a, s32 b, s32 c)
{
    if (c != 0)
        return;
    if (a != 0) {
        SetTransferPromptEnabled(p, 1, 0);
        SetTransferDialogText(p, GetMessageString(gMessageBank, U8(0x25aa) ? 0x7000d : 0x7000e), 0);
        SetTransferSlotEnabled(p, 2, 0, b);
        if (b != 0) {
            SetTransferSlotEnabled(p, 1, 1, b);
            SetTransferSlotEnabled(p, U8(0x25aa) ? 3 : 4, 1, b);
        }
        {
            *(Pair *)(p + 0x28d5c) = GP(0x78);
            Pair t = GP(0x70);
            s32 idx = U8(0x25aa) ? 3 : 4;
            ((Pair *)(p + 0x28d54))[idx] = t;
        }
        U32(0x25c8) = 0;
        SetTransferSelectionAnimation(p, U32(0x25c8), 0, 0);
        if (U8(0x25a9) == 0)
            target_021fcbf4(p, 0, U8(0x25aa), U32(0x25c8), -1);
        U8(0x25a9) = 0;
        U8(0x28d2c) = 1;
        U32(0x28d30) = 0;
        U8(0x264c) &= ~0x80;
        if (b != 0) {
            SetControlVisibility(p + 0x10474, 1);
            StartTransferPromptAnimation(p, gNoCallback);
        }
        ConfigureTransferPrompt(p, 1, 1, GP(0x68));
        StartTransferPromptAction(p, target_02206000);
    } else if (b == 0) {
        ShowTransferModePanelLayout(p, 3);
        SetControlVisibility(p + 0x191f4, 0);
        SetTransferSelectionPreview(p, 0, 1, 0);
        SetControlVisibility(p + 0x45b4, 0);
        SetControlVisibility(p + 0x10474, 0);
        SetTransferSelectionControlVisibility(p, 0, 1);
        SetTransferSlotEnabled(p, 3, 0, 1);
        SetTransferSlotEnabled(p, 4, 0, 1);
        StartTransferPromptAnimation(p, gNoCallback);
    }
}
