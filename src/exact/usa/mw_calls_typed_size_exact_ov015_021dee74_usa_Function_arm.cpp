/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCategorySceneDisplay ov015_021dee74_usa_Function
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadBgPaletteSlot target_020085c0
#define FillTilemapRange target_02008e20
#define AttachSpriteWidgetToVector target_020114b0
#define LoadScreenTilemap target_02009380
#define SetControlVisibility target_0200ea20
#define LoadSceneResourceDefault target_02007a58
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadTwoResources target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadMessageBank target_0200c2e0
#define GetMessageString target_0200c3cc
#define DrawRuleBackgroundPreview target_021e1088
#define GetRuleFrameSizeCategory target_021e19c0
#define InitEntryDetailPanel target_021e3adc
#define LoadCanvasCharFileWithFormat target_01ff8540
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define StartScreenFadeOnce target_02005f30
#define CheckFileExistsWhenIdle target_0200604c
#define SetSceneLayerParams target_02008ddc
#define ResetBackgroundLayers target_02009b20
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define SetupScrollerNoOffset target_0200f388
#define StartSlideInFromLeft target_0200f3b4
#define SetSpriteAnimParams target_020118bc
#define SelectNodeEntry target_02011cc8
#define SetWidgetHandler target_02011dbc
#define AttachSpriteWidgetWithCallbacks target_02011ddc
#define ShowControlWithParams target_02012198
#define InitPreviewDescriptor target_02016854
#define LoadSaveRecordToBuffer target_0202be60
#define InitializeScenePromptControls target_02035678
#define DrawSpriteText_020375f0 target_020375f0
#define InitSceneMessageWindow target_02038de4
#define InitSceneScriptSpriteControl target_02046ca8
#define CheckScriptSceneReady target_02046d6c
#define ReleasePreviewSceneResources target_021dfa90
#define DrawSceneEditTextLabels_021e0d18 target_021e0d18
#define RefreshRuleFrameIcons target_021e13f8
#define UpdateRuleFrameControlVisibility target_021e1954
#define FocusSelectedMenuSlot target_021e3584
#define RefreshScenePaletteWidgets target_021e3684
#define SizeRecordListScrollThumb target_021e3b00
#define StartMenuCursorTransition target_021e3b28
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord CB;
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
s32 LoadCanvasCharFileWithFormat(...);
s32 LoadTwoResources(...);
s32 DestructSceneBase(...);
s32 ApplyDisplaySettings(...);
s32 StartScreenFadeOnce(...);
s32 CheckFileExistsWhenIdle(...);
s32 LoadSceneResourceDefault(...);
s32 GetSpriteShapeSizeIndex(...);
s32 LoadBgPaletteSlot(...);
s32 LoadCharacterGraphicsFile(...);
s32 SetSceneLayerParams(...);
s32 FillTilemapRange(...);
s32 LoadScreenTilemap(...);
s32 ResetBackgroundLayers(...);
s32 SetSpriteAnimationIndex(...);
s32 LoadSceneCharResource(...);
s32 LoadAndRegisterPaletteFile(...);
s32 LoadAndRegisterTextureFile(...);
s32 LoadMessageBank(...);
s32 GetMessageString(...);
s32 EnableButtonAndRefresh(...);
s32 CloseControlIfOpen(...);
s32 SetControlVisibility(...);
s32 SetAnimationActive(...);
s32 SetupScrollerNoOffset(u8 *, s32, s32, u8 *, CB);
s32 StartSlideInFromLeft(u8 *, s32, s32, u8 *, CB);
s32 AttachChildToVector_02010eb0(...);
s32 AttachSpriteWidgetToVector(...);
s32 SetSpriteAnimParams(...);
s32 SelectNodeEntry(...);
s32 SetWidgetHandler(...);
s32 AttachSpriteWidgetWithCallbacks(...);
s32 ShowControlWithParams(...);
s32 InitPreviewDescriptor(...);
s32 LoadSaveRecordToBuffer(...);
s32 InitializeScenePromptControls(...);
s32 DrawSpriteText_020375f0(...);
s32 InitSceneMessageWindow(...);
s32 InitSceneScriptSpriteControl(...);
s32 CheckScriptSceneReady(...);
s32 ReleasePreviewSceneResources(...);
s32 DrawSceneEditTextLabels_021e0d18(...);
s32 DrawRuleBackgroundPreview(...);
s32 RefreshRuleFrameIcons(...);
s32 UpdateRuleFrameControlVisibility(...);
s32 GetRuleFrameSizeCategory(...);

