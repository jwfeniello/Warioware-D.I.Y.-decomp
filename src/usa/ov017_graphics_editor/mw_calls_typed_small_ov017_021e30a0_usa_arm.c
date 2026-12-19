/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveGraphicsWidget ov017_021e30a0_usa_call
#define ResumeGraphicsEditor ov017_021e46bc_usa_call
#define HideEditorTexts ov017_021e4724_usa_call
#define ShowEditorTexts ov017_021e476c_usa_call
#define SwitchEditorSubPanel ov017_021e47b4_usa_call
#define GetCanvasTouchY ov017_021e5dbc_usa_call
#define SwapCoordinates ov017_021e5de4_usa_call
#define OnTextOptionSelected ov017_021e760c_usa_call
#define ReleaseScrollArrow ov017_021eb7f0_usa_call
#define FinishCelImport ov017_021eb940_usa_call
#define OpenCelImportPicker ov017_021ec020_usa_call
#define PrepareEditorPrompt ov017_021eca38_usa_call
#define FinishFontColorPrompt ov017_021ed460_usa_call
#define CancelFontColorPrompt ov017_021ed494_usa_call
#define FinishFontStylePrompt ov017_021ed558_usa_call
#define CancelFontStylePrompt ov017_021ed5b0_usa_call
#define StartFontStylePrompt ov017_021ed610_usa_call
#define FinishAnimationSpeedPrompt ov017_021ed850_usa_call
#define FinishAddCelPrompt ov017_021ed9ec_usa_call
#define CancelAddCelPrompt ov017_021eda20_usa_call
#define FinishDeleteCelPrompt ov017_021edde4_usa_call
#define CancelDeleteCelPrompt ov017_021ede18_usa_call
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowBarTextThenDefault target_02039814
#define SetMotionReverse target_0200ee2c
#define SetControlVisibility target_0200ea20
#define RenderTextStampGlyphs target_021f266c
#define PlaySoundEffect target_02005ba4
#define gTouchInput target_020c97d8
#define GetTouchHistoryEntry target_02005950
#define StopSoundPlayer target_02005be0
#define CopyTilemap target_02008fe0
#define JumpObjectMotionToMiddle target_0200e460
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define GetDisplayChild target_0201168c
#define SetEntryAnimation target_02011960
#define SelectRadioButton target_02011cc8
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define ShowDefaultButtonHint target_02037cb4
#define ShowDefaultBarText target_02039548
#define SlideHelpTextIn target_02039834
#define SlideHelpTextOut target_0203984c
#define ReturnMessageBar target_02039864
#define ResetEditorIdleTimer target_02039d3c
#define LoadGraphicsEditorResourceSet target_021e48c8
#define ShowGraphicsEditorMainControls target_021eb960
#define OpenEditorGridPanel target_021ebca4
#define SetGraphicsEditorControlsFlag target_021ec958
#define SelectGraphicsFontSet target_021ed660
#define ApplyGraphicsSelection target_021f1dd4
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
#define PlaceGlyphMark target_021f36b8
#define UpdatePlayButtonIcon target_021f388c
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
/* NAMES END */
#include "wwdiy/graphics_editor.h"
#include "wwdiy/scene.h"
#include "wwdiy/system.h"

/* The editor's spoken lines, message bank 0xF. */
#define EDITOR_LINE(index) (0xF0000 + (index))
#define LINE_FONT_STYLE_KEPT EDITOR_LINE(0x1F)   /* "You didn't change the font style!" */
#define LINE_FONT_STYLE_SET EDITOR_LINE(0x20)    /* "You set the font style!" */
#define LINE_FONT_COLOR_KEPT EDITOR_LINE(0x21)   /* "You didn't change the font color!" */
#define LINE_FONT_COLOR_SET EDITOR_LINE(0x22)    /* "You set the font color!" */
#define LINE_CEL_NOT_ADDED EDITOR_LINE(0x23)     /* "You didn't add a cel!" */
#define LINE_CEL_ADDED EDITOR_LINE(0x24)         /* "You added a cel!" */
#define LINE_CEL_NOT_DELETED EDITOR_LINE(0x25)   /* "You didn't delete a cel!" */
#define LINE_CEL_DELETED EDITOR_LINE(0x26)       /* "You deleted a cel!" */
#define LINE_SPEED_SET EDITOR_LINE(0x2D)         /* "You set the art animation speed!" */

/* BuildTextToolImage: both engines' sprites. */
#define BOTH_SPRITE_TARGETS (GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)

/* The main button that shows the font style. */
#define BUTTON_FONT_STYLE 17

/* SceneBase.barTextAllowed, inside this header's padding. */
#define EDITOR_SCENE(editor) ((SceneBase *)(editor))

