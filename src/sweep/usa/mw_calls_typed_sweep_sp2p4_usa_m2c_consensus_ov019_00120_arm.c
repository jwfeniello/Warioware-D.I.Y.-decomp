/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopEditorSoundIfFlagged ov019_021f0454_usa_m2c_consensus_sweep_sp2p4_natural
#define ConfirmEditorObjectRemoval ov019_021f0be0_usa_m2c_consensus_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define SetEntryAnimation target_02011960
#define GetEditorRemainingSpace target_021f0d64
#define UpdatePopupSideArrows target_021fc800
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_editor.h"

s32 GetEditorRemainingSpace(MicrogameEditor *);
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void UpdatePopupSideArrows(MicrogameEditor *);

/* When `control` is held: updates the popup side arrows, stops sound
 * 0x29E0 and plays sound effect 0x30. */
void StopEditorSoundIfFlagged(MicrogameEditor *editor, EditorControl *control) {
    if (((u32) (control->touchState << 25) >> 31) == 0) {  /* CONTROL_HELD */
        return;
    }
    UpdatePopupSideArrows(editor);
    StopSoundHandle_02005be0(editor->sound29E0, 0);
    PlaySoundEffect(editor->soundEffects, 0x30);
}

/* When `control` is held and the list can scroll: resets the animations of
 * list B controls 9 and 15, plays sound effect 0xD0 and stops sound 0x29E0.
 * (The name does not match what the code does.) */
void ConfirmEditorObjectRemoval(MicrogameEditor *editor, EditorControl *control) {
    s32 canScroll;

    if (((u32) (control->touchState << 25) >> 31) == 0) {  /* CONTROL_HELD */
        return;
    }
    if (GetEditorRemainingSpace(editor) >= 1) {
        canScroll = 1;
    } else {
        canScroll = 0;
    }
    if (canScroll == 0) {
        return;
    }
    SetEntryAnimation(&editor->listControlsB[9], 0, 0);
    SetEntryAnimation(&editor->listControlsB[15], 0, 0);
    PlaySoundEffect(editor->soundEffects, 0xD0);
    StopSoundHandle_02005be0(editor->sound29E0, 0);
}
