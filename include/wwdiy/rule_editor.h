// The microgame rule editor (overlay ov019), for C++ sources that take the
// scene as a byte pointer.
//
// The editor edits the rules of the microgame being made in place, in the
// loaded game data (CurrentGame + GAME_RULES, see SavedRules). The scene
// object is MicrogameEditor (wwdiy/microgame_editor.h); its states
// (EDITOR_OBJECT_RULE, EDITOR_RULE_ITEM, EDITOR_WIN_GROUP,
// EDITOR_WIN_CONDITION, ...) are enum MicrogameEditorState there.
#ifndef WWDIY_RULE_EDITOR_H
#define WWDIY_RULE_EDITOR_H
#include "wwdiy/microgame.h"
#include "wwdiy/microgame_editor.h"
#include "src/guided_codegen/usa/prompt_positions.h"

#define CurrentGame target_021cb850               // loaded microgame data
#define EditorCallbacks target_0220b5e0           // member callback table
#define RestartControlAnimation target_0200f274
#define SetPromptTextImmediate target_02039814
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define PositionEditorPanel target_02204278
#define IsObjectRuleSlotUsed target_02030a34
#define IsEditorRuleSet target_02030ad8
#define CopyRuleEntries target_0202f5a8
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define Messages target_021a2760
#define NoCallback target_020bfc00
extern "C" {
extern u8 *CurrentGame;
extern u8 EditorCallbacks[];
void RestartControlAnimation(u8 *, int), SetPromptTextImmediate(u8 *, int),
    MoveSpriteToObjectPos(u8 *, u8 *, int, int), SetEntryAnimation(u8 *, int, int),
    PositionEditorPanel(u8 *, MemberCallbackRecord);
int IsObjectRuleSlotUsed(u8 *game, int object, int rule),
    IsEditorRuleSet(u8 *game, int group);
SavedRule *CopyRuleEntries(SavedRule *, const SavedRule *);
}

// Editor scene fields: MicrogameEditor state.current, object, rule and item.
// They stay byte-offset accessors: going through the struct changes the
// register allocation of MoveEditorRuleEarlier and MoveEditorRuleLater.
static inline int &editorMode(u8 *scene) { return *(int *)(scene + 0x2b730); }
static inline int &selectedObject(u8 *scene) { return *(int *)(scene + 0x2b768); }
static inline int &selectedRule(u8 *scene) { return *(int *)(scene + 0x2b76c); }
static inline int &selectedItem(u8 *scene) { return *(int *)(scene + 0x2b808); }

// Scratch space for swapping two rule items.
struct EntryScratch {
    SavedCondition savedCondition;
    SavedAction savedAction;
};

// The rule being edited is worked on as a copy inside the scene, then
// written back to the game data.
static inline SavedRule *editingRule(u8 *scene) { return (SavedRule *)(scene + 0x2b770); }

// Rule items: conditions are items 0-5, actions items 6-11.
#define FIRST_ACTION_ITEM EDITOR_FIRST_ACTION_ITEM
#endif
