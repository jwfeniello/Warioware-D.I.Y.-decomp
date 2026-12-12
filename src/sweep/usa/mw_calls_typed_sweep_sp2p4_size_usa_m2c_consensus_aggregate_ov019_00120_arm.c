/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionSelectedObjectSlotMarker ov019_021efec4_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define GetEditorToolbarOffset target_02203634
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define IsObjectSlotUsed target_02030964
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RefreshObjectAnimationSlotPreviews target_021f8e24
/* NAMES END */
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

extern EditorCallback gNoCallback;   /* the empty callback */
extern M2C_UNK gSaveManagerHigh;
s16 GetEditorToolbarOffset(MicrogameEditor *);
s32 IsObjectSlotUsed(s32, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void RefreshObjectAnimationSlotPreviews(MicrogameEditor *);

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME (*(s32 *)((u8 *)&gSaveManagerHigh + 0xB2C))

/* When an object is chosen and its slot is in use, places the object info
 * panel at x 256 and slides it to x 0 over 8 frames, clears its finish
 * callback and refreshes the art slot previews. */
void PositionSelectedObjectSlotMarker(MicrogameEditor *editor) {
    s32 object;

    object = editor->chosenObject;
    if ((object != -1) && (IsObjectSlotUsed(EDITED_GAME, object) != 0)) {
        SetControlPositionAndRefresh(&editor->objectInfoPanel, 0x100, GetEditorToolbarOffset(editor));
        MoveWidgetToAbsolutePositionAlt(&editor->objectInfoPanel, 0, (s32) GetEditorToolbarOffset(editor), 8U, 4U);
        editor->objectInfoPanel.onFinish = gNoCallback;
        RefreshObjectAnimationSlotPreviews(editor);
    }
}
