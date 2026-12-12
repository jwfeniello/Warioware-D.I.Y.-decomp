/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorRecordButtons ov019_021fae68_usa_RefreshEditorRecordButtons
#define SetAnimationActive target_0200ee2c
#define IsEditorFeatureUnlocked_ObjectRuleBits target_02206530
#define IsEditorFeatureUnlocked_RuleValue target_022065a0
#define SetEntryAnimation target_02011960
#define CountActiveRuleEntries_0202dde8 target_0202dde8
#define CountActiveRuleEntries target_0202de40
#define IsCurrentEditorCellType target_02206328
#define IsNextRuleSlotIndex target_02206380
#define IsEditorRuleValueTwo target_02206610
#define IsEditorRuleConditionSet target_02206654
/* NAMES END */
typedef unsigned char u8;
typedef int s32;
struct RecordPanel {
  u8 prefix[0x768];
  int object, slot;
  u8 gap[152];
  int action;
};
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c24;
void SetEntryAnimation(u8 *, int, int), SetAnimationActive(u8 *, int);
int CountActiveRuleEntries_0202dde8(u8 *), CountActiveRuleEntries(u8 *), IsCurrentEditorCellType(u8 *, int),
    IsNextRuleSlotIndex(u8 *, int), IsEditorFeatureUnlocked_ObjectRuleBits(u8 *, int, int, int),
    IsEditorRuleValueTwo(u8 *, int, int, int), IsEditorFeatureUnlocked_RuleValue(u8 *, int, int, int),
    IsEditorRuleConditionSet(u8 *, int, int, int);
}
struct FullRecordPanel {
  u8 prefix[0x2b000];
  RecordPanel state;
};