extern TouchInput gTouchInput;
extern unsigned char gMessageBank[];
TouchSample *GetTouchHistoryEntry(TouchInput *input, int index);
void PlaySoundEffect(GraphicsSound *player, int sound);
void StopSoundPlayer(GraphicsSound *player, int frames);
void CopyTilemap(BgLayer *map, int x, int y, GraphicsImageC *source);
const char *GetMessageString(void *bank, int message);
void JumpObjectMotionToMiddle(GraphicsWidget *widget);
void JumpObjectMotionToForwardEnd(GraphicsWidget *widget);
void SetControlVisibility(GraphicsWidget *widget, int visible);
void SetMotionReverse(GraphicsWidget *widget, int reverse);
GraphicsWidget *GetDisplayChild(GraphicsButtonGroup *group, int index);
void SetEntryAnimation(GraphicsWidget *widget, int state, int animation);
void SelectRadioButton(GraphicsButtonGroup *group, short index);
void InitializeScenePromptControls(GraphicsEditor *editor);
void DestroySceneWidgetResources(GraphicsEditor *editor);
void ShowDefaultButtonHint(GraphicsEditor *editor, GraphicsWidget *button, int index);
void ShowDefaultBarText(GraphicsEditor *editor);
void ShowBarTextThenDefault(GraphicsEditor *editor, const char *text);
void SlideHelpTextIn(GraphicsEditor *editor);
void SlideHelpTextOut(GraphicsEditor *editor);
void ReturnMessageBar(GraphicsEditor *editor);
void ResetEditorIdleTimer(GraphicsEditor *editor);
void LoadGraphicsEditorResourceSet(GraphicsEditor *editor);
void target_021eb6fc(GraphicsEditor *editor, GraphicsWidget *button);
void ShowGraphicsEditorMainControls(GraphicsEditor *editor);
void OpenEditorGridPanel(GraphicsEditor *editor);
void SetGraphicsEditorControlsFlag(GraphicsEditor *editor, int locked);
void target_021eca68(GraphicsEditor *editor);
void SelectGraphicsFontSet(GraphicsEditor *editor, GraphicsWidget *button);
void target_021f0d50(GraphicsEditor *editor, int targets);
void ApplyGraphicsSelection(GraphicsEditor *editor);
void RenderTextStampGlyphs(GraphicsEditor *editor);
void DrawGraphicsEditorBrushPanel_021f33b0(GraphicsEditor *editor);
void PlaceGlyphMark(GraphicsEditor *editor);
void UpdatePlayButtonIcon(GraphicsEditor *editor, int pressed);
void FinishGraphicsToolStep_021f4ea4(GraphicsEditor *editor);

/* Moves a widget to (x, y). */
void MoveGraphicsWidget(GraphicsWidget *widget, int x, int y)
{
    widget->x = x;
    widget->y = y;
}

/* ---- Virtual functions of the scene ---------------------------------------- */

/* Slot 13, when the scene comes back from another one: loads the prompt's
 * sprites again. */
void ResumeGraphicsEditor(GraphicsEditor *editor)
{
    DestroySceneWidgetResources(editor);
    InitializeScenePromptControls(editor);
}

/* Slot 16: takes the texts off the screen: the spoken line, the help text
 * and the parts of the tool panel around them (toolPanel[0] and [5]). */
void HideEditorTexts(GraphicsEditor *editor)
{
    SetControlVisibility(&editor->toolPanel[0], 0);
    SetMotionReverse(&editor->toolPanel[5], 0);
    SlideHelpTextOut(editor);
    ReturnMessageBar(editor);
    EDITOR_SCENE(editor)->barTextAllowed = 0;
}

/* Slot 17: brings them back. */
void ShowEditorTexts(GraphicsEditor *editor)
{
    SetControlVisibility(&editor->toolPanel[0], 1);
    SetMotionReverse(&editor->toolPanel[5], 1);
    ShowDefaultBarText(editor);
    SlideHelpTextIn(editor);
    EDITOR_SCENE(editor)->barTextAllowed = 1;
}

/* Slot 18: as ShowEditorPanelControls (slot 19), but with main button 0 in
 * place and button 2 out. */
void SwitchEditorSubPanel(GraphicsEditor *editor)
{
    editor->editorPanelOpen = 1;
    SetControlVisibility(&editor->buttons[BUTTON_PANEL], 0);
    SetMotionReverse(&editor->buttons[2], 0);
    SetMotionReverse(&editor->buttons[0], 1);
}

/* ---- Helpers ---------------------------------------------------------------- */

/* The y of touch sample `index`, relative to the canvas control. */
int GetCanvasTouchY(GraphicsCanvasControl *control, int index)
{
    short top = control->touchTop;

    return (short)(GetTouchHistoryEntry(&gTouchInput, index)->y - top);
}

/* Swaps two numbers (corners of a dragged rectangle). */
void SwapCoordinates(int *a, int *b)
{
    int old = *a;

    *a = *b;
    *b = old;
}

/* ---- Text tool ---------------------------------------------------------------- */

/* An option of the text tool (capitals, small letters, accents, digits) was
 * chosen: puts a selection down, ends the running step and starts at the
 * first character of the first page. */
