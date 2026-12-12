/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitEditorActionChanges ov019_021e630c_usa_CommitEditorActionChanges
#define WriteRuleBits target_0202d610
#define CallWriteRuleBits target_0202d684
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define gNoCallback target_020bfc00
#define PositionEditorPanel_0220421c target_0220421c
#define SetAnimationActive target_0200ee2c
#define StoreEditingRule target_021fd558
#define InvalidateEditorListItems target_021fc764
#define ClearEditorControlsDirtyFlag target_022036c0
#define GetObjectArtFrameCount target_02031458
#define ActivateButtonAndPlaySound target_02037bd4
#define ReleaseHandle_0208c230 target_0208c230
#define GetEditorModePanel target_022059e8
#define gSaveManagerHigh target_021cad24
#define StopSoundHandle_02005be0 target_02005be0
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ResetEditorIdleTimer target_02039d3c
#define SuspendEditorPanelControls target_021e4714
#define AnimateEditorSlotControlMove target_021fd270
#define ClearEditorActionHighlights target_021fd344
#define SetupActionPanelSlide target_02202f80
#define SetupScrolledPanelSlideA target_02203014
#define GetEditorToolbarOffset target_02203634
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef int s32;
/* The edited game, read from data_021cad24 + 0xB2C as the retail
 * relocation does (the same word as CurrentGame, 021cb850). */
#define EDITED_GAME (*(s32 *)((u8 *)&gSaveManagerHigh + 0xB2C))
#include "wwdiy/microgame_editor.h"
#define SCENE ((MicrogameEditor *)editor)
/* Byte offset of a MicrogameEditor member. objectInfoPanel is addressed as
 * editor + offset in each call; &SCENE->objectInfoPanel compiles
 * differently (the address is kept in a register). */
#define SCENE_OFFSET(member) ((int)&((MicrogameEditor *)0)->member)
extern "C" {
extern MemberCallbackRecord gNoCallback;
int StopSoundHandle_02005be0(u8 *, int);
int SetAnimationActive(u8 *, int);
int SetAnimationCallback(u8 *, int, MemberCallbackRecord);
int MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int);
void WriteRuleBits(void *, int, int, int);
int CallWriteRuleBits(void *, int, int, int);
int ReadRuleBits(void *, int, int);
int GetObjectArtFrameCount(int, int, int);
int ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int);
int ResetEditorIdleTimer(u8 *);
int ReleaseHandle_0208c230(u8 *, int);
extern int gSaveManagerHigh;
int ClampUnsigned_021e389c(int, int, int);
int SuspendEditorPanelControls(u8 *, u8 *);
int InvalidateEditorListItems(u8 *);
int AnimateEditorSlotControlMove(u8 *, int, int);
int ClearEditorActionHighlights(u8 *);
int StoreEditingRule(u8 *);
int SetupActionPanelSlide(u8 *, u8 *);
int SetupScrolledPanelSlideA(u8 *, u8 *);
int GetEditorToolbarOffset(u8 *);
int ClearEditorControlsDirtyFlag(u8 *);
int PositionEditorPanel_0220421c(u8 *, MemberCallbackRecord);
u8 *GetEditorModePanel(u8 *);
}
/* The editing fields of MicrogameEditor (0x2B730-0x2B835), seen from
 * editor + 0x2B000. The retail code addresses them from that base; going
 * through MicrogameEditor compiles differently. Names follow
 * wwdiy/microgame_editor.h; the header's pads are named here after their
 * use in this function. */
struct EditorActionState {
  u8 gap0[0x730];
  s32 state;                /* 0x2B730 state.current */
  u8 gap734[0x768 - 0x734];
  s32 object;               /* 0x2B768 */
  u8 gap76C[0x7E8 - 0x76C];
  s32 conditionIndex;       /* 0x2B7E8 */
  s32 actionIndex;          /* 0x2B7EC */
  u8 newRule;      /* 0x2B7F0 */
  u8 gap7F1[3];
  s32 previewArt;         /* 0x2B7F4 */
  s32 option;               /* 0x2B7F8 */
  s32 artSpeed;               /* 0x2B7FC */
  s16 savedLeft;            /* 0x2B800 savedArea */
  s16 savedTop;
  s16 savedRight;
  s16 savedBottom;
  u8 gap808[4];             /* 0x2B808 item */
  s32 pickedKind;           /* 0x2B80C pickedOption: the kind picked in a grid (stored + 1) or another option */
  s32 pickedValue;          /* 0x2B810 pickedValue: the value picked for most arguments */
  s32 chosenObject;         /* 0x2B814 */
  s32 chosenArt;            /* 0x2B818 */
  s32 angle;                /* 0x2B81C */
  s32 chosenSpeed;         /* 0x2B820 chosenSpeed */
  u8 gap824[0x82E - 0x824];
  s16 areaLeft;             /* 0x2B82E */
  s16 areaTop;
  s16 areaRight;
  s16 areaBottom;
};
#define ED ((EditorActionState *)(editor + 0x2b000))