extern "C" void RefreshEditorRecordButtons(u8 *editor) {
  s32 canMoveActionForward;
  s32 canMoveActionBack;
  s32 enableActionOption;
  s32 enableAction;
  s32 canMoveForward;
  s32 canMoveBack;
  s32 enableSecond;
  s32 enableFirst;
  u8 *objectRecords;
  u8 *slotOffset;

  objectRecords = (((RecordPanel *)(editor + 0x2b000))->object * 0x2D0) +
                  (*(u8 **)(target_021cad24 + 0xb2c) + 0xBB89);
  slotOffset = objectRecords + ((RecordPanel *)(editor + 0x2b000))->slot * 0x78;
  SetEntryAnimation((editor + 0x4618), 0, 0);
  if ((s32)((RecordPanel *)(editor + 0x2b000))->action < 6) {
    if (IsCurrentEditorCellType(editor, ((RecordPanel *)(editor + 0x2b000))->action) !=
        0) {
      SetAnimationActive((editor + 0x3368), 0);
      SetAnimationActive((editor + 0x3648), 1);
      SetAnimationActive((editor + 0x4618), 0);
      SetAnimationActive((editor + 0x4788), 0);
      SetAnimationActive((editor + 0x48f8), 0);
      SetAnimationActive((editor + 0x4a68), 0);
    } else {
      if (IsEditorFeatureUnlocked_ObjectRuleBits(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                          ((RecordPanel *)(editor + 0x2b000))->slot,
                          ((RecordPanel *)(editor + 0x2b000))->action) == 0) {
        enableFirst = 1;
      } else {
        enableFirst = 0;
      }
      SetAnimationActive((editor + 0x3368), enableFirst);
      SetAnimationActive(
          (editor + 0x34d8),
          IsEditorFeatureUnlocked_ObjectRuleBits(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                          ((RecordPanel *)(editor + 0x2b000))->slot,
                          ((RecordPanel *)(editor + 0x2b000))->action));
      SetAnimationActive((editor + 0x3648), 0);
      if ((IsEditorRuleValueTwo(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                           ((RecordPanel *)(editor + 0x2b000))->slot,
                           ((RecordPanel *)(editor + 0x2b000))->action) != 0) ||
          ((IsEditorFeatureUnlocked_ObjectRuleBits(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                            ((RecordPanel *)(editor + 0x2b000))->slot,
                            ((RecordPanel *)(editor + 0x2b000))->action) ==
            0) &&
           (target_021a2c24 != 4) && (CountActiveRuleEntries_0202dde8(slotOffset) != 1))) {
        enableSecond = 1;
      } else {
        enableSecond = 0;
      }
      SetAnimationActive((editor + 0x4618), enableSecond);
      if ((IsEditorFeatureUnlocked_ObjectRuleBits(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                           ((RecordPanel *)(editor + 0x2b000))->slot,
                           ((RecordPanel *)(editor + 0x2b000))->action) == 0) &&
          (target_021a2c24 != 4) &&
          ((s32)((RecordPanel *)(editor + 0x2b000))->action >= 1)) {
        canMoveBack = 1;
      } else {
        canMoveBack = 0;
      }
      SetAnimationActive((editor + 0x4788), canMoveBack);
      if ((IsEditorFeatureUnlocked_ObjectRuleBits(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                           ((RecordPanel *)(editor + 0x2b000))->slot,
                           ((RecordPanel *)(editor + 0x2b000))->action) == 0) &&
          (target_021a2c24 != 4) &&
          ((s32)((RecordPanel *)(editor + 0x2b000))->action <=
           (s32)(CountActiveRuleEntries_0202dde8(slotOffset) - 2))) {
        canMoveForward = 1;
      } else {
        canMoveForward = 0;
      }
      SetAnimationActive((editor + 0x48f8), canMoveForward);
      SetAnimationActive((editor + 0x4a68), 0);
    }
  } else if (IsNextRuleSlotIndex(
                 editor, ((RecordPanel *)(editor + 0x2b000))->action) != 0) {
    SetAnimationActive((editor + 0x3368), 0);
    SetAnimationActive((editor + 0x3648), 1);
    SetAnimationActive((editor + 0x4618), 0);
    SetAnimationActive((editor + 0x4788), 0);
    SetAnimationActive((editor + 0x48f8), 0);
    SetAnimationActive((editor + 0x4a68), 0);
  } else {
    if (IsEditorFeatureUnlocked_RuleValue(editor,
                        (s32)((RecordPanel *)(editor + 0x2b000))->object,
                        (s32)((RecordPanel *)(editor + 0x2b000))->slot,
                        ((RecordPanel *)(editor + 0x2b000))->action - 6) == 0) {
      enableAction = 1;
    } else {
      enableAction = 0;
    }
    SetAnimationActive((editor + 0x3368), enableAction);
    SetAnimationActive(
        (editor + 0x34d8),
        IsEditorFeatureUnlocked_RuleValue(editor,
                        (s32)((RecordPanel *)(editor + 0x2b000))->object,
                        (s32)((RecordPanel *)(editor + 0x2b000))->slot,
                        ((RecordPanel *)(editor + 0x2b000))->action - 6));
    SetAnimationActive((editor + 0x3648), 0);
    if ((IsEditorRuleConditionSet(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                         ((RecordPanel *)(editor + 0x2b000))->slot,
                         (((RecordPanel *)(editor + 0x2b000))->action - 6)) !=
         0) ||
        ((IsEditorFeatureUnlocked_RuleValue(
              editor, (s32)((RecordPanel *)(editor + 0x2b000))->object,
              (s32)((RecordPanel *)(editor + 0x2b000))->slot,
              ((RecordPanel *)(editor + 0x2b000))->action - 6) == 0) &&
         (target_021a2c24 != 4) && (CountActiveRuleEntries(slotOffset) != 1))) {
      enableActionOption = 1;
    } else {
      enableActionOption = 0;
    }
    SetAnimationActive((editor + 0x4618), enableActionOption);
    if ((IsEditorFeatureUnlocked_RuleValue(
             editor, (s32)((RecordPanel *)(editor + 0x2b000))->object,
             (s32)((RecordPanel *)(editor + 0x2b000))->slot,
             ((RecordPanel *)(editor + 0x2b000))->action - 6) == 0) &&
        (target_021a2c24 != 4) &&
        ((s32)(((RecordPanel *)(editor + 0x2b000))->action - 6) >= 1)) {
      canMoveActionBack = 1;
    } else {
      canMoveActionBack = 0;
    }
    SetAnimationActive((editor + 0x4788), canMoveActionBack);
    if ((IsEditorFeatureUnlocked_RuleValue(
             editor, (s32)((RecordPanel *)(editor + 0x2b000))->object,
             (s32)((RecordPanel *)(editor + 0x2b000))->slot,
             ((RecordPanel *)(editor + 0x2b000))->action - 6) == 0) &&
        (target_021a2c24 != 4) &&
        ((s32)(((RecordPanel *)(editor + 0x2b000))->action - 6) <=
         (s32)(CountActiveRuleEntries(slotOffset) - 2))) {
      canMoveActionForward = 1;
    } else {
      canMoveActionForward = 0;
    }
    SetAnimationActive((editor + 0x48f8), canMoveActionForward);
    SetAnimationActive((editor + 0x4a68), 0);
  }
  SetEntryAnimation((editor + 0x16650), 0, 0);
}
