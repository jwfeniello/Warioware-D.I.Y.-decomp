/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveEditorScriptEntry ov019_021e94c8_usa_RemoveEditorScriptEntry
#define CopyEditorRecordToSlot target_021fd4e8
#define PositionEditorPanel_02204278 target_02204278
#define ClampInt_021e93b8 target_021e93b8
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define MoveControlToControl target_0200ef78
#define PlaySoundEffect target_02005ba4
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define LoadEditorModePanelTilemapA target_021f7d38
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshEditorRecordButtons target_021fae68
#define DrawMenuRowMessages_021f7188 target_021f7188
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshEditorSlotButtons target_021fccf0
#define RefreshEditorListEntryButtons target_021fd060
#define SetEditorPanelInputDisabled target_021e31d0
#define ClearAllObjectRules target_0203064c
#define SetAnimationActive target_0200ee2c
#define RemoveRuleTrigger target_0202dc20
#define RemoveRuleAction target_0202dd00
#define ClearRuleRow target_02030708
#define ClearObjectRule target_02030520
#define ClearObjectRuleEntry target_02030784
#define RefreshEditorObjectToolbar target_021fd5b0
/* NAMES END */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
struct Parent;
typedef void (Parent::*Binding)();
extern "C" {
extern Binding target_020bfc00;
extern u8 target_021cad24[];
void PlaySoundEffect(u8 *, int), PositionEditorPanel_02204278(u8 *, Binding);
void CopyEditorRecordToSlot(u8 *);
void DrawMenuRowMessages_021f6a54(u8 *);
void LoadEditorModePanelTilemapA(u8 *);
void RefreshObjectSlotEditButtons(u8 *);
void RefreshEditorRecordButtons(u8 *);
void DrawMenuRowMessages_021f7188(u8 *);
void LoadEditorMenuRowsTilemap(u8 *);
void RefreshEditorSlotButtons(u8 *);
void RefreshEditorListEntryButtons(u8 *);
void SetEditorPanelInputDisabled(u8 *, int);
void ClearAllObjectRules(u8 *, int);
void SetAnimationActive(u8 *, int);
void RemoveRuleTrigger(u8 *, int);
void RemoveRuleAction(u8 *, int);
void ClearRuleRow(u8 *, int);
void ClearObjectRule(u8 *, int, int);
void ClampInt_021e93b8(u8 *, int, int);
void target_021fbc8c(u8 *, int, int);
void ClearObjectRuleEntry(u8 *, int, int);
void RefreshEditorObjectToolbar(u8 *, int, int, int);
void target_021f1b0c(u8 *, int, int, int);
void target_021f33e4(u8 *, int, int, int);
void LoadEditorPanelTiles_Surface25A0(u8 *, int, int, int, int);
void MoveControlToControl(u8 *, u8 *);
}
struct Rule {
  u8 bytes[120];
};
struct Object {
  Rule rules[6];
};

