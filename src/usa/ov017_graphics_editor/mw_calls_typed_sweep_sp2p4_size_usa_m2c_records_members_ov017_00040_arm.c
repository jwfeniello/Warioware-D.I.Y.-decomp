/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelGraphicsSubTool ov017_021e7fa8_usa_m2c_records_members_sweep_sp2p4_natural_s
#define gSound target_020ca010
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define PlayMusicOnce target_02005f30
#define str_Menu_GTG_ov017 target_022052c4
#define str_GTGEODir0_NCGR target_022054fc
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define SetRomDirectory target_0200136c
#define StopMusic target_02005f8c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMotionReverse target_0200ee2c
#define SelectRadioButton target_02011cc8
#define ShowButtonStateAndPlaySound target_02037bd4
#define ApplyGraphicsEditorToolMode target_021e6d18
#define RefreshEditorControls target_021ef75c
#define ApplyGraphicsSelection target_021f1dd4
#define RenderColorButtonIcons target_021f20c4
#define LoadImageResourceToSprite target_021f293c
#define UpdateOptionToolIcon target_021f4250
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern s32 str_Menu_GTG_ov017;
extern s32 str_GTGEODir0_NCGR;
extern u8 gSound[]; /* sound system state, probably */
s32 IsSaveFlag2ClearOrEditLocked(void);
s32 FinishGraphicsToolStep_021f4ea4(GraphicsEditor *);
void SetRomDirectory(void *);
void PlayMusicOnce(void *, s32);
void StopMusic(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetMotionReverse(GraphicsWidget *, s32);
void SelectRadioButton(GraphicsButtonGroup *, s16);
void ShowButtonStateAndPlaySound(void *, void *, u8, s32, s32);
void ApplyGraphicsEditorToolMode(GraphicsEditor *);
void RefreshEditorControls(GraphicsEditor *);
void ApplyGraphicsSelection(GraphicsEditor *);
void RenderColorButtonIcons(GraphicsEditor *);
void LoadImageResourceToSprite(GraphicsEditor *, void *);
void UpdateOptionToolIcon(GraphicsEditor *);

/* Button press: finishes the selection and any tool step. Leaving the stamp
 * or text tool resets main control 21's sprite, reloads the sprite image
 * and the option toggle, and clears the active bit of widget 4 of 0xD8B8.
 * Then redraws the option list, selects the previous tool again and applies
 * it. Outside a piece edit, when IsSaveFlag2ClearOrEditLocked, it resets
 * gSound and starts one of four sounds there (0x10F, 0x164, 0x14C,
 * 0x166) chosen by isMarioPaint. */
void CancelGraphicsSubTool(GraphicsEditor *editor, s32 button) {
    s16 tool;
    s32 sound;
    s32 sound2;
    u8 flag;

    ShowButtonStateAndPlaySound(editor, (void *) button, 0U, 1, 0);
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    tool = editor->toolGroup.selected;
    /* Written with an empty branch: "tool == STAMP || tool == TEXT" compiles
     * to a range check instead of two compares. */
    if ((tool != GRAPHICS_TOOL_STAMP) && (tool != GRAPHICS_TOOL_TEXT)) {
    } else {
        SetSpriteAnimationIndex(editor->buttons[21].image, 0xF0);
        SetRomDirectory(&str_Menu_GTG_ov017);
        LoadImageResourceToSprite(editor, &str_GTGEODir0_NCGR);
        UpdateOptionToolIcon(editor);
        SetMotionReverse(&editor->toolPanel[4], 0);
    }
    RenderColorButtonIcons(editor);
    RefreshEditorControls(editor);
    SelectRadioButton(&editor->toolGroup, editor->previousTool);
    ApplyGraphicsEditorToolMode(editor);
    if ((IsSaveFlag2ClearOrEditLocked() != 0) && (editor->subEdit == 0)) {
        StopMusic(gSound, 0x10);
        flag = editor->isMarioPaint;
        /* subEdit is tested again, as in the retail code. */
        if (editor->subEdit == 0) {
            if (flag != 0) {
                sound = 0x10F;
            } else {
                sound = 0x164;
            }
            PlayMusicOnce(gSound, sound);
            return;
        }
        if (flag != 0) {
            sound2 = 0x14C;
        } else {
            sound2 = 0x166;
        }
        PlayMusicOnce(gSound, sound2);
    }
}
