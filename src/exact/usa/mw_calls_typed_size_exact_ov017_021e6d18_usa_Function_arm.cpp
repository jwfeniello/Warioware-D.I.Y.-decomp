/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyGraphicsEditorToolMode ov017_021e6d18_usa_Function
#define GetEntryAt target_0201168c
#define StartScreenFadeOnce target_02005f30
#define GetMessageString target_0200c3cc
#define SetGraphicsEditorPalette target_02039534
#define ApplyGraphicsSelection target_021f1dd4
#define LoadImageResourceToSprite target_021f293c
#define SelectNodeEntry target_02011cc8
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationActive target_0200ee2c
#define gMessageBank target_021a2760
#define UpdateWidgetMotionAnimation target_02037d88
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define ShowGraphicsModeControls_Tool33b8 target_021ef78c
#define ShowGraphicsStampModeControls target_021ef840
#define ShowGraphicsModeControls_Tool36a0 target_021ef9c8
#define HideGraphicsEditorPanels target_021efaf0
#define ShowGraphicsModeControls_NoCursor target_021efb6c
#define RefreshGraphicsSelectionView target_021ef75c
#define IsSceneEnabled target_02039dbc
#define ResetMenuSoundState target_02005f8c
#define SetPromptTextFromTable target_02037cb4
#define LoadResourceAtOffset target_02037c4c
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define LoadTwoResources target_0200136c
#define UpdateToggleButtonFrame1DE18 target_021f42e8
#define UpdateToggleButtonFrame1DE2C target_021f429c
#define LoadStampSheetAndRenderIcons target_021f2358
#define RenderTextStampGlyphs target_021f266c
#define ReleaseImageBuffer target_01ff8364
#define LoadCanvasCharFile target_01ff863c
#define BuildRotatedStampImage target_021f0180
#define InitCanvasTextCursor target_021f12a8
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
int GetEntryAt(u8 *a, int b);
void UpdateWidgetMotionAnimation(u8 *a, int b, int c, int d, int e, int f);
void SetEntryAnimation(u8 *a, int b, int c);
void PlaySoundEffect(u8 *a, int b);
void ShowGraphicsModeControls_Tool33b8(u8 *o);
void ShowGraphicsStampModeControls(u8 *o);
void ShowGraphicsModeControls_Tool36a0(u8 *o);
void HideGraphicsEditorPanels(u8 *o);
void ShowGraphicsModeControls_NoCursor(u8 *o);
void RefreshGraphicsSelectionView(u8 *o);
int IsSceneEnabled(void);
void ResetMenuSoundState(u8 *a, int b);
void StartScreenFadeOnce(u8 *a, int b);
int GetMessageString(u8 *a, int b);
void SetGraphicsEditorPalette(u8 *o, int v);
void SetPromptTextFromTable(u8 *o, int a, int b);
void LoadResourceAtOffset(u8 *o, int a, int b);
void ApplyGraphicsSelection(u8 *o);
void FinishGraphicsToolStep_021f4ea4(u8 *o);
void LoadTwoResources(u8 *a);
void LoadImageResourceToSprite(u8 *o, u8 *p);
void UpdateToggleButtonFrame1DE18(u8 *o);
void UpdateToggleButtonFrame1DE2C(u8 *o);
void LoadStampSheetAndRenderIcons(u8 *o);
void RenderTextStampGlyphs(u8 *o);
void ReleaseImageBuffer(u8 *a);
void LoadCanvasCharFile(u8 *a, u32 b, int c, int d);
void SelectNodeEntry(u8 *a, int b);
void SetSpriteAnimationIndex(u8 *a, int b);
void SetAnimationActive(u8 *a, int b);
void BuildRotatedStampImage(u8 *o, int b);
void target_021f0d50(u8 *o, int b);
void InitCanvasTextCursor(u8 *o);
void target_021efc38(u8 *o, int b);
void ResetEditorIdleTimer(u8 *o);

extern u8 target_022007e8[];
extern u8 target_020ca010[];
extern s32 target_021a2c94;
extern u8 gMessageBank[];
extern u8 target_022052c4[];
extern u8 target_021ffa28[];
extern u8 target_021ffb28[];
extern u8 target_021ffc28[];
extern u8 target_021ffd28[];
extern u8 target_022054dc[];
extern u8 target_022054ec[];
extern u8 target_02202c6c[];
}

#define O8(off) (*(u8 *)(o + (off)))
#define S16(off) (*(s16 *)(o + (off)))
#define O32(off) (*(s32 *)(o + (off)))
#define MODE S16(0x2c62)
#pragma always_inline on
static inline int IsG(void)
{
    return target_021a2c94 == 2 || target_021a2c94 == 5;
}
#pragma always_inline off
#define IS_G IsG()
#define LAYOUT(a, b) ((s16)(O32(a) == O32(b) ? S16(b - 4) : -1))

