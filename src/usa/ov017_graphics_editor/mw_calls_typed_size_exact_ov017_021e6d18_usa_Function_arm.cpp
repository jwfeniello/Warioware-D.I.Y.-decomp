/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyGraphicsEditorToolMode ov017_021e6d18_usa_Function
#define GetDisplayChild target_0201168c
#define PlayMusicOnce target_02005f30
#define gSound target_020ca010
#define GetMessageString target_0200c3cc
#define SetDefaultMessageBarText target_02039534
#define ApplyGraphicsSelection target_021f1dd4
#define LoadImageResourceToSprite target_021f293c
#define SelectRadioButton target_02011cc8
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMotionReverse target_0200ee2c
#define gGraphicsEditTarget target_021a2c94
#define gMessageBank target_021a2760
#define StartWidgetMotionPath target_02037d88
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define ShowGraphicsShapeModeControls target_021ef78c
#define ShowGraphicsStampModeControls target_021ef840
#define ShowGraphicsTextModeControls target_021ef9c8
#define HideGraphicsEditorPanels target_021efaf0
#define ShowGraphicsModeControls_NoCursor target_021efb6c
#define RefreshEditorControls target_021ef75c
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define StopMusic target_02005f8c
#define ShowDefaultButtonHint target_02037cb4
#define SetDefaultBarTextFromButton target_02037c4c
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define SetRomDirectory target_0200136c
#define UpdateStampToolIcon target_021f42e8
#define UpdateTextToolIcon target_021f429c
#define LoadStampSheetAndRenderIcons target_021f2358
#define RenderTextStampGlyphs target_021f266c
#define ReleaseImageBuffer target_01ff8364
#define LoadCanvasCharFile target_01ff863c
#define BuildRotatedStampImage target_021f0180
#define BuildTextToolImage target_021f0d50
#define InitCanvasTextCursor target_021f12a8
#define DrawPatternToolIcon target_021efc38
#define ResetEditorIdleTimer target_02039d3c
#define str_Menu_GTG_ov017 target_022052c4
#define str_GTGEODir1_NCGR target_022054dc
#define str_GTGEODir2_NCGR target_022054ec
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;
#include "wwdiy/graphics_editor.h"

extern "C" {
int GetDisplayChild(void *a, int b);
void StartWidgetMotionPath(void *a, int b, int c, int d, int e, int f);
void SetEntryAnimation(void *a, int b, int c);
void PlaySoundEffect(void *a, int b);
void ShowGraphicsShapeModeControls(GraphicsEditor *editor);
void ShowGraphicsStampModeControls(GraphicsEditor *editor);
void ShowGraphicsTextModeControls(GraphicsEditor *editor);
void HideGraphicsEditorPanels(GraphicsEditor *editor);
void ShowGraphicsModeControls_NoCursor(GraphicsEditor *editor);
void RefreshEditorControls(GraphicsEditor *editor);
int IsSaveFlag2ClearOrEditLocked(void);
void StopMusic(void *a, int b);
void PlayMusicOnce(void *a, int b);
int GetMessageString(void *a, int b);
void SetDefaultMessageBarText(GraphicsEditor *editor, int v);
void ShowDefaultButtonHint(GraphicsEditor *editor, int a, int b);
void SetDefaultBarTextFromButton(GraphicsEditor *editor, int a, int b);
void ApplyGraphicsSelection(GraphicsEditor *editor);
void FinishGraphicsToolStep_021f4ea4(GraphicsEditor *editor);
void SetRomDirectory(void *a);
void LoadImageResourceToSprite(GraphicsEditor *editor, void *p);
void UpdateStampToolIcon(GraphicsEditor *editor);
void UpdateTextToolIcon(GraphicsEditor *editor);
void LoadStampSheetAndRenderIcons(GraphicsEditor *editor);
void RenderTextStampGlyphs(GraphicsEditor *editor);
void ReleaseImageBuffer(void *a);
void LoadCanvasCharFile(void *a, u32 b, int c, int d);
void SelectRadioButton(void *a, int b);
void SetSpriteAnimationIndex(void *a, int b);
void SetMotionReverse(void *a, int b);
void BuildRotatedStampImage(GraphicsEditor *editor, int b);
void BuildTextToolImage(GraphicsEditor *editor, int b);
void InitCanvasTextCursor(GraphicsEditor *editor);
void DrawPatternToolIcon(GraphicsEditor *editor, int b);
void ResetEditorIdleTimer(GraphicsEditor *editor);

extern u8 target_022007e8[]; /* 64 bytes per tool */
extern u8 gSound[];
extern s32 gGraphicsEditTarget;
extern u8 gMessageBank[];
extern u8 str_Menu_GTG_ov017[];
extern u8 target_021ffa28[];
extern u8 target_021ffb28[];
extern u8 target_021ffc28[];
extern u8 target_021ffd28[];
extern u8 str_GTGEODir1_NCGR[];
extern u8 str_GTGEODir2_NCGR[];
extern u8 target_02202c6c[]; /* stamp sheet file per category, 5 per row; row 1 for record slots */
}

