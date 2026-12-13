/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectSelectorButtons ov019_021f8a94_usa_field_method_members_raw
#define SetEntryAnimation target_02011960_a3
#define gSaveWriteRecord target_021cb850
#define IsObjectRuleSlotUsed target_02030a34_a3
#define IsObjectFollowChainClear target_02206288_a3
#define SetControlVisibility target_0200ea20_a2
#define IsObjectSlotUsed target_02030964_a2
#define MoveControlToControl target_0200ef78_a2
#define MoveSpriteToObjectPos target_0200f144_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* One extern "C" block: the port build drops extern declarations of the
 * arity aliases (target_..._aN) up to their first parenthesis, so the
 * block starts with the data declaration. */
extern "C" {
extern u8 gSaveWriteRecord[];  /* CurrentGame: pointer to the game being edited */
s32 IsObjectSlotUsed(s32 game, s32 object);
s32 IsObjectRuleSlotUsed(void *game, s32 object, s32 rule);
s32 IsObjectFollowChainClear(void *editor, s32 object, s32 other);
void SetControlVisibility(void *, s32);
void MoveControlToControl(void *, void *);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void SetEntryAnimation(void *, s32, s32);
}

/* EditorControl.flags (bit 7) and attr164 (bits 12-15) as bit fields. */
struct ButtonFlags {
    u8 low : 7;
    u8 unavailable : 1;   /* bit 7 (CONTROL_BUSY); set on objects that cannot be picked */
};
struct ButtonAttr {
    u16 low : 12;
    u16 palette : 4;
};
#define FLAGS(control) ((ButtonFlags *)&(control)->flags)
#define ATTR(control) ((ButtonAttr *)&(control)->attr164)

/* Palettes of the object buttons (attr164 bits 12-15). */
#define PALETTE_NORMAL 0
#define PALETTE_SELECTED 1
#define PALETTE_UNAVAILABLE 2

#define OBJECT_BUTTON(object) objectButtons[(object) + 1]
#define OBJECT_MARKER(object) objectButtons[(object) + 17]
#define OBJECT_CURSOR objectButtons[16]

/* Updates the object buttons for picking an object (chosenObject). Each
 * object's marker is shown while its rule 0 slot is used. An unused slot
 * gets animation 1; the others animation 0 and a palette: 1 for the
 * selected object unless `allowSelected`, 2 (unavailable) when
 * `checkFollowChain` is set and IsObjectFollowChainClear fails, when
 * rule 0 is unused and not `allowRule0Unused`, or when it is used and not
 * `allowRule0Used`; otherwise 0, and with `pickFirst` the first such
 * object becomes chosenObject when none is chosen. Then shows the object
 * cursor on chosenObject (sliding it there when `animate`) or hides it. */
extern "C" void UpdateObjectSelectorButtons(MicrogameEditor *editor, u8 animate, u8 pickFirst, u8 allowSelected,
                                            u8 allowRule0Used, u8 allowRule0Unused, u8 checkFollowChain) {
    int i;
    EditorControl *button;
    /* Holds the marker, and the button for an unused slot. */
    EditorControl *icon;
    i = 0;
    do {
        icon = &editor->OBJECT_MARKER(i);
        SetControlVisibility(icon, IsObjectRuleSlotUsed(*(u32 **)gSaveWriteRecord, i, 0));
        if (IsObjectSlotUsed((int)*(u32 **)gSaveWriteRecord, i) == 0) {
            icon = &editor->OBJECT_BUTTON(i);
            SetEntryAnimation(icon, 1, 0);
            FLAGS(icon)->unavailable = 1;
            ATTR(icon)->palette = PALETTE_NORMAL;
        } else if (allowSelected == 0 && i == editor->object) {
            button = &editor->OBJECT_BUTTON(i);
            SetEntryAnimation(button, 0, 0);
            FLAGS(button)->unavailable = 1;
            ATTR(button)->palette = PALETTE_SELECTED;
            ATTR(icon)->palette = PALETTE_SELECTED;
        } else if (checkFollowChain != 0 && IsObjectFollowChainClear(editor, editor->object, i) == 0) {
            button = &editor->OBJECT_BUTTON(i);
            SetEntryAnimation(button, 0, 0);
            FLAGS(button)->unavailable = 1;
            ATTR(button)->palette = PALETTE_UNAVAILABLE;
            ATTR(icon)->palette = PALETTE_UNAVAILABLE;
        } else if (allowRule0Unused == 0 && IsObjectRuleSlotUsed(*(u32 **)gSaveWriteRecord, i, 0) == 0) {
            button = &editor->OBJECT_BUTTON(i);
            SetEntryAnimation(button, 0, 0);
            FLAGS(button)->unavailable = 1;
            ATTR(button)->palette = PALETTE_UNAVAILABLE;
            ATTR(icon)->palette = PALETTE_UNAVAILABLE;
        } else if (allowRule0Used == 0 && IsObjectRuleSlotUsed(*(u32 **)gSaveWriteRecord, i, 0) != 0) {
            button = &editor->OBJECT_BUTTON(i);
            SetEntryAnimation(button, 0, 0);
            FLAGS(button)->unavailable = 1;
            ATTR(button)->palette = PALETTE_UNAVAILABLE;
            ATTR(icon)->palette = PALETTE_UNAVAILABLE;
        } else {
            button = &editor->OBJECT_BUTTON(i);
            SetEntryAnimation(button, 0, 0);
            FLAGS(button)->unavailable = 0;
            ATTR(button)->palette = PALETTE_NORMAL;
            ATTR(icon)->palette = PALETTE_NORMAL;
            if (pickFirst != 0 && editor->chosenObject == -1)
                editor->chosenObject = i;
        }
        i++;
    } while (i < EDITOR_OBJECTS);
    SetControlVisibility(&editor->OBJECT_CURSOR, editor->chosenObject != -1);
    int chosen = editor->chosenObject;
    if (chosen != -1) {
        if (animate != 0)
            MoveSpriteToObjectPos(&editor->OBJECT_CURSOR, &editor->OBJECT_BUTTON(chosen), 8, 4);
        else
            MoveControlToControl(&editor->OBJECT_CURSOR, &editor->OBJECT_BUTTON(chosen));
    }
}