extern "C" void RemoveEditorScriptEntry(u8 *s) {
  s32 mode;

  s32 remainingRules;
  s32 remainingActions;

  SetEditorPanelInputDisabled(s, 0);
  PlaySoundEffect(s + 0x29d8, 36);
  mode = *(s32 *)(s + 0x2B730);
  switch (mode) {
  case 0x0:
    ClearAllObjectRules((*(u8 **)(target_021cad24 + 0xb2c)), *(s32 *)(s + 0x2B768));
    PositionEditorPanel_02204278(s, target_020bfc00);
    RefreshEditorObjectToolbar(s, 1, 0, 0);
    return;
  case 0x1:
    ClearObjectRule((*(u8 **)(target_021cad24 + 0xb2c)), *(s32 *)(s + 0x2B768),
                    *(s32 *)(s + 0x2B76C));
    CopyEditorRecordToSlot(s);
    PositionEditorPanel_02204278(s, target_020bfc00);
    SetAnimationActive(s + 0x2F18, 0);
    DrawMenuRowMessages_021f6a54(s);
    LoadEditorModePanelTilemapA(s);
    RefreshObjectSlotEditButtons(s);
    return;
  case 0xD: {
    u8 *selected = ((Object *)((*(u8 **)(target_021cad24 + 0xb2c)) +
                               0xbb89))[(*(s32 *)(s + 0x2B768))]
                       .rules[(*(s32 *)(s + 0x2B76C))]
                       .bytes;
    if (*(volatile int *)(s + 0x2b808) < 6) {
      RemoveRuleTrigger(selected, *(s32 *)(s + 0x2B808));
    } else {
      RemoveRuleAction(selected, *(s32 *)(s + 0x2B808) - 6);
    }
  }
    CopyEditorRecordToSlot(s);
    *(s32 *)(s + 0x2B850) = *(s32 *)(s + 0x2B85C);
    target_021f1b0c(s, 0, 0x11, 1);
    *(s32 *)(s + 0x2B85C) = *(s32 *)(s + 0x2B850);
    ClampInt_021e93b8(s + 0x2B85C, 0,
                    *(s32 *)(s + 0x2B860) -
                        (*(s32 *)(s + 0x2B864) + *(s32 *)(s + 0x2B868)));
    *(s32 *)(s + 0x2B858) = *(s32 *)(s + 0x2B85C);
    remainingRules = *(s32 *)(s + 0x2B868);
    if (remainingRules != 0) {
      LoadEditorPanelTiles_Surface25A0(s, 0x17, 1, *(s32 *)(s + 0x2B858) + *(s32 *)(s + 0x2B864),
                      remainingRules);
    }
    *(s16 *)(s + 0x15472) = (s16)((0 - *(s32 *)(s + 0x2B858)) * 8);
    MoveControlToControl(s + 0x16650,
                    ((*(s32 *)(s + 0x2B808) * 0x170) + (s + 0x15510)));
    RefreshEditorRecordButtons(s);
    target_021fbc8c(s, 0, 0);
    return;
  case 0x40:
    ClearRuleRow((*(u8 **)(target_021cad24 + 0xb2c)), *(s32 *)(s + 0x2B76C));
    CopyEditorRecordToSlot(s);
    PositionEditorPanel_02204278(s, target_020bfc00);
    DrawMenuRowMessages_021f7188(s);
    LoadEditorMenuRowsTilemap(s);
    RefreshEditorSlotButtons(s);
    return;
  case 0x41:
    ClearObjectRuleEntry((*(u8 **)(target_021cad24 + 0xb2c)), *(s32 *)(s + 0x2B76C),
                    *(s32 *)(s + 0x2B808));
    CopyEditorRecordToSlot(s);
    *(s32 *)(s + 0x2B850) = *(s32 *)(s + 0x2B85C);
    target_021f33e4(s, 0, 0x11, 1);
    *(s32 *)(s + 0x2B85C) = *(s32 *)(s + 0x2B850);
    ClampInt_021e93b8(s + 0x2B85C, 0,
                    *(s32 *)(s + 0x2B860) -
                        (*(s32 *)(s + 0x2B864) + *(s32 *)(s + 0x2B868)));
    *(s32 *)(s + 0x2B858) = *(s32 *)(s + 0x2B85C);
    remainingActions = *(s32 *)(s + 0x2B868);
    if (remainingActions != 0) {
      LoadEditorPanelTiles_Surface25A0(s, 0x17, 1, *(s32 *)(s + 0x2B858) + *(s32 *)(s + 0x2B864),
                      remainingActions);
    }
    *(s16 *)(s + 0x15472) = (s16)((0 - *(s32 *)(s + 0x2B858)) * 8);
    MoveControlToControl(s + 0x16650,
                    ((*(s32 *)(s + 0x2B808) * 0x170) + (s + 0x15510)));
    RefreshEditorListEntryButtons(s);
    target_021fbc8c(s, 0, 0);
    return;
  }
}