#pragma always_inline on
/* Whether a record slot (edit target 2 or 5) is edited. */
static inline int IsG(void)
{
    return gGraphicsEditTarget == 2 || gGraphicsEditTarget == 5;
}
#pragma always_inline off
#define IS_G IsG()
/* The chosen item of a page when that page is shown, else -1. */
#define SHOWN_ITEM(page, itemPage, item) ((s16)(editor->page == editor->itemPage ? editor->item : -1))

/* Switches the editor to the selected tool: moves widget 2 of
 * toolCursors to the tool's place from the 64-byte entries at 022007e8,
 * shows the tool's panel and picks its prompt entry (the option of tools 5-9,
 * the tool otherwise; prompt variants for tool 4 and tool 9 option 4 on a
 * record slot), for tools 5-7 outside a piece edit passes 0x165 (0x14B
 * when isMarioPaint is set) to PlayMusicOnce, finishes the running step, sets the brush mask (tools 0-3, 5), loads the stamp sheet
 * or the glyphs for tools 6 and 7 with the chosen item selected if its page
 * is shown, rebuilds the tool image for both engines' sprites (tool 9: the
 * text cursor) and stores tools 0-4, 8 and 9 in previousTool. */
extern "C" void ApplyGraphicsEditorToolMode(GraphicsEditor *editor)
{
    int prompt, sel, m;
    u8 *place;

    prompt = GetDisplayChild(&editor->toolGroup, editor->toolGroup.selected);
    place = target_022007e8 + (editor->toolGroup.selected << 6);
    StartWidgetMotionPath(&editor->toolCursors[2], *(s16 *)(place + 8), *(s16 *)(place + 2), (s16)(*(s16 *)(place + 4) + 0xc0), 0xf, 0xac);
    SetEntryAnimation(&editor->buttons[2], 0, 0);
    PlaySoundEffect(&editor->soundEffects, 5);

    switch (editor->toolGroup.selected) {
    case 8:
        HideGraphicsEditorPanels(editor);
        prompt = GetDisplayChild(&editor->selectionOptionGroup, editor->selectionOptionGroup.selected);
        break;
    case 5:
        ShowGraphicsShapeModeControls(editor);
        prompt = GetDisplayChild(&editor->shapeGroup, editor->shapeGroup.selected);
        break;
    case 6:
        ShowGraphicsStampModeControls(editor);
        prompt = GetDisplayChild(&editor->stampCategoryGroup, editor->stampCategoryGroup.selected);
        break;
    case 7:
        ShowGraphicsTextModeControls(editor);
        prompt = GetDisplayChild(&editor->textOptionGroup, editor->textOptionGroup.selected);
        break;
    case 9:
        ShowGraphicsModeControls_NoCursor(editor);
        prompt = GetDisplayChild(&editor->tool9OptionGroup, editor->tool9OptionGroup.selected);
        break;
    default:
        RefreshEditorControls(editor);
        break;
    }

    m = editor->toolGroup.selected;
    if (((s16)m == 5 || (s16)m == 6 || (s16)m == 7) && IsSaveFlag2ClearOrEditLocked() && editor->subEdit == 0) {
        StopMusic(gSound, 0x10);
        if (editor->isMarioPaint == 0)
            PlayMusicOnce(gSound, 0x165);
        else
            PlayMusicOnce(gSound, 0x14b);
    }

    m = editor->toolGroup.selected;
    sel = 0;
    switch (m) {
    case 4:
        if (IS_G)
            sel = 1;
        break;
    case 9: {
        if (editor->subEdit == 0 && IS_G && editor->tool9OptionGroup.selected == 4)
            sel = 1;
        if (editor->subEdit != 0 && IS_G && editor->tool9OptionGroup.selected == 4)
            sel = 2;
        break;
    }
    }

    if (m == 6) {
        if (IS_G)
            SetDefaultMessageBarText(editor, GetMessageString(gMessageBank, editor->stampCategoryGroup.selected + 0xf0089));
        else
            SetDefaultMessageBarText(editor, GetMessageString(gMessageBank, editor->stampCategoryGroup.selected + 0xf0074));
    } else if (editor->toolStep != 5) {
        ShowDefaultButtonHint(editor, prompt, sel);
    } else {
        SetDefaultBarTextFromButton(editor, prompt, sel);
    }

    ApplyGraphicsSelection(editor);
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    SetRomDirectory(str_Menu_GTG_ov017);

    switch (editor->toolGroup.selected) {
    case 0:
        editor->brushMask = target_021ffa28;
        break;
    case 1:
        editor->brushMask = target_021ffb28;
        break;
    case 2:
        editor->brushMask = target_021ffc28;
        break;
    case 3:
        editor->brushMask = target_021ffd28;
        break;
    case 5:
        switch (editor->shapeGroup.selected) {
        case 0: case 3: case 6:
            editor->brushMask = target_021ffa28;
            break;
        case 1: case 4: case 7:
            editor->brushMask = target_021ffb28;
            break;
        case 2:
            editor->brushMask = target_021ffc28;
            break;
        }
        break;
    case 6:
        editor->brushMask = 0;
        LoadImageResourceToSprite(editor, str_GTGEODir1_NCGR);
        UpdateStampToolIcon(editor);
        LoadStampSheetAndRenderIcons(editor);
        ReleaseImageBuffer(&editor->stampSheet);
        {
            int k = editor->stampCategoryGroup.selected;
            LoadCanvasCharFile(&editor->stampSheet, ((u32 *)(target_02202c6c + IS_G * 0x14))[k], 0, 1);
        }
        SelectRadioButton(&editor->pageItemGroup, SHOWN_ITEM(stampPage, stampItemPage, stampItem));
        SetSpriteAnimationIndex(editor->buttons[21].image, 0xf1);
        SetMotionReverse(&editor->toolPanel[4], 0);
        break;
    case 7:
        LoadImageResourceToSprite(editor, str_GTGEODir2_NCGR);
        UpdateTextToolIcon(editor);
        RenderTextStampGlyphs(editor);
        SelectRadioButton(&editor->pageItemGroup, SHOWN_ITEM(textPage, textItemPage, textItem));
        SetSpriteAnimationIndex(editor->buttons[21].image, 0xf2);
        SetMotionReverse(&editor->toolPanel[4], 0);
        break;
    }

    switch (editor->toolGroup.selected) {
    case 6:
        BuildRotatedStampImage(editor, 0x38);
        break;
    case 7:
        BuildTextToolImage(editor, 0x38);
        break;
    case 9:
        InitCanvasTextCursor(editor);
        break;
    default:
        DrawPatternToolIcon(editor, 0x38);
        break;
    }

    m = editor->toolGroup.selected;
    switch (m) {
    case 0: case 1: case 2: case 3: case 4: case 8: case 9:
        editor->previousTool = (u16)m;
        break;
    }
    ResetEditorIdleTimer(editor);
}
