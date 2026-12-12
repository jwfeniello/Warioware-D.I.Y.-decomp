/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferPromptDialog_021e5630 ov005_021e5630_usa_Function
#define SetTransferSlotEnabled target_0220185c
#define SetControlVisibility target_0200ea20
#define ShowTransferModePanelLayout target_021fa784
#define ConfigureTransferSceneLayers target_021fa5b0
#define DrawSceneText_02201974 target_02201974
#define UpdateTransferChoiceWidgets target_02201a5c
#define SetTransferToggleState target_021e5cbc
#define SetTransferPromptEnabled target_02201bec
#define GetMessageString target_0200c3cc
#define SetTransferDialogText target_021fc71c
#define DrawSceneText_021fc840 target_021fc840
#define SetTransferSelectionPreview target_02201e48
#define CopyTilesWithDefault target_01ff87cc
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define CloseTransferDialog target_021ff514
#define SetThreeControlsVisibility target_021fb894
/* NAMES END */
#pragma always_inline on
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

struct Pair { u32 a; u32 b; };

extern "C" u8 target_021a2760[];
extern "C" u8 target_021a2d5f[];
struct P2 { u32 v[2]; };
struct G5fa0 { u8 pad[0xc8]; P2 c8, d0; };
extern "C" G5fa0 target_02205fa0;
extern "C" u8 target_022082b0[];
extern "C" u8 target_02204fa0[];
extern "C" Pair target_02206058;

extern "C" void SetTransferPromptEnabled(u8 *p, s32 a, s32 b);
extern "C" void *GetMessageString(void *o, u32 id);
extern "C" void SetTransferDialogText(u8 *p, void *r, s32 b);
extern "C" void SetTransferSlotEnabled(u8 *p, s32 a, s32 b, s32 c);
extern "C" void ShowTransferModePanelLayout(u8 *p, s32 a);
extern "C" void DrawSceneText_021fc840(u8 *p, void *a);
extern "C" void ConfigureTransferSceneLayers(u8 *p, s32 a);
extern "C" void SetTransferSelectionPreview(u8 *p, s32 a, s32 b, s32 c);
extern "C" void DrawSceneText_02201974(u8 *p, void *s, s32 x, s32 y, s32 e, s32 f);
extern "C" void CopyTilesWithDefault(void *p, s32 a, s32 b);
extern "C" void ConfigureTransferPrompt(u8 *p, s32 a, s32 b, Pair s);
extern "C" void StartTransferPromptAction(u8 *p, Pair s);
extern "C" void CloseTransferDialog(u8 *p, s32 a);
extern "C" void SetThreeControlsVisibility(u8 *p, s32 a);
extern "C" void SetControlVisibility(void *p, s32 a);
extern "C" void UpdateTransferChoiceWidgets(u8 *p, void *o, s32 a, s32 b);
extern "C" void SetTransferToggleState(u8 *p, void *o, s32 a);

#define U8(o) (*(u8 *)(p + (o)))
#define U32(o) (*(u32 *)(p + (o)))
#define S16(o) (*(s16 *)(p + (o)))
#define G32(g, o) (*(u32 *)((g) + (o)))

typedef void (*VFn)(void *);
struct Obj1 { u8 a[0x170]; };
struct Big { u8 pad[0x10194]; Obj1 objs[2]; };
struct Obj2 { u8 a[0x170]; u8 b[0x170]; };
typedef void (*VFn2)(void *, s32);

extern "C" void ShowTransferPromptDialog_021e5630(u8 *p, s32 a, s32 b, s32 c)
{
    if (c != 0)
        return;
    if (a != 0) {
        SetTransferPromptEnabled(p, 1, 0);
        SetTransferDialogText(p, GetMessageString(target_021a2760, 0x70011), 0);
        *(P2 *)(p + 0x28d5c) = target_02205fa0.d0;
        SetTransferSlotEnabled(p, 1, 1, 0);
        *(P2 *)(p + 0x28d64) = target_02205fa0.c8;
        SetTransferSlotEnabled(p, 2, 1, 0);
        SetTransferSlotEnabled(p, 1, 1, 1);
        SetTransferSlotEnabled(p, 2, 1, 1);
        U8(0x25a8) = 1;
        U8(0x2551) = 1;
        U8(0x264c) &= ~0x80;
        ShowTransferModePanelLayout(p, 0xb);
        DrawSceneText_021fc840(p, target_022082b0);
        U8(0x28d2c) = 1;
        U32(0x28d30) = 0;
        if (b != 0) {
            ConfigureTransferSceneLayers(p, 1);
            SetTransferSelectionPreview(p, 0, 1, 0);
            U8(0x25ad) = 0;
            U8(0x25ae) = 0;
            U8(0x25af) = 0;
        }
        U8(0x25a9) = 0;
        ((VFn2 *)(*(u8 **)(p + 0x28c14)))[1](p + 0x28c00, 0);
        DrawSceneText_02201974(p, target_021a2d5f, S16(0x101a8) - 0x1e, S16(0x101aa) - 8, 8, 1);
        DrawSceneText_02201974(p, *(void **)(p + 0x39fb0), S16(0x10318) - 0x1b, S16(0x1031a) - 8, 8, 1);
        CopyTilesWithDefault(p + 0x28bd8, 0x16, 0x20);
        ConfigureTransferPrompt(p, 1, 1, *(Pair *)(target_02204fa0 + 0x728));
        StartTransferPromptAction(p, target_02206058);
    } else {
        U8(0x25a8) = 0;
        if (b == 0) {
            ShowTransferModePanelLayout(p, 3);
            ConfigureTransferSceneLayers(p, 1);
            CloseTransferDialog(p, 0);
        }
    }
    SetThreeControlsVisibility(p, (a == 0 && b == 0) ? 1 : 0);
    if (a != 0)
        SetControlVisibility(p + 0x6cc4, 1);
    SetControlVisibility(p + 0x10194, a);
    SetControlVisibility((u8 *)&((Obj1 *)(p + 0x10194))[1], a);
    UpdateTransferChoiceWidgets(p, p + 0x10194, 0, 1);
    UpdateTransferChoiceWidgets(p, (u8 *)&((Obj1 *)(p + 0x10194))[1], 0, 1);
    if (a != 0) {
        if (b != 0)
            U8(0x25aa) = 1;
        if (U8(0x25aa) != 0) {
            U8(0x25aa) = 0;
            SetTransferToggleState(p, p + 0x10194, 1);
        } else {
            U8(0x25aa) = 1;
            SetTransferToggleState(p, (u8 *)&((Obj1 *)(p + 0x10194))[1], 0);
        }
    }
}