/* The OK button of a set-up panel. First it closes the panel the way the
 * state needs (the list views suspend their controls; the edit states
 * 12, 28, 63 and 68 slide the mode panel back; others slide the action
 * panel), stops sound29E0 and deactivates sceneControlC84. Then it writes
 * the values picked on the panel into the copy of the rule being edited
 * (editingRule, or editingWinGroup in states 66 and 67) with
 * WriteRuleBits(entry, first bit, bit count, value); the bit fields are
 * those of DecodeMicrogameRulesAndInitializeObjects. Where a changed value
 * matters it sets actionChanged. States 12, 63 and 68, and 28 when
 * newRule is clear, store the edited copies back into the game
 * (StoreEditingRule). Finally it slides previewPanel to y 147 in
 * most states (12, 28, 63 and 68 also redraw the list items),
 * deactivates toolbar controls 13 and 14 (and 16-18 after states 12, 28,
 * 63 and 68), slides objectInfoPanel off the right edge after an object
 * argument, and resets the idle timer. State 3 also makes the chosen art
 * the art the preview draws (previewArt). */
extern "C" void CommitEditorActionChanges(u8 *editor,
                                          u8 *panel) {
  s32 state;
  s32 conditionIndex;
  s32 state2;
  s32 state3;
  s32 state4;
  s32 actionOffset;
  s32 mode;
  u8 *winGroup;
  u8 *nextControl;
  u8 *actions;
  u8 *condition;

  state = ED->state;
  switch (state) {
  case EDITOR_WIN_CONDITION:
  case EDITOR_RULE_ITEM:
    SuspendEditorPanelControls(editor, panel);
    break;
  case 0x1D:
    SCENE->control.flags = (u8)(SCENE->control.flags | CONTROL_BUSY);
    break;
  case EDITOR_EDIT_WIN_CONDITION:
  case EDITOR_EDIT_ACTION:
  case EDITOR_EDIT_CONDITION:
  case 0xC:
    ActivateButtonAndPlaySound(editor, panel, 0, 1, 0);
    SCENE->control.flags = (u8)(SCENE->control.flags | CONTROL_BUSY);
    SetupScrolledPanelSlideA(editor, GetEditorModePanel(editor));
    break;
  default:
    ActivateButtonAndPlaySound(editor, panel, 0, 1, 0);
    SCENE->control.flags = (u8)(SCENE->control.flags | CONTROL_BUSY);
    nextControl = GetEditorModePanel(editor);
    if (nextControl != 0) {
      SetupActionPanelSlide(editor, nextControl);
    }
    break;
  }
  StopSoundHandle_02005be0(SCENE->sound29E0, 0);
  SetAnimationActive((u8 *)&SCENE->sceneControlC84, 0);
  mode = ED->state;
  actionOffset = ED->actionIndex * 0xC;
  conditionIndex = ED->conditionIndex;
  condition = (u8 *)&SCENE->editingRule.conditions[conditionIndex];
  actions = (u8 *)SCENE->editingRule.actions;
  winGroup = (u8 *)&SCENE->editingWinGroup;
  switch (mode) {
  default:
    break;
  case 0x3:
    WriteRuleBits(actions + actionOffset, 0xC, 8, ED->chosenArt);
    ED->previewArt =
        (s32)ED->chosenArt;
    /* State 3 falls into the code of state 4 when the art test passes:
     * the case label sits inside the if, as the retail code is laid out.
     * Both write the option and artSpeed, step to the next action and make
     * it kind 7. */
    if (GetObjectArtFrameCount(EDITED_GAME, ED->object, ED->chosenArt) == 1) {
    case 0x4: {
      WriteRuleBits(
          (editor + SCENE_OFFSET(editingRule.actions) +
           (ED->actionIndex) * 12),
          20, 8, ED->option);
      EditorActionState *view = ED;
      int current = ED->actionIndex;
      u8 *action = editor + SCENE_OFFSET(editingRule.actions) + current * 12;
      int value = ED->artSpeed;
      WriteRuleBits(action, 28, 8,
                      (view->actionIndex = current + 1, value));
      WriteRuleBits(
          (editor + SCENE_OFFSET(editingRule.actions) +
           (ED->actionIndex) * 12),
          0, 4, 7);
    }
    }
    break;
  case 0x6:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(actions + actionOffset, 7, 3), 0,
                        1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(actions + actionOffset, 7, 3, ED->pickedValue);
    break;
  case 0x5:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(actions + actionOffset, 4, 3), 0,
                        1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(actions + actionOffset, 4, 3, ED->pickedValue);
    break;
  case 0x7:
    WriteRuleBits(actions + actionOffset, 0xA, 3, ED->pickedValue);
    break;
  case 0x8:
  case 0x9:
  case 0xB:
    CallWriteRuleBits(actions + actionOffset, 0x11, 0xA, ED->areaLeft);
    CallWriteRuleBits(actions + actionOffset, 0x1B, 0xA, ED->areaTop);
    CallWriteRuleBits(actions + actionOffset, 0x25, 0xA, ED->areaRight);
    CallWriteRuleBits(actions + actionOffset, 0x2F, 0xA, ED->areaBottom);
    ED->savedLeft =
        (s16)ED->areaLeft;
    ED->savedTop =
        (s16)ED->areaTop;
    ED->savedRight =
        (s16)ED->areaRight;
    ED->savedBottom =
        (s16)ED->areaBottom;
    break;
  case 0xA:
    WriteRuleBits(actions + actionOffset, 0xD, 4, ED->chosenObject);
    break;
  case 0xC:
    StoreEditingRule(editor);
    break;
  case 0xE:
    if ((ED->pickedKind + 1) !=
        ClampUnsigned_021e389c(ReadRuleBits(condition, 0, 4), 0, 6)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(condition, 0, 4, ED->pickedKind + 1);
    break;
  case 0xF:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(condition, 4, 2), 0, 1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(condition, 4, 2, ED->pickedValue);
    break;
  case 0x10:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(condition, 4, 8), 0, 1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(condition, 4, 8, ED->pickedValue);
    break;
  case 0x11:
    CallWriteRuleBits(condition, 0xC, 8, ED->areaLeft);
    CallWriteRuleBits(condition, 0x14, 8, ED->areaRight);
    break;
  case 0x12:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(condition, 4, 2), 0, 1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(condition, 4, 2, ED->pickedValue);
    break;
  case 0x13:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(condition, 0x32, 2), 0, 1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(condition, 0x32, 2, ED->pickedValue);
    break;
  case 0x14:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(condition, 0x32, 2), 0, 1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(condition, 0x32, 2, ED->pickedValue);
    break;
  case 0x15:
    WriteRuleBits(condition, 6, 4, ED->chosenObject);
    break;
  case 0x16:
    CallWriteRuleBits(condition, 0xA, 0xA, ED->areaLeft);
    CallWriteRuleBits(condition, 0x14, 0xA, ED->areaTop);
    CallWriteRuleBits(condition, 0x1E, 0xA, ED->areaRight);
    CallWriteRuleBits(condition, 0x28, 0xA, ED->areaBottom);
    break;
  case 0x17:
    WriteRuleBits(condition, 0xC, 4, ED->chosenObject);
    break;
  case 0x18:
    WriteRuleBits(condition, 0x10, 8, ED->pickedValue);
    break;
  case 0x19:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(condition, 4, 8), 0, 1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(condition, 4, 8, ED->pickedValue);
    break;
  case 0x1A:
    WriteRuleBits(condition, 0xC, 8, ED->chosenArt);
    break;
  case 0x1B:
    if (ED->pickedKind !=
        ClampUnsigned_021e389c(ReadRuleBits(condition, 4, 8), 0, 5)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(condition, 4, 8, ED->pickedKind);
    break;
  case 0x1C:
    ED->actionIndex = 0;
    if (ED->newRule == 0) {
      StoreEditingRule(editor);
    }
    break;
  case 0x1E:
    if ((ED->pickedKind + 1) !=
        ClampUnsigned_021e389c(ReadRuleBits(actions + actionOffset, 0, 4), 0,
                        7)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(actions + actionOffset, 0, 4, ED->pickedKind + 1);
    break;
  case 0x1F:
    if (ED->pickedKind !=
        ClampUnsigned_021e389c(ReadRuleBits(actions + actionOffset, 4, 4), 0,
                        5)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(actions + actionOffset, 4, 4, ED->pickedKind);
    break;
  case 0x20:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(actions + actionOffset, 8, 2), 0,
                        1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(actions + actionOffset, 8, 2, ED->pickedValue);
    break;
  case 0x21:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(actions + actionOffset, 0xA, 2), 0, 1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(actions + actionOffset, 0xA, 2, ED->pickedValue);
    break;
  case 0x22:
    CallWriteRuleBits(actions + actionOffset, 0x10, 0xA, ED->areaLeft);
    CallWriteRuleBits(actions + actionOffset, 0x1A, 0xA, ED->areaTop);
    break;
  case 0x23:
    WriteRuleBits(actions + actionOffset, 0xC, 4, ED->chosenObject);
    break;
  case 0x24:
    CallWriteRuleBits(actions + actionOffset, 0x10, 0xA, ED->areaLeft);
    CallWriteRuleBits(actions + actionOffset, 0x1A, 0xA, ED->areaTop);
    break;
  case 0x25:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(actions + actionOffset, 0x24, 2), 0, 2)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(actions + actionOffset, 0x24, 2, ED->pickedValue);
    break;
  case 0x26:
    CallWriteRuleBits(actions + actionOffset, 0x26, 0xA, ED->areaLeft);
    CallWriteRuleBits(actions + actionOffset, 0x30, 0xA, ED->areaTop);
    break;
  case 0x27:
    WriteRuleBits(actions + actionOffset, 0x3A, 4, ED->angle);
    break;
  case 0x28:
    WriteRuleBits(actions + actionOffset, 0x3E, 3, ED->chosenSpeed);
    break;
  case 0x29:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(actions + actionOffset, 8, 4), 0,
                        1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(actions + actionOffset, 8, 4, ED->pickedValue);
    break;
  case 0x2A:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(actions + actionOffset, 0xC, 3), 0, 1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(actions + actionOffset, 0xC, 3, ED->pickedValue);
    break;
  case 0x2B:
    WriteRuleBits(actions + actionOffset, 0xF, 3, ED->pickedValue);
    break;
  case 0x2C:
  case 0x2D:
  case 0x2F:
    CallWriteRuleBits(actions + actionOffset, 0x16, 0xA, ED->areaLeft);
    CallWriteRuleBits(actions + actionOffset, 0x20, 0xA, ED->areaTop);
    CallWriteRuleBits(actions + actionOffset, 0x2A, 0xA, ED->areaRight);
    CallWriteRuleBits(actions + actionOffset, 0x34, 0xA, ED->areaBottom);
    break;
  case 0x2E:
    WriteRuleBits(actions + actionOffset, 0x12, 4, ED->chosenObject);
    break;
  case 0x30:
    WriteRuleBits(actions + actionOffset, 8, 4, ED->chosenObject);
    break;
  case 0x31:
    WriteRuleBits(actions + actionOffset, 8, 4, ED->pickedKind);
    break;
  case 0x32:
    WriteRuleBits(actions + actionOffset, 0xC, 3, ED->pickedValue);
    break;
  case 0x33:
    CallWriteRuleBits(actions + actionOffset, 0xF, 0xA, ED->areaLeft);
    CallWriteRuleBits(actions + actionOffset, 0x19, 0xA, ED->areaTop);
    CallWriteRuleBits(actions + actionOffset, 0x23, 0xA, ED->areaRight);
    CallWriteRuleBits(actions + actionOffset, 0x2D, 0xA, ED->areaBottom);
    break;
  case 0x34:
    WriteRuleBits(actions + actionOffset, 0x37, 3, ED->chosenSpeed);
    break;
  case 0x35:
    WriteRuleBits(actions + actionOffset, 8, 4, ED->chosenObject);
    break;
  case 0x36:
    CallWriteRuleBits(actions + actionOffset, 0xC, 0xA, ED->areaLeft);
    CallWriteRuleBits(actions + actionOffset, 0x16, 0xA, ED->areaTop);
    break;
  case 0x37:
    WriteRuleBits(actions + actionOffset, 0x20, 0xA, ED->chosenSpeed);
    break;
  case 0x38:
    WriteRuleBits(actions + actionOffset, 4, 8, ED->pickedValue);
    break;
  case 0x39:
    if (ED->pickedValue !=
        ClampUnsigned_021e389c(ReadRuleBits(actions + actionOffset, 4, 8), 0,
                        1)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(actions + actionOffset, 4, 8, ED->pickedValue);
    break;
  case 0x3A:
    WriteRuleBits(actions + actionOffset, 0xC, 8, ED->chosenArt);
    if (GetObjectArtFrameCount(EDITED_GAME, ED->object, ED->chosenArt) == 1) {
    case 0x3B:
      WriteRuleBits(actions + actionOffset, 0x14, 8, ED->option);
      WriteRuleBits(actions + actionOffset, 0x1C, 8, ED->artSpeed);
    }
    break;
  case 0x3C:
    if (ED->pickedKind !=
        ClampUnsigned_021e389c(ReadRuleBits(actions + actionOffset, 4, 8), 0,
                        7)) {
      SCENE->actionChanged = 1;
    }
    WriteRuleBits(actions + actionOffset, 4, 8, ED->pickedKind);
    break;
  case 0x3D:
    WriteRuleBits(actions + actionOffset, 0xC, 8, ED->pickedKind);
    break;
  case 0x3E:
    WriteRuleBits(actions + actionOffset, 4, 8, ED->pickedKind);
    break;
  case 0x3F:
    StoreEditingRule(editor);
    break;
  case 0x44:
    StoreEditingRule(editor);
    break;
  case 0x42:
    WriteRuleBits(winGroup + conditionIndex, 4, 4, ED->chosenObject);
    break;
  case 0x43:
    WriteRuleBits(winGroup + conditionIndex, 0, 4, ED->pickedValue + 1);
    break;
  }
  state2 = ED->state;
  switch (state2) {
  default:
    break;
  case 0x4:
  case 0x7:
  case 0xE:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x1A:
  case 0x1B:
  case 0x1D:
  case 0x1E:
  case 0x1F:
  case 0x20:
  case 0x21:
  case 0x22:
  case 0x24:
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x28:
  case 0x29:
  case 0x2A:
  case 0x2B:
  case 0x2C:
  case 0x2D:
  case 0x2F:
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
  case 0x3B:
  case 0x3D:
  case 0x3E:
  case 0x43:
    PositionEditorPanel_0220421c(editor, gNoCallback);
    break;
  case 0x3:
  case 0x3A:
    PositionEditorPanel_0220421c(editor, gNoCallback);
    break;
  case 0x5:
    PositionEditorPanel_0220421c(editor, gNoCallback);
    break;
  case 0x6:
    PositionEditorPanel_0220421c(editor, gNoCallback);
    break;
  case 0xC:
  case 0x3F:
    PositionEditorPanel_0220421c(editor, gNoCallback);
    ClearEditorActionHighlights(editor);
    ClearEditorControlsDirtyFlag(editor);
    InvalidateEditorListItems(editor);
    ReleaseHandle_0208c230(SCENE->sound29E8, 8);
    break;
  case 0x44:
    PositionEditorPanel_0220421c(editor, gNoCallback);
    ClearEditorControlsDirtyFlag(editor);
    InvalidateEditorListItems(editor);
    break;
  case 0x1C:
    PositionEditorPanel_0220421c(editor, gNoCallback);
    InvalidateEditorListItems(editor);
    if (ED->newRule == 0) {
      ClearEditorControlsDirtyFlag(editor);
      SCENE->controlsEDB0[2].inputFlags =
          (u8)(SCENE->controlsEDB0[2].inputFlags & ~CONTROL_ENABLED);
      AnimateEditorSlotControlMove(editor, 1, 3);
      SCENE->controlsEDB0[1].inputFlags =
          (u8)(SCENE->controlsEDB0[1].inputFlags & ~CONTROL_ENABLED);
      ReleaseHandle_0208c230(SCENE->sound29E8, 8);
    }
    break;
  case 0xF:
    PositionEditorPanel_0220421c(editor, gNoCallback);
    break;
  }
  state3 = ED->state;
  switch (state3) {
  case 12:
  case 28:
  case 63:
  case 68:
    SetAnimationActive((u8 *)&SCENE->controls2AC8[16], 0);
    SetAnimationActive((u8 *)&SCENE->controls2AC8[17], 0);
    SetAnimationActive((u8 *)&SCENE->controls2AC8[18], 0);
  }
  SetAnimationActive((u8 *)&SCENE->controls2AC8[13], 0);
  SetAnimationActive((u8 *)&SCENE->controls2AC8[14], 0);
  state4 = ED->state;
  switch (state4) {
  case 46:
  case 0x15:
  case 0x17:

  case 0x42:
  case 0x35:
  case 0x30:
  case 0x23:
  case 0xA:
    MoveWidgetToAbsolutePositionAlt(editor + SCENE_OFFSET(objectInfoPanel), 0x100, GetEditorToolbarOffset(editor), 8, 4);
    SetAnimationCallback(editor + SCENE_OFFSET(objectInfoPanel), 0, gNoCallback);
    break;
  }
  ResetEditorIdleTimer(editor);
}
