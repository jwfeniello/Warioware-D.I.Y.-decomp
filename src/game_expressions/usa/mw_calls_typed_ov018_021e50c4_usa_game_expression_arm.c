/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSoundPanelEntry_021e50c4 ov018_021e50c4_usa_game_expression
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define SelectNodeEntry target_02011cc8
#define ActivateButtonAndPlaySound target_02037bd4
#define HideEditorPanelWithMotion target_02039864
#define StartPanelScrollTracks target_021e01e4
#define RevertPendingScoreEdit target_021e9fbc
#define HideScoreControlsWhileBusy target_021eb444
#define UpdateScoreBlendStep target_021eb4fc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

M2C_UNK SetControlVisibility();
M2C_UNK SelectNodeEntry();
M2C_UNK ActivateButtonAndPlaySound();
M2C_UNK HideEditorPanelWithMotion();
M2C_UNK StartPanelScrollTracks();
M2C_UNK RevertPendingScoreEdit();
M2C_UNK HideScoreControlsWhileBusy();
M2C_UNK UpdateScoreBlendStep();
extern s32 gScreens[];
extern s32 target_021e48b0();

/* Bit 0 of a motionFlags byte, as the matched translation reads and writes
 * it. */
struct StatusBit { unsigned char enabled:1; };

/* Button handler: selects the saved tool again, reverts the pending edit,
 * hides the editor panel and clears the selection state. Then sets the
 * enable bits (bit 0 of motionFlags): on for the tool group and
 * widgets314C[6] and [7], off for group2CA4 and widgets314C[2],
 * widgets314C[1] while flag2B779 is 0, and widgets314C[3]-[5] as
 * panelWidgets[0]. Shows toolButtons[3], clears eight ints at
 * gScreens + 0x1FC, resets the track list shift and hides the
 * controls of a locked pattern. */
void SelectSoundPanelEntry_021e50c4(NoteEditor *editor, MusicWidget *button) {
    unsigned char enabled;
    s32 active;

    SelectNodeEntry(&editor->toolGroup, editor->savedTool);
    target_021e48b0(editor);
    RevertPendingScoreEdit(editor);
    HideEditorPanelWithMotion(editor);
    editor->selectState = 0;
    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    editor->toolGroup.motionFlags = (u8) ((editor->toolGroup.motionFlags & ~1) | 1);
    editor->group2CA4.motionFlags = (u8) (editor->group2CA4.motionFlags & ~1);
    if (*(u8 *)&editor->flag2B779 == 0) { /* read unsigned; the signed read compiles differently */
        active = 1;
    } else {
        active = 0;
    }
    /* widgets314C[1].motionFlags through its byte address (0x314C + 0x170
     * + 0x2C); the member form compiles differently. */
    *(u8 *)((u8 *)editor + 0x32E8) = (u8) ((*(u8 *)((u8 *)editor + 0x32E8) & ~1) | (active & 1));
    editor->widgets314C[2].motionFlags = (u8) (editor->widgets314C[2].motionFlags & ~1);
    editor->widgets314C[6].motionFlags = (u8) ((editor->widgets314C[6].motionFlags & ~1) | 1);
    editor->widgets314C[7].motionFlags = (u8) ((editor->widgets314C[7].motionFlags & ~1) | 1);
    SetControlVisibility(&editor->toolButtons[3], 1);
    enabled = ((struct StatusBit *)&editor->panelWidgets[0].motionFlags)->enabled;
    ((struct StatusBit *)&editor->widgets314C[3].motionFlags)->enabled = enabled;
    ((struct StatusBit *)&editor->widgets314C[4].motionFlags)->enabled = enabled;
    ((struct StatusBit *)&editor->widgets314C[5].motionFlags)->enabled = enabled;
    UpdateScoreBlendStep(editor);
    gScreens[0x1FC / 4] = 0;
    gScreens[0x200 / 4] = 0;
    gScreens[0x204 / 4] = 0;
    gScreens[0x208 / 4] = 0;
    gScreens[0x20C / 4] = 0;
    gScreens[0x210 / 4] = 0;
    gScreens[0x214 / 4] = 0;
    gScreens[0x218 / 4] = 0;
    editor->trackListShift = 0;
    StartPanelScrollTracks(editor);
    HideScoreControlsWhileBusy(editor);
}
