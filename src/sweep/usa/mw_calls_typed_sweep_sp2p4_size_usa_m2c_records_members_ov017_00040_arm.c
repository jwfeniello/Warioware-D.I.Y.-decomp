/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelGraphicsSubTool ov017_021e7fa8_usa_m2c_records_members_sweep_sp2p4_natural_s
#define StartScreenFadeOnce target_02005f30
#define IsSceneEnabled target_02039dbc
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define LoadTwoResources target_0200136c
#define ResetMenuSoundState target_02005f8c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationActive target_0200ee2c
#define SelectNodeEntry target_02011cc8
#define ActivateButtonAndPlaySound target_02037bd4
#define ApplyGraphicsEditorToolMode target_021e6d18
#define RefreshGraphicsSelectionView target_021ef75c
#define ApplyGraphicsSelection target_021f1dd4
#define RenderStampListIcons target_021f20c4
#define LoadImageResourceToSprite target_021f293c
#define UpdateToggleButtonFrame1DDFC target_021f4250
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

extern s32 target_022052c4;
extern s32 target_022054fc;
extern u8 target_020ca010[]; /* sound system state, probably */
s32 IsSceneEnabled(void);
s32 FinishGraphicsToolStep_021f4ea4(GraphicsEditor *);
void LoadTwoResources(M2C_UNK *);
void StartScreenFadeOnce(void *, s32);
void ResetMenuSoundState(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetAnimationActive(GraphicsWidget *, s32);
void SelectNodeEntry(GraphicsButtonGroup *, s16);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void ApplyGraphicsEditorToolMode(GraphicsEditor *);
void RefreshGraphicsSelectionView(GraphicsEditor *);
void ApplyGraphicsSelection(GraphicsEditor *);
void RenderStampListIcons(GraphicsEditor *);
void LoadImageResourceToSprite(GraphicsEditor *, M2C_UNK *);
void UpdateToggleButtonFrame1DDFC(GraphicsEditor *);

/* Button press: finishes the selection and any tool step. Leaving the stamp
 * or text tool resets main control 21's sprite, reloads the sprite image
 * and the option toggle, and clears the active bit of widget 4 of 0xD8B8.
 * Then redraws the option list, selects the previous tool again and applies
 * it. Outside a piece edit, when IsSceneEnabled, it resets
 * target_020ca010 and starts one of four sounds there (0x10F, 0x164, 0x14C,
 * 0x166) chosen by flag1CDC4. */
void CancelGraphicsSubTool(GraphicsEditor *editor, s32 button) {
    s16 tool;
    s32 sound;
    s32 sound2;
    u8 flag;

    ActivateButtonAndPlaySound(editor, (void *) button, 0U, 1, 0);
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    tool = editor->toolGroup.selected;
    /* Written with an empty branch: "tool == STAMP || tool == TEXT" compiles
     * to a range check instead of two compares. */
    if ((tool != GRAPHICS_TOOL_STAMP) && (tool != GRAPHICS_TOOL_TEXT)) {
    } else {
        SetSpriteAnimationIndex(editor->buttons[21].image, 0xF0);
        LoadTwoResources(&target_022052c4);
        LoadImageResourceToSprite(editor, &target_022054fc);
        UpdateToggleButtonFrame1DDFC(editor);
        SetAnimationActive(&editor->widgetsD8B8[4], 0);
    }
    RenderStampListIcons(editor);
    RefreshGraphicsSelectionView(editor);
    SelectNodeEntry(&editor->toolGroup, editor->previousTool);
    ApplyGraphicsEditorToolMode(editor);
    if ((IsSceneEnabled() != 0) && (editor->subEdit == 0)) {
        ResetMenuSoundState(target_020ca010, 0x10);
        flag = editor->flag1CDC4;
        /* subEdit is tested again, as in the retail code. */
        if (editor->subEdit == 0) {
            if (flag != 0) {
                sound = 0x10F;
            } else {
                sound = 0x164;
            }
            StartScreenFadeOnce(target_020ca010, sound);
            return;
        }
        if (flag != 0) {
            sound2 = 0x14C;
        } else {
            sound2 = 0x166;
        }
        StartScreenFadeOnce(target_020ca010, sound2);
    }
}