extern "C" void ApplyGraphicsEditorToolMode(u8 *o)
{
    int r4, sel, m;
    u8 *e;

    r4 = GetEntryAt(o + 0x2b8c, MODE);
    e = target_022007e8 + (MODE << 6);
    UpdateWidgetMotionAnimation(o + 0x1c660, *(s16 *)(e + 8), *(s16 *)(e + 2), (s16)(*(s16 *)(e + 4) + 0xc0), 0xf, 0xac);
    SetEntryAnimation(o + 0x9208, 0, 0);
    PlaySoundEffect(o + 0x2b64, 5);

    switch (MODE) {
    case 8:
        HideGraphicsEditorPanels(o);
        r4 = GetEntryAt(o + 0x5950, S16(0x5a26));
        break;
    case 5:
        ShowGraphicsModeControls_Tool33b8(o);
        r4 = GetEntryAt(o + 0x3afc, S16(0x3bd2));
        break;
    case 6:
        ShowGraphicsStampModeControls(o);
        r4 = GetEntryAt(o + 0x48f8, S16(0x49ce));
        break;
    case 7:
        ShowGraphicsModeControls_Tool36a0(o);
        r4 = GetEntryAt(o + 0x5124, S16(0x51fa));
        break;
    case 9:
        ShowGraphicsModeControls_NoCursor(o);
        r4 = GetEntryAt(o + 0x5d20, S16(0x5df6));
        break;
    default:
        RefreshGraphicsSelectionView(o);
        break;
    }

    m = MODE;
    if (((s16)m == 5 || (s16)m == 6 || (s16)m == 7) && IsSceneEnabled() && O8(0x1cd9c) == 0) {
        ResetMenuSoundState(target_020ca010, 0x10);
        if (O8(0x1cdc4) == 0)
            StartScreenFadeOnce(target_020ca010, 0x165);
        else
            StartScreenFadeOnce(target_020ca010, 0x14b);
    }

    m = MODE;
    sel = 0;
    switch (m) {
    case 4:
        if (IS_G)
            sel = 1;
        break;
    case 9: {
        if (O8(0x1cd9c) == 0 && IS_G && S16(0x5df6) == 4)
            sel = 1;
        if (O8(0x1cd9c) != 0 && IS_G && S16(0x5df6) == 4)
            sel = 2;
        break;
    }
    }

    if (m == 6) {
        if (IS_G)
            SetGraphicsEditorPalette(o, GetMessageString(gMessageBank, S16(0x49ce) + 0xf0089));
        else
            SetGraphicsEditorPalette(o, GetMessageString(gMessageBank, S16(0x49ce) + 0xf0074));
    } else if (O32(0x1cd94) != 5) {
        SetPromptTextFromTable(o, r4, sel);
    } else {
        LoadResourceAtOffset(o, r4, sel);
    }

    ApplyGraphicsSelection(o);
    ApplyGraphicsSelection(o);
    FinishGraphicsToolStep_021f4ea4(o);
    O32(0x1cd94) = 0;
    LoadTwoResources(target_022052c4);

    switch (MODE) {
    case 0:
        *(u8 **)(o + 0x1de48) = target_021ffa28;
        break;
    case 1:
        *(u8 **)(o + 0x1de48) = target_021ffb28;
        break;
    case 2:
        *(u8 **)(o + 0x1de48) = target_021ffc28;
        break;
    case 3:
        *(u8 **)(o + 0x1de48) = target_021ffd28;
        break;
    case 5:
        switch (S16(0x3bd2)) {
        case 0: case 3: case 6:
            *(u8 **)(o + 0x1de48) = target_021ffa28;
            break;
        case 1: case 4: case 7:
            *(u8 **)(o + 0x1de48) = target_021ffb28;
            break;
        case 2:
            *(u8 **)(o + 0x1de48) = target_021ffc28;
            break;
        }
        break;
    case 6:
        *(u8 **)(o + 0x1de48) = 0;
        LoadImageResourceToSprite(o, target_022054dc);
        UpdateToggleButtonFrame1DE18(o);
        LoadStampSheetAndRenderIcons(o);
        ReleaseImageBuffer(o + 0x2614);
        {
            int k = S16(0x49ce);
            LoadCanvasCharFile(o + 0x2614, ((u32 *)(target_02202c6c + IS_G * 0x14))[k], 0, 1);
        }
        SelectNodeEntry(o + 0x7bfc, LAYOUT(0x1de10, 0x1de0c));
        SetSpriteAnimationIndex(o + 0xae20, 0xf1);
        SetAnimationActive(o + 0xde78, 0);
        break;
    case 7:
        LoadImageResourceToSprite(o, target_022054ec);
        UpdateToggleButtonFrame1DE2C(o);
        RenderTextStampGlyphs(o);
        SelectNodeEntry(o + 0x7bfc, LAYOUT(0x1de28, 0x1de24));
        SetSpriteAnimationIndex(o + 0xae20, 0xf2);
        SetAnimationActive(o + 0xde78, 0);
        break;
    }

    switch (MODE) {
    case 6:
        BuildRotatedStampImage(o, 0x38);
        break;
    case 7:
        target_021f0d50(o, 0x38);
        break;
    case 9:
        InitCanvasTextCursor(o);
        break;
    default:
        target_021efc38(o, 0x38);
        break;
    }

    m = MODE;
    switch (m) {
    case 0: case 1: case 2: case 3: case 4: case 8: case 9:
        *(u16 *)(o + 0x1cd98) = (u16)m;
        break;
    }
    ResetEditorIdleTimer(o);
}
