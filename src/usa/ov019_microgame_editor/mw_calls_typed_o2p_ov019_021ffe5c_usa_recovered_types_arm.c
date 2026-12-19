/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorObjectChoice ov019_021ffe5c_usa_recovered_types
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ReadRuleBits target_0202d690
#define DrawPromptTextLayer target_02038ca0
#define ClampRuleValue target_021e389c
#define UpdateObjectSelectorButtons target_021f8a94
#define LoadEditorBackgrounds target_021f168c
#define gMicrogameEditorFolder target_0220f170
#define gPalettes target_021a0a6c
#define SetRomDirectory target_0200136c
#define LoadPaletteFileForTarget target_02007f08
#define str_GTCEB1_NCLR target_0220f31c
#define str_GTCEO1_NCLR target_0220f328
#define str_GTCEObject_NSCR target_0220f444
#define gBgLayers target_021a0ad0
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define SetControlVisibility target_0200ea20
#define HideInactiveEditorPanel target_021e9ca4
#define ShowEditorQuestionButtons target_021fc9c0
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define ShowObjectInfoPanel target_02203568
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/microgame_editor.h"

extern s32 gMessageBank;
/* Menu/GTC background files (see LoadEditorTabBackground). */
extern s32 str_GTCEB1_NCLR;
extern s32 str_GTCEO1_NCLR;
extern s32 str_GTCEObject_NSCR;
extern u8 gMicrogameEditorFolder;
/* Tile layers, probably of the main screen. */
extern u8 gPalettes[];
extern u8 gBgLayers[];
extern u8 target_021a0b0c[];
u8 *GetMessageString(s32 *bank, s32 id);
u32 ReadRuleBits(const void *bits, s32 start, s32 width);
u32 ClampRuleValue(u32, u32, u32);
void SetRomDirectory(u8 *);
void LoadPaletteFileForTarget(u8 *layer, s32, s32 *file, s32);
void FillTilemapRange(u8 *layer, u16 tile);
void LoadScreenTilemap(u8 *layer, s32 *file, s32, s32);
void SetControlVisibility(void *, s32);
void DrawPromptTextLayer(MicrogameEditor *, u8 *image, s32 text);
void HideInactiveEditorPanel(MicrogameEditor *);
void LoadEditorBackgrounds(MicrogameEditor *, s32);
void UpdateObjectSelectorButtons(MicrogameEditor *, s32, s32, s32, s32, s32, s32);
void ShowEditorQuestionButtons(MicrogameEditor *);
void ShowSlidingEditorControl_022032e4(void *, EditorPanel *, s32 reverse, int horizontal);
void ShowObjectInfoPanel(MicrogameEditor *);

/* Opens the object choice of a set-up state on the object panel. When
 * not refreshing and the rule, item or action is new or changed,
 * chosenObject starts as the selected object in state 23 and as none
 * (-1) otherwise. Else it is read (0-14) from the item being edited:
 * start setting 10 (action bits 13-16), condition states 21 (bits 6-9)
 * and 23 (bits 12-15, the switch condition's object), action states 35
 * (bits 12-15), 46 (bits 18-21), 48 and 53 (bits 8-11), and 66 (the win
 * condition's object, bits 4-7). Slides objectPanel in, hides
 * objectButtons[0], draws the state's title prompt on images[1], loads
 * the panel background and sets up the object buttons by state (the
 * state-0 view and 66 have their own settings). Then shows the object
 * info panel and hides the inactive panel. */
