/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorListItemOnTouch ov019_021e8af0_usa_m2c_records_members_sweep_sp2p4_natural
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define HideEditorPanelWithMotion target_02039864
#define ResetEditorIdleTimer target_02039d3c
#define RefreshEditorRecordButtons target_021fae68
#define RefreshEditorListEntryButtons target_021fd060
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

typedef struct TouchPoint {
    u16 x;
    u16 y;
} TouchPoint;

extern u8 gTouchInput;   /* touch input state */
TouchPoint *GetTouchPosition(void *);
void PlaySoundEffect(void *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void HideEditorPanelWithMotion(MicrogameEditor *);
void ResetEditorIdleTimer(MicrogameEditor *);
void RefreshEditorRecordButtons(MicrogameEditor *);
void RefreshEditorListEntryButtons(MicrogameEditor *);

/* Touch handler of the list buttons: when `button` is not the selected item
 * and the stylus is between y 32 and 167, makes it the selected item,
 * moves the item cursor (ruleItemButtons[12]) to it, refreshes the buttons
 * of the current view (rule items or win conditions), plays sound 0xE and
 * resets the idle timer. */
void SelectEditorListItemOnTouch(MicrogameEditor *editor, EditorControl *button) {
    u32 state;

    if (editor->item == button->id) {
        return;
    }
    if ((u32) GetTouchPosition(&gTouchInput)->y < 32) {
        return;
    }
    if ((u32) GetTouchPosition(&gTouchInput)->y >= 168) {
        return;
    }
    editor->item = button->id;
    HideEditorPanelWithMotion(editor);
    MoveSpriteToObjectPos(&editor->ruleItemButtons[12], button, 8, 4);
    state = editor->state.current;
    switch (state) {
    case EDITOR_RULE_ITEM:
        RefreshEditorRecordButtons(editor);
        break;
    case EDITOR_WIN_CONDITION:
        RefreshEditorListEntryButtons(editor);
        break;
    }
    PlaySoundEffect(editor->soundEffects, 0xE);
    ResetEditorIdleTimer(editor);
}