void OnTextOptionSelected(GraphicsEditor *editor)
{
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    ShowDefaultButtonHint(editor, GetDisplayChild(&editor->textOptionGroup, editor->textOptionGroup.selected), 0);
    editor->textItem = 0;
    editor->textItemPage = 0;
    editor->textPage = 0;
    SelectRadioButton(&editor->pageItemGroup, editor->textItem);
    PlaceGlyphMark(editor);
    RenderTextStampGlyphs(editor);
    target_021f0d50(editor, BOTH_SPRITE_TARGETS);
    PlaySoundEffect(&editor->soundEffects, 5);
    ResetEditorIdleTimer(editor);
}

/* A scroll arrow was let go: ResetButtonAndStopSound, and the sound again. */
void ReleaseScrollArrow(GraphicsEditor *editor, GraphicsWidget *arrow)
{
    target_021eb6fc(editor, arrow);
    StopSoundPlayer(&editor->arrowScrollSound, 0);
}

/* ---- Frame picker ("Import a cel from what art?") ------------------------------ */

/* A cel was imported: back to the paint screen, with a sound. */
void FinishCelImport(GraphicsEditor *editor)
{
    ShowGraphicsEditorMainControls(editor);
    PlaySoundEffect(&editor->soundEffects, 35);
}

/* Opens the picker; its back button slides in. */
void OpenCelImportPicker(GraphicsEditor *editor)
{
    OpenEditorGridPanel(editor);
    JumpObjectMotionToForwardEnd(&editor->pickerWidgets[PICKER_BACK_BUTTON]);
    SetMotionReverse(&editor->pickerWidgets[PICKER_BACK_BUTTON], 1);
    JumpObjectMotionToMiddle(&editor->pickerWidgets[PICKER_BACK_BUTTON]);
}

/* ---- Prompts ------------------------------------------------------------------- */

/* Before a prompt opens: locks the editor's controls and puts the zoom grid
 * away, keeping its setting for RefreshGraphicsEditorState. */
void PrepareEditorPrompt(GraphicsEditor *editor)
{
    SetGraphicsEditorControlsFlag(editor, 1);
    editor->brushPanelSetting = editor->brushPanelShown;
    editor->brushPanelShown = 0;
    DrawGraphicsEditorBrushPanel_021f33b0(editor);
}

/* The steps that run when one of these prompts has closed: each says what
 * was done and gives the controls back (RefreshGraphicsEditorState). */

/* Font colour, OK. */
void FinishFontColorPrompt(GraphicsEditor *editor)
{
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, LINE_FONT_COLOR_SET));
    target_021eca68(editor);
}

/* Font colour, cancelled: back to the colour from before. */
void CancelFontColorPrompt(GraphicsEditor *editor)
{
    editor->textColor = editor->subPanelToggle;
    target_021f0d50(editor, BOTH_SPRITE_TARGETS);
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, LINE_FONT_COLOR_KEPT));
    target_021eca68(editor);
}

/* Font style, OK: the button shows the style, the characters are drawn in
 * it. */
void FinishFontStylePrompt(GraphicsEditor *editor)
{
    SetEntryAnimation(&editor->buttons[BUTTON_FONT_STYLE], 0, 2 * editor->fontSet);
    RenderTextStampGlyphs(editor);
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, LINE_FONT_STYLE_SET));
    target_021eca68(editor);
}

/* Font style, cancelled: loads the fonts from before again. */
void CancelFontStylePrompt(GraphicsEditor *editor)
{
    editor->fontSet = (unsigned char)editor->subPanelToggle;
    LoadGraphicsEditorResourceSet(editor);
    target_021f0d50(editor, BOTH_SPRITE_TARGETS);
    RenderTextStampGlyphs(editor);
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, LINE_FONT_STYLE_KEPT));
    target_021eca68(editor);
}

/* The font style prompt is open: draws the frame of its sample line and
 * selects the current style, which writes a sample (fontSet is -1 first, so
 * that it counts as a change). */
void StartFontStylePrompt(GraphicsEditor *editor)
{
    GraphicsWidget *button;

    CopyTilemap(&gMainBg1, 4, 7, &editor->tilemaps[11]);
    button = &editor->fontWidgets[editor->fontSet];
    editor->fontSet = -1;
    SelectGraphicsFontSet(editor, button);
}

/* Animation speed, OK. */
void FinishAnimationSpeedPrompt(GraphicsEditor *editor)
{
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, LINE_SPEED_SET));
    target_021eca68(editor);
    UpdatePlayButtonIcon(editor, 0);
}

/* "Add a cel?": the cel has been added. */
void FinishAddCelPrompt(GraphicsEditor *editor)
{
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, LINE_CEL_ADDED));
    target_021eca68(editor);
}

/* "Add a cel?" answered with no. */
void CancelAddCelPrompt(GraphicsEditor *editor)
{
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, LINE_CEL_NOT_ADDED));
    target_021eca68(editor);
}

/* "Delete this cel?": the cel has been deleted. */
void FinishDeleteCelPrompt(GraphicsEditor *editor)
{
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, LINE_CEL_DELETED));
    target_021eca68(editor);
}

/* "Delete this cel?" answered with no. */
void CancelDeleteCelPrompt(GraphicsEditor *editor)
{
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, LINE_CEL_NOT_DELETED));
    target_021eca68(editor);
}