void OpenEditorObjectChoice(MicrogameEditor *editor, s32 refresh) {
    if (refresh == 0) {
        if ((editor->newRule == 0) && (editor->newItem == 0) && (editor->actionChanged == 0)) {
            goto read_from_item;
        }
        switch (editor->state.current) { case EDITOR_SWITCH_OBJECT: editor->chosenObject = editor->object; break; default: editor->chosenObject = -1U; break; }
    } else {
read_from_item:
        switch (editor->state.current) {
        case EDITOR_START_ATTACH_OBJECT:
            editor->chosenObject = ClampRuleValue(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 13, 4), 0U, 0xEU);
            break;
        case EDITOR_CONTACT_OBJECT:
            editor->chosenObject = ClampRuleValue(ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 6, 4), 0U, 0xEU);
            break;
        case EDITOR_SWITCH_OBJECT:
            editor->chosenObject = ClampRuleValue(ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 12, 4), 0U, 0xEU);
            break;
        case EDITOR_GO_START_OBJECT:
            editor->chosenObject = ClampRuleValue(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 12, 4), 0U, 0xEU);
            break;
        case EDITOR_JUMP_OBJECT:
            editor->chosenObject = ClampRuleValue(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 18, 4), 0U, 0xEU);
            break;
        case EDITOR_SWAP_OBJECT:
            editor->chosenObject = ClampRuleValue(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 8, 4), 0U, 0xEU);
            break;
        case EDITOR_TARGET_OBJECT:
            editor->chosenObject = ClampRuleValue(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 8, 4), 0U, 0xEU);
            break;
        case EDITOR_PICK_WIN_CONDITION:
            editor->chosenObject = ReadRuleBits(&editor->editingWinGroup.conditions[editor->conditionIndex], 4, 4);
            break;
        }
    }
    ShowSlidingEditorControl_022032e4(editor, &editor->objectPanel, refresh, 1);
    SetControlVisibility(&editor->objectButtons[0], 0);
    switch (editor->state.current) {
    case EDITOR_START_ATTACH_OBJECT:
        DrawPromptTextLayer(editor, editor->images[1], (s32) GetMessageString(&gMessageBank, 0x140092));
        break;
    case EDITOR_CONTACT_OBJECT:
        DrawPromptTextLayer(editor, editor->images[1], (s32) GetMessageString(&gMessageBank, 0x14007C));
        break;
    case EDITOR_SWITCH_OBJECT:
        DrawPromptTextLayer(editor, editor->images[1], (s32) GetMessageString(&gMessageBank, 0x140082));
        break;
    case EDITOR_GO_START_OBJECT:
        DrawPromptTextLayer(editor, editor->images[1], (s32) GetMessageString(&gMessageBank, 0x14006B));
        break;
    case EDITOR_JUMP_OBJECT:
        DrawPromptTextLayer(editor, editor->images[1], (s32) GetMessageString(&gMessageBank, 0x140061));
        break;
    case EDITOR_SWAP_OBJECT:
        DrawPromptTextLayer(editor, editor->images[1], (s32) GetMessageString(&gMessageBank, 0x14005F));
        break;
    case EDITOR_TARGET_OBJECT:
        DrawPromptTextLayer(editor, editor->images[1], (s32) GetMessageString(&gMessageBank, 0x14005D));
        break;
    case EDITOR_PICK_WIN_CONDITION:
        DrawPromptTextLayer(editor, editor->images[1], (s32) GetMessageString(&gMessageBank, 0x14009A));
        break;
    }
    ShowEditorQuestionButtons(editor);
    SetRomDirectory(&gMicrogameEditorFolder);
    LoadScreenTilemap(gBgLayers, &str_GTCEObject_NSCR, 0, 0);
    FillTilemapRange(target_021a0b0c, 0U);
    switch (editor->state.current) {
    case EDITOR_START_ATTACH_OBJECT:
        UpdateObjectSelectorButtons(editor, 0, 1, 0, 1, 0, 1);
        LoadEditorBackgrounds(editor, 0);
        break;
    case EDITOR_TOP:
        UpdateObjectSelectorButtons(editor, 0, 1, 1, 1, 1, 0);
        LoadEditorBackgrounds(editor, 1);
        break;
    case EDITOR_SWITCH_OBJECT:
        UpdateObjectSelectorButtons(editor, 0, 1, 1, 1, 0, 0);
        LoadEditorBackgrounds(editor, 0);
        break;
    case EDITOR_PICK_WIN_CONDITION:
        UpdateObjectSelectorButtons(editor, 0, 1, 1, 1, 0, 0);
        SetRomDirectory(&gMicrogameEditorFolder);
        LoadPaletteFileForTarget(gPalettes, 0x34, &str_GTCEB1_NCLR, 0);
        LoadPaletteFileForTarget(gPalettes, 0x18, &str_GTCEO1_NCLR, 0);
        break;
    default:
        UpdateObjectSelectorButtons(editor, 0, 1, 0, 1, 0, 0);
        LoadEditorBackgrounds(editor, 0);
        break;
    }
    ShowObjectInfoPanel(editor);
    HideInactiveEditorPanel(editor);
}
