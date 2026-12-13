/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorDirectionChoice ov019_02201c10_usa_call_args
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define MoveControlToControl target_0200ef78
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define DrawEditorPromptBackground target_02038ca0
#define RestoreEditorBackgroundLayers target_021f840c
#define ResetEditorPanelControlVisibility target_021fc9c0
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define ShowRulePreviewPage target_02203c30
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/microgame_editor.h"

/* data_021cad24 + 0xB2C is the game being edited (CurrentGame). */
extern u8 gSaveManagerHigh[];
extern s32 gMessageBank;
u8 *GetMessageString(s32 *bank, s32 id);
u32 ReadRuleBits(const void *bits, s32 start, s32 width);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void MoveControlToControl(EditorControl *, EditorControl *);
void UpdateEditorObjectAnimationRecord(EditorSprite *, s32 game, s32 object);
void DrawEditorPromptBackground(MicrogameEditor *, u8 *image, s32 text);
void RestoreEditorBackgroundLayers(void *);
void ResetEditorPanelControlVisibility(MicrogameEditor *);
void ShowSlidingEditorControl_022032e4(void *, EditorPanel *, s32 reverse, int horizontal);
void ShowRulePreviewPage(MicrogameEditor *);

#define EDITED_GAME (*(s32 *)(gSaveManagerHigh + 0xb2c))
/* The direction of a move action (bit start, width): 0-7. */
#define ACTION_DIRECTION 58, 4
#define DIRECTION_CURSOR directionButtons[10]
#define DIRECTION_TITLE 0x140067

/* Opens the direction choice (directionPanel). `angle` starts at 0 for a
 * new rule or changed action unless `refresh` is set; otherwise it is
 * action bits 58-61 (0-7). Slides the panel in, shows the selected object
 * on sprite1F860, puts the direction cursor on the button of `angle`,
 * activates the preview panel and draws the title prompt 0x140067 on
 * images[1]. */
void OpenEditorDirectionChoice(MicrogameEditor *editor, s32 refresh) {
    if (refresh == 0) {
        if ((editor->newRule == 0) && (editor->actionChanged == 0)) {
            goto read_from_action;
        }
        editor->angle = 0;
    } else {
read_from_action:
        editor->angle = ClampUnsigned_021e389c(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], ACTION_DIRECTION), 0U, 7U);
    }
    ShowSlidingEditorControl_022032e4(editor, &editor->directionPanel, refresh, 1);
    UpdateEditorObjectAnimationRecord(&editor->sprite1F860, EDITED_GAME, (s32) editor->object);
    MoveControlToControl(&editor->DIRECTION_CURSOR, &editor->directionButtons[editor->angle]);
    ShowRulePreviewPage(editor);
    DrawEditorPromptBackground(editor, editor->images[1], (s32) GetMessageString(&gMessageBank, DIRECTION_TITLE));
    ResetEditorPanelControlVisibility(editor);
    RestoreEditorBackgroundLayers(editor);
}