extern u32 target_020bfc00[];
extern s32 target_020c0b68;
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern s32 target_021a2c30;
extern u8 target_021a2d24[];
extern u32 target_021cb86c;
extern u8 target_021e1c0c[];
extern u8 target_021e1c8c[];
extern u8 target_021e1d0c[];
extern u8 target_021e1d8c[];
extern u8 target_021e2dcc[];
extern u8 target_021e3040[];
extern u32 target_021e3138[];
extern u8 target_021e3204[];
extern u8 FocusSelectedMenuSlot[];
extern u8 RefreshScenePaletteWidgets[];
extern u8 target_021e3ac4[];
extern u8 target_021e3ad0[];
extern u8 InitEntryDetailPanel[];
extern u8 target_021e3ae8[];
extern u8 target_021e3af4[];
extern u8 SizeRecordListScrollThumb[];
extern u8 target_021e3b0c[];
extern u8 target_021e3b1c[];
extern u8 StartMenuCursorTransition[];
extern u8 target_021e3b34[];
extern u8 target_021e3b40[];
extern u8 target_021e3b54[];
extern u8 target_021e3b68[];
extern u8 target_021e3b7c[];
}

#define W(o) (*(u32 *)(p + (o)))
#define H(o) (*(u16 *)(p + (o)))
#define S(o) (*(s16 *)(p + (o)))
#define B(o) (*(u8 *)(p + (o)))
struct SceneHead { u8 head[0x38]; };
struct SceneNode { u8 node[4]; };
struct SceneObject : SceneHead, SceneNode {};
#define BASE ((u8 *)static_cast<SceneNode *>((SceneObject *)(p)))

