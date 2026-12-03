typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned u32;
struct Flag {
  unsigned char enabled : 1;
};
extern "C" {
extern u8 target_021a2760;
extern u8 target_0220dcb0;
extern u8 target_0220ddb0;
extern int target_021a2c24;
int target_0200c3cc(u8 *, int);
int target_0200ea20(u8 *, int);
int target_02011960(u8 *, int, int);
int target_020168f8(u8 *);
int target_0202dde8(u8 *);
int target_02038ca0(u8 *, u8 *, int);
int target_021e93b8(u8 *, int, int);
int target_021f1b0c(u8 *, int, int, int);
int target_021f33e4(u8 *, int, int, int);
int target_021f697c(u8 *, int, int, int, int);
int target_021f82e4(u8 *);
int target_021f8378(u8 *);
int target_021fbc8c(u8 *, int, int);
int target_022033b4(u8 *, u8 *, int, int);
int target_02206510(u8 *, int, int, int);
int target_02206698(u8 *);
}
struct TimelineState {
  u8 gap177968[1840];
  s32 mode;
  u8 gap178024[52];
  s32 objectIndex;
  s32 slotIndex;
  u8 gap178152[120];
  s32 recordIndex;
  s32 actionRecordIndex;
  u8 selectionFlagA;
  u8 selectionFlagB;
  u8 gap178176[14];
  s16 savedLeft;
  s16 savedTop;
  s16 savedRight;
  s16 savedBottom;
  s32 actionIndex;
  u8 gap178222[34];
  s16 left;
  s16 top;
  s16 right;
  s16 bottom;
  u8 gap178264[34];
  s32 scrollPosition;
  s32 previousScrollPosition;
  s32 scrollLimit;
};

