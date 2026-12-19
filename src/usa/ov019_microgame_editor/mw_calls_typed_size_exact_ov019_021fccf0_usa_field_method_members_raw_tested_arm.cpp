/* WarioWare D.I.Y., ARM946E-S. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshWinGroupToolbar ov019_021fccf0_usa_field_method_members_raw
#define SetMotionReverse target_0200ee2c
#define IsWinConditionGroupUsed target_02030ad8
#define IsWinConditionsLocked target_02206698
#define IsNewRuleLocked target_022063dc
#define SetEntryAnimation target_02011960
#define gSaveWriteRecord target_021cb850
#define PlaceDisplayObjectAt target_0200ef78
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* IsWinConditionGroupUsed(game, group): the win-condition group is used. */
extern "C" s32 IsWinConditionGroupUsed(s32 game, s32 group);
/* The lock tests return 1 when the part may NOT be edited: new or moved
 * groups (IsNewRuleLocked), win conditions at all
 * (IsWinConditionsLocked). */
extern "C" s32 IsNewRuleLocked(MicrogameEditor *);
extern "C" s32 IsWinConditionsLocked(MicrogameEditor *);
extern "C" s32 gSaveWriteRecord;  /* CurrentGame: the game being edited */
extern "C" void SetMotionReverse(EditorControl *, s32);
extern "C" void PlaceDisplayObjectAt(EditorControl *, EditorControl *);
extern "C" void SetEntryAnimation(EditorControl *, s32, s32);

/* SetControlVisibility (0200ea20), called as a member function. The code
 * is the same as a free call, but the relocation names this mangled member
 * (Object_0200ea20::method_0200ea20), so the names must stay. */
struct Object_0200ea20 {
    void method_0200ea20(s32 visible);
};

/* EditorControl.inputFlags bit 0 (CONTROL_ENABLED) as a bit-field: the
 * mask form compiles differently. */
struct EnabledBit {
    u8 enabled : 1;
};

#define TOOLBAR(i) controls2AC8[i]
#define WIN_GROUPS 6
#define LAST_WIN_GROUP 5
#define GROUP_CURSOR ruleButtons[6]

/* Updates the toolbar for the selected win-condition group (`rule`).
 * Enables toolbar [2]. [3] is active when the group is used; [6] (edit)
 * when it is used and win conditions are not locked, [8] (probably add)
 * when it is unused and not locked, [19] (probably remove) like [6]; [7]
 * and [9] inactive. When new groups are not locked: [20] (move earlier)
 * when it is not the first and it or the one before is used, [21] (move
 * later) when it is not the last and it or the one after is used, [22]
 * (probably duplicate into the next slot) when it is used and the next is
 * not. When win conditions are locked, [3] is inactive unless a used
 * group is selected: an unused selection moves to the first used group
 * (the cursor hidden if there is none), and [3] and [7] (locked) become
 * active. Resets the cursor's animation. */
extern "C" void RefreshWinGroupToolbar(MicrogameEditor *editor)
{
    s32 game;
    s32 unused;
    s32 used;
    s32 canMoveEarlier;
    s32 canMoveLater;
    s32 canDuplicate;
    s32 i;

    ((EnabledBit *)&editor->TOOLBAR(2).inputFlags)->enabled = 1;
    s32 &g = gSaveWriteRecord;
    game = g;
    unused = IsWinConditionGroupUsed(game, editor->rule) == 0;
    used = unused == 0;
    SetMotionReverse(&editor->TOOLBAR(3), used);
    SetMotionReverse(&editor->TOOLBAR(6), used && IsWinConditionsLocked(editor) == 0);
    SetMotionReverse(&editor->TOOLBAR(7), 0);
    SetMotionReverse(&editor->TOOLBAR(8), unused && IsWinConditionsLocked(editor) == 0);
    SetMotionReverse(&editor->TOOLBAR(9), 0);
    SetMotionReverse(&editor->TOOLBAR(19), used && IsWinConditionsLocked(editor) == 0);

    canMoveEarlier = 0;
    if (editor->rule >= 1 &&
        (IsWinConditionGroupUsed(game, editor->rule) != 0 || IsWinConditionGroupUsed(game, editor->rule - 1) != 0)) {
        canMoveEarlier = 1;
    }
    canMoveLater = 0;
    if (editor->rule <= LAST_WIN_GROUP - 1 &&
        (IsWinConditionGroupUsed(game, editor->rule) != 0 || IsWinConditionGroupUsed(game, editor->rule + 1) != 0)) {
        canMoveLater = 1;
    }
    canDuplicate = 0;
    if (editor->rule <= LAST_WIN_GROUP - 1 && IsWinConditionGroupUsed(game, editor->rule) != 0 &&
        IsWinConditionGroupUsed(game, editor->rule + 1) == 0) {
        canDuplicate = 1;
    }
    SetMotionReverse(&editor->TOOLBAR(20), IsNewRuleLocked(editor) == 0 && canMoveEarlier);
    SetMotionReverse(&editor->TOOLBAR(21), IsNewRuleLocked(editor) == 0 && canMoveLater);
    SetMotionReverse(&editor->TOOLBAR(22), IsNewRuleLocked(editor) == 0 && canDuplicate);
    SetEntryAnimation(&editor->TOOLBAR(19), 0, 0);

    if (IsWinConditionsLocked(editor) != 0) {
        SetMotionReverse(&editor->TOOLBAR(3), 0);
        if (IsWinConditionGroupUsed(g, editor->rule) == 0) {
            ((Object_0200ea20 *)&editor->GROUP_CURSOR)->method_0200ea20(0);
            for (i = 0; i < WIN_GROUPS; i++) {
                if (IsWinConditionGroupUsed(g, i) != 0) {
                    editor->rule = i;
                    SetMotionReverse(&editor->TOOLBAR(7), 1);
                    ((Object_0200ea20 *)&editor->GROUP_CURSOR)->method_0200ea20(1);
                    PlaceDisplayObjectAt(&editor->GROUP_CURSOR, &editor->ruleButtons[editor->rule]);
                    SetMotionReverse(&editor->TOOLBAR(3), 1);
                    break;
                }
            }
        } else {
            SetMotionReverse(&editor->TOOLBAR(7), 1);
            SetMotionReverse(&editor->TOOLBAR(3), 1);
        }
    }
    SetEntryAnimation(&editor->GROUP_CURSOR, 0, 0);
}