struct BF { u16 lo : 10; u16 v : 2; u16 hi : 4; };
struct Sub100 { u8 pad[0x64]; BF bf; };
struct Ent174 { u8 pad[0x100]; Sub100 sub; u8 pad2[0x174 - 0x100 - 0x66]; };
struct WBits { u8 a : 3; u8 b3 : 1; u8 c : 4; };
struct Big { u8 pad[0x13f10]; s16 x; s16 y; u8 pad2[8]; WBits bits; };
struct Wid170 { u8 pad[0x14]; s16 x; s16 y; u8 pad2[0x170 - 0x18]; };
struct WidB { u8 pad[0x14]; s16 x; s16 y; u8 pad2[8]; WBits bits; u8 pad3[0x170 - 0x21]; };
struct Scene15 { u8 pad[0x13efc]; WidB w[0x11]; };
typedef void (SceneObject::*Action)();
typedef void (SceneNode::*Callback)();
extern "C" void InitCategorySceneDisplay(u8 *p) {
    u8 *g;
    s32 r;
    u8 flag;

    ReleasePreviewSceneResources(p);
    InitializeScenePromptControls(p);
    { u32 *cb = (u32 *)((u8 *)&target_021cb86c + 0); W(0x21aa0) = *cb;
    LoadSaveRecordToBuffer(target_021a2d24, p + 0x24c8, 0, 7, *cb); }
    LoadMessageBank(target_021a2760, 0x34);
    LoadMessageBank(target_021a2760, 0x35);
    g = target_020c94f4;
    DestructSceneBase(g);
    *(u32 *)(g + 0x130) = 0;
    *(u32 *)(g + 0x188) = 7;
    *(u32 *)(g + 0x14c) = 1;
    *(u32 *)(g + 0x158) = 4;
    *(u32 *)(g + 0x190) = 1;
    *(u32 *)(g + 0x18c) = 2;
    *(u32 *)(g + 0x10) = 0x17;
    *(u32 *)(g + 0x138) = 0x1b;
    ApplyDisplaySettings(g);
    LoadTwoResources(target_021e3ac4);
    LoadSceneResourceDefault(target_021a0a6c + 0xc * GetSpriteShapeSizeIndex(0x14), target_021e3ad0, 0);
    LoadSceneResourceDefault(target_021a0a6c + 0xc * GetSpriteShapeSizeIndex(0x24), target_021e3ad0, 0);
    LoadSceneResourceDefault(target_021a0a6c + 0xc * GetSpriteShapeSizeIndex(0x18), InitEntryDetailPanel, 0);
    LoadSceneResourceDefault(target_021a0a6c + 0xc * GetSpriteShapeSizeIndex(0x28), InitEntryDetailPanel, 0);
    LoadCharacterGraphicsFile(0x14, target_021e3ae8, 0, 1);
    LoadCharacterGraphicsFile(0x24, target_021e3ae8, 0, 1);
    LoadSceneCharResource(0x10, target_021e3af4, 0, 1);
    LoadSceneCharResource(0x20, target_021e3af4, 0, 1);
    ResetBackgroundLayers(target_021a0ad0);
    SetSceneLayerParams(target_021a0b34, 3, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x24] = 1;
    target_021a0ad0[0x38] = 1;
    target_021a0ad0[0x4c] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x88] = 1;
    target_021a0ad0[0x9c] = 1;
    FillTilemapRange(target_021a0ae4, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(target_021a0b34, 0);
    FillTilemapRange(target_021a0b48, 0);
    FillTilemapRange(target_021a0b5c, 0);
    LoadScreenTilemap(target_021a0ad0, SizeRecordListScrollThumb, 0, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x60] = 1;
    {
    u32 *tbl = target_021e3138;
    u8 *base = p + 0x12570;
    for (s32 i = 0; i < 2; i++) {
        LoadScreenTilemap(base + i * 0x14, tbl[i], 0, 0);
    }
    }
    LoadScreenTilemap(p + 0x12598, target_021e3b0c, 0, 0);
    W(0x124c8) = LoadAndRegisterPaletteFile(p + 0x124d0, target_021e3b1c, 0);
    W(0x124cc) = LoadAndRegisterTextureFile(p + 0x124d4, StartMenuCursorTransition, 0);
    LoadTwoResources(target_021e3b34);
    LoadCanvasCharFileWithFormat(p + 0x124d8, target_021e3b40, 0, 0);
    LoadScreenTilemap(p + 0x12534, target_021e3b54, 0, 0);
    LoadScreenTilemap(p + 0x12548, target_021e3b68, 0, 0);
    LoadScreenTilemap(p + 0x1255c, target_021e3b7c, 0, 0);
    LoadBgPaletteSlot(0x14, 0);
    LoadBgPaletteSlot(0x15, 0);
    LoadBgPaletteSlot(0x16, 0);
    LoadBgPaletteSlot(0x17, 0);
    LoadBgPaletteSlot(0x24, 0);
    LoadBgPaletteSlot(0x25, 0);
    LoadBgPaletteSlot(0x26, 0);
    LoadBgPaletteSlot(0x27, 0);
    LoadBgPaletteSlot(0x27, 1);

    AttachSpriteWidgetWithCallbacks(p + 0x125b4, p + 0x1269c, target_021e1c0c, 2, BASE, W(0x124d0), W(0x124d4), 0);
    AttachSpriteWidgetToVector(p + 0x12984, p + 0x12a5c, FocusSelectedMenuSlot, 4, BASE, W(0x124d0), W(0x124d4), 0);
    AttachSpriteWidgetToVector(p + 0x1301c, p + 0x130f4, target_021e2dcc, 4, BASE, W(0x124d0), W(0x124d4), 0);
    AttachSpriteWidgetToVector(p + 0x136b4, p + 0x1378c, target_021e1c8c, 2, BASE, W(0x124d0), W(0x124d4), 0);
    AttachSpriteWidgetToVector(p + 0x13a6c, p + 0x13b44, target_021e1d0c, 2, BASE, W(0x124d0), W(0x124d4), 0);
    AttachSpriteWidgetToVector(p + 0x13e24, p + 0x13efc, RefreshScenePaletteWidgets, 0x11, BASE, W(0x124d0), W(0x124d4), 0);
    AttachSpriteWidgetToVector(p + 0x1576c, p + 0x15844, target_021e1d8c, 2, BASE, W(0x124d0), W(0x124d4), 0);
    AttachSpriteWidgetToVector(p + 0x15b24, p + 0x15bfc, target_021e3204, 2, BASE, W(0x124d0), W(0x124d4), 0);
    SetWidgetHandler(p + 0x125b4, BASE, static_cast<Callback>(((Action *)target_021e3040)[5]));
    AttachChildToVector_02010eb0(p + 0x38, p + 0x125b4);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x12984);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x1301c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x13a6c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x136b4);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x13e24);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x1576c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x15b24);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x15edc);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x16454);
    AttachChildToVector_02010eb0(p + 0x38, p + 0xc84);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x19c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x1606c);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x16148);
    InitSceneScriptSpriteControl(p + 0x16148, W(0x124d0), W(0x124d4), 0, 0x22);
    W(0x161a0) = (u32)BASE;
    W(0x16260) = (u32)(p + 0x1606c);
    W(0x16264) = (u32)(p + 0xedc);
    W(0x1625c) = (u32)(p + 0x19c);
    W(0x16258) = (u32)(p + 0x12548);
    H(0x16220) = 0x200;
    *(Callback *)(p + 0x16428) = static_cast<Callback>(((Action *)target_021e3040)[27]);
    *(Callback *)(p + 0x16430) = static_cast<Callback>(((Action *)target_021e3040)[9]);
    CheckScriptSceneReady(p + 0x16148);
    InitSceneMessageWindow(p, GetMessageString(target_021a2760, 0x350000));
    B(0x2334) = 1;
    W(0x164ac) = (u32)BASE;
    SetControlVisibility(p + 0x16454, 0);
    SelectNodeEntry(p + 0x125b4, (s16)target_021a2c30);
    for (s32 i = 0; i < 2; i++) {
        flag = (i != target_021a2c30) ? 1 : 0;
        ((Ent174 *)(p + 0x1269c))[i].sub.bf.v = flag;
    }
    SetSpriteAnimParams(p + 0x15edc, W(0x124d0), W(0x124d4), 0);
    H(0x15ef0) = 0x80;
    H(0x15ef2) = 0x6c;
    W(0x15f34) = (u32)BASE;
    SetControlVisibility(p + 0x15edc, 0);
    SetupScrollerNoOffset(p + 0x13a6c, 0x48, 8, BASE, *(CB *)target_020bfc00);
    CloseControlIfOpen(p + 0x13a6c);
    SetAnimationActive(p + 0x13a6c, 1);
    StartSlideInFromLeft(p + 0x133d4, 0x48, 8, BASE, *(CB *)target_020bfc00);
    W(0x160c4) = (u32)BASE;
    B(0x1608d) = (B(0x1608d) & ~1) | 1;
    ShowControlWithParams(p + 0x1606c, 1, 0x10, 1, 1);
    *(CB *)(p + 0x16120) = *(CB *)target_020bfc00;
    InitPreviewDescriptor(p + 0x12528, p + 0x12500, 0x27, 2);
    W(0x12528) = (u32)(p + 0x12500);
    DrawSceneEditTextLabels_021e0d18(p);
    SetControlVisibility(p + 0x13e24, 1);
    SetControlVisibility(p + 0x1576c, 0);
    SetControlVisibility(p + 0x15b24, 1);
    RefreshRuleFrameIcons(p);
    if (target_020c0b68 == -1) {
        for (s32 i = 0; i < 5; i++) {
            if (((Scene15 *)p)->w[i + 1].bits.b3) {
                r = GetRuleFrameSizeCategory(p, i);
                SetSpriteAnimationIndex(p + 0x156c4, (s16)(r + 0x45));
                {
                    s16 y = ((Scene15 *)p)->w[i + 1].y;
                    s16 x = ((Scene15 *)p)->w[i + 1].x;
                    H(0x15610) = x;
                    H(0x15612) = y;
                }
                target_020c0b68 = i;
                DrawRuleBackgroundPreview(p);
                break;
            }
        }
    } else {
        r = GetRuleFrameSizeCategory(p, target_020c0b68);
        SetSpriteAnimationIndex(p + 0x156c4, (s16)(r + 0x45));
        {
            Wid170 *w = &((Wid170 *)(p + 0x13efc))[target_020c0b68 + 1];
            s16 y = w->y;
            s16 x = w->x;
            H(0x15610) = x;
            H(0x15612) = y;
        }
        DrawRuleBackgroundPreview(p);
    }
    r = GetMessageString(target_021a2760, target_020c0b68 + (W(0x21aa0) * 5 + 6 + 0x340000));
    DrawSpriteText_020375f0(p + 0x13cb4, r);
    UpdateRuleFrameControlVisibility(p);
    EnableButtonAndRefresh(p + 0x13a6c);
    CheckFileExistsWhenIdle(target_020ca010, 0x10);
    StartScreenFadeOnce(target_020ca010, 0x155);
}