extern "C" void ov019_02202038_usa_LoadEditorRecordTimeline(u8 *editor,
                                                            s32 refresh) {
  s16 firstControlPosition;
  s16 secondControlPosition;
  s16 thirdControlPosition;
  s32 messageMode;
  s32 markerMode;
  s32 controlsMode;
  s32 listMode;
  u8 enableAction;
  int enableModeControl;
  u8 enableActionRecord;
  u8 enableRecord;

  ((TimelineState *)(editor + 0x2b000))->left =
      (s16)((TimelineState *)(editor + 0x2b000))->savedLeft;
  ((TimelineState *)(editor + 0x2b000))->top =
      (s16)((TimelineState *)(editor + 0x2b000))->savedTop;
  ((TimelineState *)(editor + 0x2b000))->right =
      (s16)((TimelineState *)(editor + 0x2b000))->savedRight;
  ((TimelineState *)(editor + 0x2b000))->bottom =
      (s16)((TimelineState *)(editor + 0x2b000))->savedBottom;
  messageMode = ((TimelineState *)(editor + 0x2b000))->mode;
  switch (messageMode) {
  case 0xC:
    target_02038ca0(editor, editor + 0x2528,
                    target_0200c3cc(&target_021a2760, 0x14008E));
    break;
  case 0x1C:
    target_02038ca0(editor, editor + 0x2528,
                    target_0200c3cc(&target_021a2760, 0x140079));
    break;
  case 0x3F:
    target_02038ca0(editor, editor + 0x2528,
                    target_0200c3cc(&target_021a2760, 0x140058));
    break;
  case 0x44:
    target_02038ca0(editor, editor + 0x2528,
                    target_0200c3cc(&target_021a2760, 0x140099));
    break;
  }
  (*(u8 *)(editor + 0x2F44)) = (u8)((*(u8 *)(editor + 0x2F44)) & ~1);
  (*(u8 *)(editor + 0x3394)) = (u8)((*(u8 *)(editor + 0x3394)) & ~1);
  (*(u8 *)(editor + 0x3674)) = (u8)((*(u8 *)(editor + 0x3674)) & ~1);
  (*(u8 *)(editor + 0x37E4)) = (u8)((*(u8 *)(editor + 0x37E4)) & ~1);
  (*(u8 *)(editor + 0x3954)) = (u8)((*(u8 *)(editor + 0x3954)) & ~1);
  (*(u8 *)(editor + 0x3AC4)) = (u8)((*(u8 *)(editor + 0x3AC4)) & ~1);
  (*(u8 *)(editor + 0x3C34)) = (u8)((*(u8 *)(editor + 0x3C34)) & ~1);
  firstControlPosition = (*(s16 *)((u8 *)&target_0220dcb0 + 0xC4));
  (*(s16 *)(editor + 0x406E)) = firstControlPosition;
  secondControlPosition = (*(s16 *)((u8 *)&target_0220ddb0 + 4));
  (*(s16 *)(editor + 0x41DE)) = secondControlPosition;
  thirdControlPosition = (*(s16 *)((u8 *)&target_0220ddb0 + 0x44));
  (*(s16 *)(editor + 0x434E)) = thirdControlPosition;
  controlsMode = ((TimelineState *)(editor + 0x2b000))->mode;
  switch (controlsMode) {
  case 0xC:
    ((Flag *)(editor + 0x4084))->enabled = 1;
    ((Flag *)(editor + 0x41F4))->enabled = 1;
    enableAction = target_021a2c24 != 1;
    if (enableAction != 0) {
      enableAction =
          target_02206510(
              editor, ((TimelineState *)(editor + 0x2b000))->objectIndex,
              ((TimelineState *)(editor + 0x2b000))->slotIndex,
              ((TimelineState *)(editor + 0x2b000))->actionIndex) == 0;
    }
    (*(u8 *)(editor + 0x44D4)) =
        (u8)(((*(u8 *)(editor + 0x44D4)) & ~1) | (enableAction & 1));
    break;
  case 0x1C:
    ((Flag *)(editor + 0x4084))->enabled = 1;
    ((Flag *)(editor + 0x41F4))->enabled = 1;
    ((Flag *)(editor + 0x4364))->enabled = 1;
    enableRecord = target_021a2c24 != 1;
    if (enableRecord != 0) {
      enableRecord =
          target_02206510(
              editor, ((TimelineState *)(editor + 0x2b000))->objectIndex,
              ((TimelineState *)(editor + 0x2b000))->slotIndex,
              ((TimelineState *)(editor + 0x2b000))->actionIndex) == 0;
    }
    (*(u8 *)(editor + 0x44D4)) =
        (u8)(((*(u8 *)(editor + 0x44D4)) & ~1) | (enableRecord & 1));
    target_02011960(editor + 0x4338, 0, 0);
    if ((((TimelineState *)(editor + 0x2b000))->selectionFlagA == 0) &&
        (((TimelineState *)(editor + 0x2b000))->selectionFlagB == 0)) {

    } else if (((TimelineState *)(editor + 0x2b000))->recordIndex != 5) {
      (*(s16 *)(editor + 0x406E)) = (s16)((*(s16 *)(editor + 0x406E)) - 0x15);
      (*(s16 *)(editor + 0x41DE)) = (s16)((*(s16 *)(editor + 0x41DE)) - 0x15);
      (*(s16 *)(editor + 0x434E)) = (s16)((*(s16 *)(editor + 0x434E)) - 0x15);
    }
    break;
  case 0x3F:
    ((Flag *)(editor + 0x4084))->enabled = 1;
    ((Flag *)(editor + 0x41F4))->enabled = 1;
    ((Flag *)(editor + 0x4364))->enabled = 1;
    enableActionRecord = target_021a2c24 != 1;
    if (enableActionRecord != 0) {
      enableActionRecord =
          target_02206510(
              editor, ((TimelineState *)(editor + 0x2b000))->objectIndex,
              ((TimelineState *)(editor + 0x2b000))->slotIndex,
              ((TimelineState *)(editor + 0x2b000))->actionIndex) == 0;
    }
    (*(u8 *)(editor + 0x44D4)) =
        (u8)(((*(u8 *)(editor + 0x44D4)) & ~1) | (enableActionRecord & 1));
    (*(s16 *)(editor + 0x406E)) = firstControlPosition;
    (*(s16 *)(editor + 0x41DE)) = secondControlPosition;
    (*(s16 *)(editor + 0x434E)) = thirdControlPosition;
    target_02011960(editor + 0x4338, 0, 3);
    if ((((TimelineState *)(editor + 0x2b000))->selectionFlagA == 0) &&
        (((TimelineState *)(editor + 0x2b000))->selectionFlagB == 0)) {

    } else if (((TimelineState *)(editor + 0x2b000))->actionRecordIndex != 5) {
      (*(s16 *)(editor + 0x406E)) = (s16)((*(s16 *)(editor + 0x406E)) - 0x15);
      (*(s16 *)(editor + 0x41DE)) = (s16)((*(s16 *)(editor + 0x41DE)) - 0x15);
      (*(s16 *)(editor + 0x434E)) = (s16)((*(s16 *)(editor + 0x434E)) - 0x15);
    }
    break;
  case 0x44:
    ((Flag *)(editor + 0x4084))->enabled = 1;
    ((Flag *)(editor + 0x41F4))->enabled = 1;
    ((Flag *)(editor + 0x4364))->enabled = 1;

    ((Flag *)(editor + 0x44d4))->enabled =
        (target_021a2c24 != 1) && (target_02206698(editor) == 0);
    target_02011960(editor + 0x4338, 0, 6);
    if ((((TimelineState *)(editor + 0x2b000))->selectionFlagA == 0) &&
        (((TimelineState *)(editor + 0x2b000))->selectionFlagB == 0)) {

    } else if (((TimelineState *)(editor + 0x2b000))->recordIndex != 5) {
      (*(s16 *)(editor + 0x406E)) = (s16)((*(s16 *)(editor + 0x406E)) - 0x15);
      (*(s16 *)(editor + 0x41DE)) = (s16)((*(s16 *)(editor + 0x41DE)) - 0x15);
      (*(s16 *)(editor + 0x434E)) = (s16)((*(s16 *)(editor + 0x434E)) - 0x15);
    }
    break;
  }
  listMode = ((TimelineState *)(editor + 0x2b000))->mode;
  switch (listMode) {
  case 0xC:
    target_021f1b0c(editor, 0, 0x11, 0);
    target_021f697c(editor, 0x17, 1,
                    ((TimelineState *)(editor + 0x2b000))->scrollPosition,
                    0x11);
    target_021f82e4(editor);
    break;
  case 0x1C:
    if ((((TimelineState *)(editor + 0x2b000))->selectionFlagA == 0) &&
        (((TimelineState *)(editor + 0x2b000))->selectionFlagB == 0)) {
      goto showFullRecordList;
    }
    if ((s32)((TimelineState *)(editor + 0x2b000))->recordIndex < 5) {
      target_021f1b0c(editor, 0, 0xE, 0);
      ((TimelineState *)(editor + 0x2b000))->scrollPosition =
          (s32)((((TimelineState *)(editor + 0x2b000))->recordIndex * 3) - 5);
      target_021e93b8(editor + 0x2B858, 0,
                      ((TimelineState *)(editor + 0x2b000))->scrollLimit - 0xE);
      target_021f697c(editor, 0x17, 1,
                      ((TimelineState *)(editor + 0x2b000))->scrollPosition,
                      0xE);
      target_021f8378(editor);
    } else {
    showFullRecordList:
      target_021f1b0c(editor, 0, 0x11, 0);
      ((TimelineState *)(editor + 0x2b000))->scrollPosition =
          (s32)((((TimelineState *)(editor + 0x2b000))->recordIndex * 3) - 8);
      target_021e93b8(editor + 0x2B858, 0,
                      ((TimelineState *)(editor + 0x2b000))->scrollLimit -
                          0x11);
      target_021f697c(editor, 0x17, 1,
                      ((TimelineState *)(editor + 0x2b000))->scrollPosition,
                      0x11);
      target_021f82e4(editor);
    }
    break;
  case 0x3F:
    if ((((TimelineState *)(editor + 0x2b000))->selectionFlagA == 0) &&
        (((TimelineState *)(editor + 0x2b000))->selectionFlagB == 0)) {
      goto showFullActionList;
    }
    if ((s32)((TimelineState *)(editor + 0x2b000))->actionRecordIndex < 5) {
      target_021f1b0c(editor, 0, 0xE, 0);
      ((TimelineState *)(editor + 0x2b000))->scrollPosition =
          (s32)((((TimelineState *)(editor + 0x2b000))->actionRecordIndex +
                 target_0202dde8(editor + 0x2B770)) *
                3);
      target_021e93b8(editor + 0x2B858, 0,
                      ((TimelineState *)(editor + 0x2b000))->scrollLimit - 0xE);
      target_021f697c(editor, 0x17, 1,
                      ((TimelineState *)(editor + 0x2b000))->scrollPosition,
                      0xE);
      target_021f8378(editor);
    } else {
    showFullActionList:
      target_021f1b0c(editor, 0, 0x11, 0);
      ((TimelineState *)(editor + 0x2b000))->scrollPosition =
          (s32)(((((TimelineState *)(editor + 0x2b000))->actionRecordIndex +
                  target_0202dde8(editor + 0x2B770)) *
                 3) -
                3);
      target_021e93b8(editor + 0x2B858, 0,
                      ((TimelineState *)(editor + 0x2b000))->scrollLimit -
                          0x11);
      target_021f697c(editor, 0x17, 1,
                      ((TimelineState *)(editor + 0x2b000))->scrollPosition,
                      0x11);
      target_021f82e4(editor);
    }
    break;
  case 0x44:
    if ((((TimelineState *)(editor + 0x2b000))->selectionFlagA == 0) &&
        (((TimelineState *)(editor + 0x2b000))->selectionFlagB == 0)) {
      goto showFullModeList;
    }
    if ((s32)((TimelineState *)(editor + 0x2b000))->recordIndex < 5) {
      target_021f33e4(editor, 0, 0xE, 0);
      ((TimelineState *)(editor + 0x2b000))->scrollPosition =
          (s32)((((TimelineState *)(editor + 0x2b000))->recordIndex + 1) * 3);
      target_021e93b8(editor + 0x2B858, 0,
                      ((TimelineState *)(editor + 0x2b000))->scrollLimit - 0xE);
      target_021f697c(editor, 0x17, 1,
                      ((TimelineState *)(editor + 0x2b000))->scrollPosition,
                      0xE);
      target_021f8378(editor);
    } else {
    showFullModeList:
      target_021f33e4(editor, 0, 0x11, 0);
      ((TimelineState *)(editor + 0x2b000))->scrollPosition =
          (s32)(((TimelineState *)(editor + 0x2b000))->recordIndex * 3);
      target_021e93b8(editor + 0x2B858, 0,
                      ((TimelineState *)(editor + 0x2b000))->scrollLimit -
                          0x11);
      target_021f697c(editor, 0x17, 1,
                      ((TimelineState *)(editor + 0x2b000))->scrollPosition,
                      0x11);
      target_021f82e4(editor);
    }
    break;
  }
  ((TimelineState *)(editor + 0x2b000))->previousScrollPosition =
      (s32)((TimelineState *)(editor + 0x2b000))->scrollPosition;
  markerMode = ((TimelineState *)(editor + 0x2b000))->mode;
  switch (markerMode) {
  case 0xC:
    target_0200ea20((editor + 0x212C0), 1);
    (*(s16 *)(editor + 0x212FA)) =
        (s16)((((((TimelineState *)(editor + 0x2b000))->actionRecordIndex - 1) *
                3) -
               1) *
              8);
    target_0200ea20((editor + 0x21430), 1);
    (*(s16 *)(editor + 0x2146A)) =
        (s16)(((((TimelineState *)(editor + 0x2b000))->actionRecordIndex * 3) -
               1) *
              8);
    break;
  case 0x1C:
    target_0200ea20((editor + 0x212C0), 1);
    (*(s16 *)(editor + 0x212FA)) =
        (s16)(((((TimelineState *)(editor + 0x2b000))->recordIndex * 3) + 1) *
              8);
    target_0200ea20((editor + 0x21430), 0);
    break;
  case 0x3F:
    target_0200ea20((editor + 0x212C0), 1);
    (*(s16 *)(editor + 0x212FA)) =
        (s16)((((((TimelineState *)(editor + 0x2b000))->actionRecordIndex +
                 target_0202dde8(editor + 0x2B770) + 1) *
                3) +
               3) *
              8);
    target_0200ea20((editor + 0x21430), 0);
    break;
  case 0x44:
    target_0200ea20((editor + 0x212C0), 1);
    (*(s16 *)(editor + 0x212FA)) =
        (s16)(((((TimelineState *)(editor + 0x2b000))->recordIndex * 3) - 1) *
              8);
    target_0200ea20((editor + 0x21430), 0);
    break;
  default:
    target_0200ea20((editor + 0x212C0), 0);
    target_0200ea20((editor + 0x21430), 0);
    break;
  }
  target_022033b4(editor, editor + 0x215A0, refresh, 1);
  target_020168f8(editor + 0x2B984);
  target_021fbc8c(editor, 0, 0);
}
