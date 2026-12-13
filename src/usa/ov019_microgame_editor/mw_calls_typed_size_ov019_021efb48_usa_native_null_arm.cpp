/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorRuleListPanels ov019_021efb48_usa_native_null
#define PositionEditorPanel_02204278 target_02204278
#define PositionEditorPanel_022041c0 target_022041c0_a2
#define gSaveManagerHigh target_021cad24
#define IsObjectRuleSlotUsed target_02030a34
#define IsEditorRuleSet target_02030ad8
#define ShowRuleTextPage target_02203818
#define ShowWinGroupTextPage target_02203fc4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" s32 gSaveManagerHigh;
extern "C" s32 IsObjectRuleSlotUsed(void *game, s32 object, s32 rule);
extern "C" s32 IsEditorRuleSet(s32 game, s32 group);
extern "C" void  PositionEditorPanel_022041c0(MicrogameEditor *, Callback);
extern "C" void ShowRuleTextPage(MicrogameEditor *);
extern "C" void ShowWinGroupTextPage(MicrogameEditor *);
extern "C" void PositionEditorPanel_02204278(MicrogameEditor *, Callback);

/* The game being edited (data_021cad24 + 0xB2C, CurrentGame). */
#define EDITED_GAME (*(s32 *)((u8 *)&gSaveManagerHigh + 0xB2C))

/* Runs when the rule list panel has arrived: ends the panel transition
 * (clears CONTROL_BUSY), clears `panel`'s callbacks with null member
 * pointers and, for a used rule (EDITOR_OBJECT_RULE), places the list
 * and moves the set-up panel with PositionEditorPanel_022041c0; for a
 * set win-condition group (EDITOR_WIN_GROUP) places the selection list.
 * Otherwise (an empty slot) it slides the set-up panel off
 * (PositionEditorPanel_02204278). Both use no callback. */
extern "C" void ShowEditorRuleListPanels(MicrogameEditor *editor, EditorPanel *panel) {
    s32 state;

    editor->control.flags = (u8) (editor->control.flags & ~CONTROL_BUSY);
    *(Callback *)&panel->onUpdate = 0;
    *(Callback *)&panel->onFinish = 0;
    state = editor->state.current;
    switch (state) {
    case EDITOR_OBJECT_RULE:
        if (IsObjectRuleSlotUsed((void *) EDITED_GAME, editor->object, editor->rule) != 0) {
            ShowRuleTextPage(editor);
            PositionEditorPanel_022041c0(editor, static_cast<Callback>(0));
            return;
        }
        PositionEditorPanel_02204278(editor, static_cast<Callback>(0));
        return;
    case EDITOR_WIN_GROUP:
        if (IsEditorRuleSet(EDITED_GAME, editor->rule) != 0) {
            ShowWinGroupTextPage(editor);
            return;
        }
        PositionEditorPanel_02204278(editor, static_cast<Callback>(0));
        return;
    }
}
