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
void target_02011960(u8 *, int, int), target_0200ee2c(u8 *, int);
int target_0202dde8(u8 *), target_0202de40(u8 *), target_02206328(u8 *, int),
    target_02206380(u8 *, int), target_02206530(u8 *, int, int, int),
    target_02206610(u8 *, int, int, int), target_022065a0(u8 *, int, int, int),
    target_02206654(u8 *, int, int, int);
}
struct FullRecordPanel {
  u8 prefix[0x2b000];
  RecordPanel state;
};

extern "C" void ov019_021fae68_usa_RefreshEditorRecordButtons(u8 *editor) {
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
  target_02011960((editor + 0x4618), 0, 0);
  if ((s32)((RecordPanel *)(editor + 0x2b000))->action < 6) {
    if (target_02206328(editor, ((RecordPanel *)(editor + 0x2b000))->action) !=
        0) {
      target_0200ee2c((editor + 0x3368), 0);
      target_0200ee2c((editor + 0x3648), 1);
      target_0200ee2c((editor + 0x4618), 0);
      target_0200ee2c((editor + 0x4788), 0);
      target_0200ee2c((editor + 0x48f8), 0);
      target_0200ee2c((editor + 0x4a68), 0);
    } else {
      if (target_02206530(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                          ((RecordPanel *)(editor + 0x2b000))->slot,
                          ((RecordPanel *)(editor + 0x2b000))->action) == 0) {
        enableFirst = 1;
      } else {
        enableFirst = 0;
      }
      target_0200ee2c((editor + 0x3368), enableFirst);
      target_0200ee2c(
          (editor + 0x34d8),
          target_02206530(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                          ((RecordPanel *)(editor + 0x2b000))->slot,
                          ((RecordPanel *)(editor + 0x2b000))->action));
      target_0200ee2c((editor + 0x3648), 0);
      if ((target_02206610(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                           ((RecordPanel *)(editor + 0x2b000))->slot,
                           ((RecordPanel *)(editor + 0x2b000))->action) != 0) ||
          ((target_02206530(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                            ((RecordPanel *)(editor + 0x2b000))->slot,
                            ((RecordPanel *)(editor + 0x2b000))->action) ==
            0) &&
           (target_021a2c24 != 4) && (target_0202dde8(slotOffset) != 1))) {
        enableSecond = 1;
      } else {
        enableSecond = 0;
      }
      target_0200ee2c((editor + 0x4618), enableSecond);
      if ((target_02206530(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                           ((RecordPanel *)(editor + 0x2b000))->slot,
                           ((RecordPanel *)(editor + 0x2b000))->action) == 0) &&
          (target_021a2c24 != 4) &&
          ((s32)((RecordPanel *)(editor + 0x2b000))->action >= 1)) {
        canMoveBack = 1;
      } else {
        canMoveBack = 0;
      }
      target_0200ee2c((editor + 0x4788), canMoveBack);
      if ((target_02206530(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                           ((RecordPanel *)(editor + 0x2b000))->slot,
                           ((RecordPanel *)(editor + 0x2b000))->action) == 0) &&
          (target_021a2c24 != 4) &&
          ((s32)((RecordPanel *)(editor + 0x2b000))->action <=
           (s32)(target_0202dde8(slotOffset) - 2))) {
        canMoveForward = 1;
      } else {
        canMoveForward = 0;
      }
      target_0200ee2c((editor + 0x48f8), canMoveForward);
      target_0200ee2c((editor + 0x4a68), 0);
    }
  } else if (target_02206380(
                 editor, ((RecordPanel *)(editor + 0x2b000))->action) != 0) {
    target_0200ee2c((editor + 0x3368), 0);
    target_0200ee2c((editor + 0x3648), 1);
    target_0200ee2c((editor + 0x4618), 0);
    target_0200ee2c((editor + 0x4788), 0);
    target_0200ee2c((editor + 0x48f8), 0);
    target_0200ee2c((editor + 0x4a68), 0);
  } else {
    if (target_022065a0(editor,
                        (s32)((RecordPanel *)(editor + 0x2b000))->object,
                        (s32)((RecordPanel *)(editor + 0x2b000))->slot,
                        ((RecordPanel *)(editor + 0x2b000))->action - 6) == 0) {
      enableAction = 1;
    } else {
      enableAction = 0;
    }
    target_0200ee2c((editor + 0x3368), enableAction);
    target_0200ee2c(
        (editor + 0x34d8),
        target_022065a0(editor,
                        (s32)((RecordPanel *)(editor + 0x2b000))->object,
                        (s32)((RecordPanel *)(editor + 0x2b000))->slot,
                        ((RecordPanel *)(editor + 0x2b000))->action - 6));
    target_0200ee2c((editor + 0x3648), 0);
    if ((target_02206654(editor, ((RecordPanel *)(editor + 0x2b000))->object,
                         ((RecordPanel *)(editor + 0x2b000))->slot,
                         (((RecordPanel *)(editor + 0x2b000))->action - 6)) !=
         0) ||
        ((target_022065a0(
              editor, (s32)((RecordPanel *)(editor + 0x2b000))->object,
              (s32)((RecordPanel *)(editor + 0x2b000))->slot,
              ((RecordPanel *)(editor + 0x2b000))->action - 6) == 0) &&
         (target_021a2c24 != 4) && (target_0202de40(slotOffset) != 1))) {
      enableActionOption = 1;
    } else {
      enableActionOption = 0;
    }
    target_0200ee2c((editor + 0x4618), enableActionOption);
    if ((target_022065a0(
             editor, (s32)((RecordPanel *)(editor + 0x2b000))->object,
             (s32)((RecordPanel *)(editor + 0x2b000))->slot,
             ((RecordPanel *)(editor + 0x2b000))->action - 6) == 0) &&
        (target_021a2c24 != 4) &&
        ((s32)(((RecordPanel *)(editor + 0x2b000))->action - 6) >= 1)) {
      canMoveActionBack = 1;
    } else {
      canMoveActionBack = 0;
    }
    target_0200ee2c((editor + 0x4788), canMoveActionBack);
    if ((target_022065a0(
             editor, (s32)((RecordPanel *)(editor + 0x2b000))->object,
             (s32)((RecordPanel *)(editor + 0x2b000))->slot,
             ((RecordPanel *)(editor + 0x2b000))->action - 6) == 0) &&
        (target_021a2c24 != 4) &&
        ((s32)(((RecordPanel *)(editor + 0x2b000))->action - 6) <=
         (s32)(target_0202de40(slotOffset) - 2))) {
      canMoveActionForward = 1;
    } else {
      canMoveActionForward = 0;
    }
    target_0200ee2c((editor + 0x48f8), canMoveActionForward);
    target_0200ee2c((editor + 0x4a68), 0);
  }
  target_02011960((editor + 0x16650), 0, 0);
}
